/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "Transport.h"
#include "Vehicle.h"
#include "QuestDef.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include <atomic>
#include <map>

namespace Highbank
{
    std::atomic<uint64> SkyshredderGuid{0};

    bool Active(Player const* player)
    {
        return player && player->GetTeam() == ALLIANCE && player->IsAlive() &&
            player->GetQuestStatus(28598) == QUEST_STATUS_INCOMPLETE;
    }

    Transport* Ship(WorldObject* object)
    {
        Transport* ship = object->GetMap()->GetTransport(SkyshredderGuid.load());
        return ship && ship->GetEntry() == 207227 ? ship : nullptr;
    }

    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        Unit* unit = summon ? summon->GetSummoner() : nullptr;
        return unit ? unit->ToPlayer() : nullptr;
    }

    // Interior deck surfaces, expressed in the zeppelin model's coordinates.
    Position LandingOffset() { return { -0.0238f, -2.4212f, -17.7707f, 0.0f }; }
    Position BombOffset() { return { 0.2947f, -3.7749f, -23.5846f, 0.0f }; }
    Position Shore() { return { -4848.24f, -6591.82f, 10.92f, 1.22477f }; }

    Position WorldPosition(Transport* ship, Position const& offset)
    {
        float x = offset.GetPositionX(), y = offset.GetPositionY(), z = offset.GetPositionZ(), o = offset.GetOrientation();
        ship->CalculatePassengerPosition(x, y, z, &o);
        return {x, y, z, o};
    }

    Position PredictedLanding(Transport* ship, uint32 delay)
    {
        // Aim ahead along the same spline and acceleration curve used by the
        // transport update, rather than firing at a position it has already left.
        uint32 timer = (ship->GetTimer() + delay) % ship->GetPeriod();
        TransportTemplate const* info = ship->GetTransportTemplate();
        for (KeyFrame const& frame : ship->GetKeyFrames())
        {
            if (timer < frame.DepartureTime || timer >= frame.NextArriveTime || !frame.Spline || frame.NextDistFromPrev <= 0)
                continue;
            float since = frame.TimeFrom + float(timer - frame.DepartureTime) / 1000.0f;
            float until = frame.TimeTo - float(timer - frame.DepartureTime) / 1000.0f;
            float distance;
            float speed = float(ship->GetGOInfo()->moTransport.moveSpeed);
            float acceleration = float(ship->GetGOInfo()->moTransport.accelRate);
            if (since < until)
                distance = (since < info->accelTime ? 0.5f * acceleration * since * since :
                    info->accelDist + (since - info->accelTime) * speed) - frame.DistSinceStop;
            else
                distance = frame.DistUntilStop - (until < info->accelTime ? 0.5f * acceleration * until * until :
                    info->accelDist + (until - info->accelTime) * speed);
            float progress = std::clamp(distance / frame.NextDistFromPrev, 0.0f, 1.0f);
            G3D::Vector3 pos, direction;
            frame.Spline->evaluate_percent(frame.Index, progress, pos);
            frame.Spline->evaluate_derivative(frame.Index, progress, direction);
            Position offset = LandingOffset();
            float angle = std::atan2(direction.x, direction.y);
            float x = pos.x + offset.GetPositionX() * std::cos(angle) - offset.GetPositionY() * std::sin(angle);
            float y = pos.y + offset.GetPositionY() * std::cos(angle) + offset.GetPositionX() * std::sin(angle);
            return {x, y, pos.z + offset.GetPositionZ(), Position::NormalizeOrientation(angle)};
        }
        return WorldPosition(ship, LandingOffset());
    }

    void Attach(Transport* ship, WorldObject* object, Position const& offset)
    {
        ship->AddPassenger(object);
        object->m_movementInfo.transport.pos.Relocate(offset);
    }

    void ReturnToShore(Player* player)
    {
        if (player->GetVehicleBase())
            player->ExitVehicle();
        if (Transport* ship = player->GetTransport())
            ship->RemovePassenger(player);
        player->RemoveAurasDueToSpell(91681);
        if (player->IsAlive())
        {
            Position shore = Shore();
            player->NearTeleportTo(shore.GetPositionX(), shore.GetPositionY(), shore.GetPositionZ(), shore.GetOrientation());
        }
    }

    bool StartFlight(Player* player, bool returning);
}

void UpdateHordeHighbankDeck(Transport* ship);

class transport_highbank_skyshredder : public TransportScript
{
public:
    transport_highbank_skyshredder() : TransportScript("transport_highbank_skyshredder") { }
    void OnCreate(Transport* ship) OVERRIDE
    {
        Highbank::SkyshredderGuid.store(ship->GetGUID());
        ship->SetPhased(256, false, true);
        ship->SetPhased(321, false, true);
        for (auto const& reference : ship->GetMap()->GetPlayers())
            ship->GetMap()->UpdateTransportVisibility(reference.GetSource());
    }
    void OnUpdate(Transport* ship, uint32 /*diff*/) OVERRIDE
    {
        UpdateHordeHighbankDeck(ship);
        // Dynamic passengers may unload with their grid. Recreate the focus only
        // while a player is aboard, rather than keeping distant grids active.
        bool occupied = false;
        for (WorldObject* passenger : ship->GetPassengers())
        {
            if (passenger->GetTypeId() == TypeID::TYPEID_GAMEOBJECT && passenger->GetEntry() == 207296)
                return;
            occupied |= passenger->GetTypeId() == TypeID::TYPEID_PLAYER;
        }
        if (!occupied)
            return;
        Position offset = Highbank::BombOffset();
        Position pos = Highbank::WorldPosition(ship, offset);
        if (GameObject* focus = ship->SummonGameObject(207296, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
            pos.GetOrientation(), 0, 0, std::sin(pos.GetOrientation() / 2), std::cos(pos.GetOrientation() / 2), 0))
            Highbank::Attach(ship, focus, offset);
    }
};

class npc_highbank_cannon_flight : public CreatureScript
{
public:
    npc_highbank_cannon_flight() : CreatureScript("npc_highbank_cannon_flight") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool returning = false;
        bool landed = false;
        uint32 timeout = 10000;
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
        }
        void SetData(uint32 type, uint32 value) OVERRIDE
        {
            if (type != 1)
                return;
            returning = value != 0;
            Player* player = Highbank::Owner(me);
            Transport* ship = Highbank::Ship(me);
            if (!player || (!returning && (!Highbank::Active(player) || !ship)))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            Position destination = returning ? Highbank::Shore() : Highbank::WorldPosition(ship, Highbank::LandingOffset());
            if (!returning)
                for (uint8 pass = 0; pass < 3; ++pass)
                    destination = Highbank::PredictedLanding(ship, uint32(me->GetExactDist(&destination) / 55.0f * 1000.0f));
            me->GetMotionMaster()->MoveJump(destination, 55.0f, 35.0f, 1);
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (!apply && !landed)
            {
                passenger->CastSpell(passenger, 45472, true);
                me->DespawnOrUnsummon(1);
            }
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != EFFECT_MOTION_TYPE || id != 1 || landed)
                return;
            landed = true;
            Player* player = Highbank::Owner(me);
            if (!player)
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            if (returning)
                Highbank::ReturnToShore(player);
            else if (Transport* ship = Highbank::Ship(me))
            {
                player->ExitVehicle();
                Position offset = Highbank::LandingOffset();
                Position pos = Highbank::WorldPosition(ship, offset);
                Highbank::Attach(ship, player, offset);
                player->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation());
                if (Highbank::Active(player))
                    player->KilledMonsterCredit(49180);
            }
            else
                Highbank::ReturnToShore(player);
            player->RemoveAurasDueToSpell(91681);
            me->DespawnOrUnsummon(500);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (landed)
                return;
            Player* player = Highbank::Owner(me);
            if (!player || !player->IsAlive() || (!returning && !Highbank::Active(player)) || timeout <= diff)
            {
                landed = true;
                if (player)
                    Highbank::ReturnToShore(player);
                me->DespawnOrUnsummon(1);
                return;
            }
            timeout -= diff;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

bool Highbank::StartFlight(Player* player, bool returning)
{
    if (!player || !player->IsAlive() || player->GetVehicleBase() || (!returning && !Active(player)))
        return false;
    Transport* ship = Ship(player);
    if (!returning && (!ship || !ship->IsPhased(player) || !ship->IsWithinDistInMap(player, 180.0f)))
        return false;
    if (Creature* flight = player->SummonCreature(49182, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
        player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 12000))
    {
        if (Transport* previous = player->GetTransport())
            previous->RemovePassenger(player);
        player->RemoveAurasDueToSpell(91681);
        player->EnterVehicle(flight, 0);
        if (player->GetVehicleBase() != flight)
        {
            flight->DespawnOrUnsummon(1);
            return false;
        }
        flight->AI()->SetData(1, returning ? 1 : 0);
        return true;
    }
    return false;
}

class npc_highbank_flintlocke : public CreatureScript
{
public:
    npc_highbank_flintlocke() : CreatureScript("npc_highbank_flintlocke") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        struct LaunchRequest
        {
            uint32 lifetime = 90000;
            bool loaded = false;
        };
        std::map<uint64, LaunchRequest> waiting;
        uint32 timer = 1000;
        void Queue(Player* player)
        {
            if (Highbank::Active(player) && me->IsPhased(player) && me->IsWithinDistInMap(player, 25.0f) &&
                !player->GetVehicleBase() && !player->GetTransport())
                waiting.try_emplace(player->GetGUID());
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (timer > diff) { timer -= diff; return; }
            timer = 1000;
            for (auto it = waiting.begin(); it != waiting.end();)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, it->first);
                LaunchRequest& request = it->second;
                if (!Highbank::Active(player) || !me->IsPhased(player) || !me->IsWithinDistInMap(player, 30.0f) ||
                    player->GetVehicleBase() || player->GetTransport() || request.lifetime <= 1000)
                {
                    if (player && request.loaded)
                        player->RemoveAurasDueToSpell(91681);
                    it = waiting.erase(it);
                }
                else
                {
                    request.lifetime -= 1000;
                    if (request.loaded && !player->IsBeingTeleported() && Highbank::StartFlight(player, false))
                    {
                        it = waiting.erase(it);
                        continue;
                    }
                    if (!request.loaded)
                        if (Transport* ship = Highbank::Ship(me))
                            if (ship->IsWithinDistInMap(player, 180.0f))
                            {
                                // Complete the cannon teleport acknowledgement
                                // before boarding and launching the flight vehicle.
                                player->CastSpell(player, 91679, true);
                                player->CastSpell(player, 91681, true);
                                request.loaded = true;
                            }
                    ++it;
                }
            }
        }
    };
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 28598)
            CAST_AI(AI, creature->AI())->Queue(player);
        return false;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (Highbank::Active(player))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready for the cannon. Fire when the zeppelin is in range!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            CAST_AI(AI, creature->AI())->Queue(player);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_highbank_cannon_powder : public SpellScriptLoader
{
public:
    spell_highbank_cannon_powder() : SpellScriptLoader("spell_highbank_cannon_powder") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        uint32 previous = 0;
        SpellCastResult Check()
        {
            Player* player = GetExplTargetUnit() ? GetExplTargetUnit()->ToPlayer() : nullptr;
            if (!player || !player->IsAlive() || player->GetQuestStatus(28597) != QUEST_STATUS_INCOMPLETE ||
                player->GetItemCount(64585) >= 10 || GetCaster()->GetEntry() != 49143 ||
                !GetCaster()->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK) ||
                !GetCaster()->IsPhased(player) || !GetCaster()->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Before()
        {
            if (Player* player = GetHitPlayer())
                previous = player->GetItemCount(64585);
        }
        void After()
        {
            if (Player* player = GetHitPlayer())
                if (player->GetItemCount(64585) > previous)
                    if (Creature* barrel = GetCaster()->ToCreature())
                    {
                        barrel->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        barrel->DespawnOrUnsummon(1);
                    }
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            BeforeHit += SpellHitFn(Script::Before);
            AfterHit += SpellHitFn(Script::After);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_highbank_explosives : public SpellScriptLoader
{
public:
    spell_highbank_explosives() : SpellScriptLoader("spell_highbank_explosives") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            Position bombPosition = Highbank::BombOffset();
            if (!Highbank::Active(player) || !player->GetTransport() || player->GetTransport()->GetEntry() != 207227 ||
                player->m_movementInfo.transport.pos.GetPositionZ() > -20.0f ||
                player->m_movementInfo.transport.pos.GetExactDist(&bombPosition) > 6.0f)
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            std::list<Creature*> bombs;
            GetCreatureListWithEntryInGrid(bombs, player, 49212, 30.0f);
            for (Creature* bomb : bombs)
                if (Highbank::Owner(bomb) == player)
                    return SpellCastResult::SPELL_FAILED_NOT_READY;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_highbank_skyshredder_bomb : public CreatureScript
{
public:
    npc_highbank_skyshredder_bomb() : CreatureScript("npc_highbank_skyshredder_bomb") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 timer = 5000;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Highbank::Active(player) || !player->GetTransport() || player->GetTransport()->GetEntry() != 207227)
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            Highbank::Attach(player->GetTransport(), me, player->m_movementInfo.transport.pos);
            Talk(0, player);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Highbank::Owner(me);
            if (!Highbank::Active(player) || player->GetTransport() != me->GetTransport() || !me->IsWithinDistInMap(player, 30.0f))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            if (timer > diff) { timer -= diff; return; }
            // The ship is shared: detonate this player's charge without killing
            // other passengers or deleting the transport beneath their feet.
            me->CastSpell(me, 91795, true);
            player->KilledMonsterCredit(49212);
            player->RemoveAurasDueToSpell(91787);
            if (!Highbank::StartFlight(player, true))
                Highbank::ReturnToShore(player);
            me->DespawnOrUnsummon(1);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_highbank_recovery : public PlayerScript
{
public:
    player_highbank_recovery() : PlayerScript("player_highbank_recovery") { }
    void OnLogin(Player* player, bool /*firstLogin*/) OVERRIDE
    {
        if (player->HasAura(93310))
        {
            player->RemoveAurasDueToSpell(93310);
            player->RemoveAurasDueToSpell(93371);
            if (player->IsAlive() && player->GetMapId() == 0 && player->GetZoneId() == 1519)
                player->NearTeleportTo(-8543.59f, 1268.99f, 4.62654f, 5.32325f);
        }
        if (player->GetMapId() != 0 || player->GetZoneId() != 4922)
            return;
        player->RemoveAurasDueToSpell(91681);
        if (player->GetTransport() && player->GetTransport()->GetEntry() == 207227 && !Highbank::Active(player))
            Highbank::ReturnToShore(player);
    }
};

class npc_highbank_lightning : public CreatureScript
{
public:
    npc_highbank_lightning() : CreatureScript("npc_highbank_lightning") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool started = false;
        bool finished = false;
        uint32 timeout = 60000;
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetAnimTier(ANIM_TIER_FLY);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        void SetData(uint32 type, uint32 /*value*/) OVERRIDE
        {
            if (type != 1 || started)
                return;
            started = true;
            Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
            Position const route[] =
            {
                {-4490.0f, -6055.0f, 65.0f, 0}, {-4540.0f, -6180.0f, 90.0f, 0},
                {-4640.0f, -6340.0f, 95.0f, 0}, {-4780.0f, -6500.0f, 85.0f, 0},
                {-4880.0f, -6585.0f, 55.0f, 0}, {-4890.0f, -6612.0f, 11.0f, 0}
            };
            for (uint8 i = 0; i < std::size(route); ++i)
            {
                float height = route[i].GetPositionZ();
                if (i + 1 < std::size(route))
                {
                    float ground = me->GetMap()->GetHeight(me->GetPhaseMask(), route[i].GetPositionX(), route[i].GetPositionY(), 500.0f, true, 1000.0f);
                    if (ground > INVALID_HEIGHT)
                        height = std::max(height, ground + 30.0f);
                }
                init.Path().push_back(G3D::Vector3(route[i].GetPositionX(), route[i].GetPositionY(), height));
            }
            init.SetFly();
            init.SetSmooth();
            init.SetVelocity(32.0f);
            init.Launch();
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (!apply && passenger->GetTypeId() == TypeID::TYPEID_PLAYER && !finished)
            {
                passenger->CastSpell(passenger, 45472, true);
                me->DespawnOrUnsummon(1);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!started || finished)
                return;
            Player* player = Highbank::Owner(me);
            if (!player || !player->IsAlive() || player->GetQuestStatus(27516) != QUEST_STATUS_INCOMPLETE || timeout <= diff)
            {
                finished = true;
                if (player && player->GetVehicleBase() == me)
                {
                    player->ExitVehicle();
                    if (player->IsAlive())
                        player->CastSpell(player, 45472, true);
                }
                me->DespawnOrUnsummon(1);
                return;
            }
            timeout -= diff;
            if (me->movespline->Finalized())
            {
                finished = true;
                if (player->GetVehicleBase() == me)
                {
                    player->ExitVehicle();
                    player->NearTeleportTo(-4890.0f, -6612.0f, 11.0f, 0.8f);
                    player->KilledMonsterCredit(45767);
                }
                me->DespawnOrUnsummon(1000);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_highbank_thordun : public CreatureScript
{
public:
    npc_highbank_thordun() : CreatureScript("npc_highbank_thordun") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (creature->GetAreaId() == 5425 && player->GetQuestStatus(27516) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready. Let's fly to Highbank!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1 || !player->IsAlive() ||
            player->GetTeam() != ALLIANCE || player->GetQuestStatus(27516) != QUEST_STATUS_INCOMPLETE ||
            creature->GetAreaId() != 5425 || !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) ||
            player->GetVehicleBase() || player->GetTransport())
            return true;
        std::list<Creature*> flights;
        GetCreatureListWithEntryInGrid(flights, player, 45768, 120.0f);
        for (Creature* flight : flights)
            if (Highbank::Owner(flight) == player)
                return true;
        if (Creature* flight = player->SummonCreature(45768, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(),
            creature->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 65000))
        {
            player->EnterVehicle(flight, 1);
            if (player->GetVehicleBase() == flight)
                flight->AI()->SetData(1, 1);
            else
                flight->DespawnOrUnsummon(1);
        }
        return true;
    }
};

class spell_twilight_capital_portal : public SpellScriptLoader
{
public:
    spell_twilight_capital_portal() : SpellScriptLoader("spell_twilight_capital_portal") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !player->IsAlive())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            if (GetSpellInfo()->Id == 82621)
            {
                if (player->GetTeam() != HORDE || (!player->GetQuestRewardStatus(26840) &&
                    (!player->GetQuestRewardStatus(26784) || !player->GetQuestRewardStatus(26788))))
                    return SpellCastResult::SPELL_FAILED_NOT_HERE;
            }
            else if (player->GetTeam() != ALLIANCE || (!player->GetQuestRewardStatus(27537) && !player->GetQuestRewardStatus(27545)))
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_twilight_harbor_flintlocke : public CreatureScript
{
public:
    npc_twilight_harbor_flintlocke() : CreatureScript("npc_twilight_harbor_flintlocke") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (Creature* vehicle = me->GetVehicleCreatureBase())
                return Highbank::Owner(vehicle) == player;
            bool harbor = player->GetQuestStatus(28238) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(28238) ||
                player->GetQuestStatus(28832) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(28832);
            bool dock = me->GetPositionX() < -8500.0f;
            return !dock ? !harbor : player->GetTeam() == ALLIANCE && harbor && !player->GetQuestRewardStatus(28832);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (creature->GetPositionX() < -8500.0f && player->GetQuestStatus(28832) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to fly to the Highlands.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && creature->GetPositionX() < -8500.0f &&
            creature->IsPhased(player) && creature->IsWithinDistInMap(player, INTERACTION_DISTANCE))
            player->CastSpell(player, 93320, false);
        return true;
    }
};

class spell_twilight_seaplane : public SpellScriptLoader
{
public:
    spell_twilight_seaplane() : SpellScriptLoader("spell_twilight_seaplane") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !player->IsAlive() || player->GetTeam() != ALLIANCE || player->GetQuestStatus(28832) != QUEST_STATUS_INCOMPLETE ||
                player->GetMapId() != 0 || player->GetZoneId() != 1519 || player->GetVehicleBase() || player->GetTransport() || player->IsInCombat())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            Creature* fargo = player->FindNearestCreature(44806, 50.0f);
            if (!fargo || fargo->GetPositionX() >= -8500.0f || !fargo->IsPhased(player))
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            for (TempSummon* summon : player->GetSummons())
                if (summon->IsInWorld() && summon->GetEntry() == 50266)
                    return SpellCastResult::SPELL_FAILED_NOT_READY;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_twilight_seaplane : public CreatureScript
{
public:
    npc_twilight_seaplane() : CreatureScript("npc_twilight_seaplane") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), timer(500), lifetime(45000), stage(0), finished(false)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        uint32 timer;
        uint32 lifetime;
        uint8 stage;
        bool finished;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry() == 50262)
                return player->GetTeam() == ALLIANCE && player->GetQuestStatus(28832) == QUEST_STATUS_INCOMPLETE;
            return player == Highbank::Owner(me);
        }
        void Cleanup(Player* player)
        {
            finished = true;
            if (player)
            {
                if (player->GetVehicleBase() == me)
                    player->ExitVehicle();
                if (stage && player->IsAlive())
                    player->CastSpell(player, 45472, true);
                player->RemoveAurasDueToSpell(93371);
                player->RemoveAurasDueToSpell(93310);
            }
            me->DespawnOrUnsummon(1);
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (!apply && stage && !finished && passenger->GetTypeId() == TypeID::TYPEID_PLAYER)
            {
                passenger->CastSpell(passenger, 45472, true);
                Cleanup(passenger->ToPlayer());
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->GetEntry() == 50262 || finished)
                return;
            Player* player = Highbank::Owner(me);
            if (!player || !player->IsAlive() || player->GetQuestStatus(28832) != QUEST_STATUS_INCOMPLETE || lifetime <= diff)
            {
                Cleanup(player);
                return;
            }
            lifetime -= diff;
            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            if (!stage)
            {
                if ((player->GetVehicleBase() && player->GetVehicleBase() != me) || player->GetTransport())
                {
                    Cleanup(player);
                    return;
                }
                player->CastSpell(player, 93310, true);
                if (player->GetVehicleBase() != me)
                    player->EnterVehicle(me, 1);
                if (player->GetVehicleBase() != me)
                {
                    Cleanup(player);
                    return;
                }
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetAnimTier(ANIM_TIER_FLY);
                Movement::MoveSplineInit init(me);
                init.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
                init.Path().push_back(G3D::Vector3(-8585.0f, 1315.0f, 8.0f));
                init.Path().push_back(G3D::Vector3(-8660.0f, 1400.0f, 35.0f));
                init.Path().push_back(G3D::Vector3(-8720.0f, 1510.0f, 85.0f));
                init.SetFly();
                init.SetSmooth();
                init.SetVelocity(28.0f);
                init.Launch();
                stage = 1;
                timer = 100;
            }
            else if (stage == 1)
            {
                if (me->movespline->Finalized())
                {
                    player->CastSpell(player, 93371, true);
                    stage = 2;
                    timer = 1500;
                }
                else
                    timer = 100;
            }
            else
            {
                // The native transition ends at the crashed seaplane on the Highbank ship.
                finished = true;
                player->ExitVehicle();
                player->CastSpell(player, 93390, true);
                player->RemoveAurasDueToSpell(93371);
                player->RemoveAurasDueToSpell(93310);
                me->DespawnOrUnsummon(1);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_highbank()
{
    new npc_twilight_harbor_flintlocke();
    new spell_twilight_seaplane();
    new npc_twilight_seaplane();
    new transport_highbank_skyshredder();
    new npc_highbank_cannon_flight();
    new npc_highbank_flintlocke();
    new spell_highbank_cannon_powder();
    new spell_highbank_explosives();
    new npc_highbank_skyshredder_bomb();
    new player_highbank_recovery();
    new npc_highbank_lightning();
    new npc_highbank_thordun();
    new spell_twilight_capital_portal();
}
