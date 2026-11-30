/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CombatAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "Transport.h"
#include "Vehicle.h"
#include "SpellScript.h"
#include "SpellMgr.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include <map>
#include <array>

namespace Highbank
{
    Transport* Ship(WorldObject* object);
    Position WorldPosition(Transport* ship, Position const& offset);
    void Attach(Transport* ship, WorldObject* object, Position const& offset);
}

namespace HordeHighbank
{
    Position const Deck = {0.0f, 3.0f, -3.78665f, 0.0f};
    Position const Ground = {-4969.34f, -6765.96f, 7.19608f, 0.0f};
    Position const Krazz = {-2740.57f, -6529.33f, 200.831f, 0.0f};
    struct Transfer { uint32 age = 0; bool teleport = false; };
    std::map<uint64, Transfer> transfers;
    std::map<uint64, std::array<uint64, 6>> deckActors;

    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetTeam() == HORDE &&
            player->GetMapId() == 0 && player->GetZoneId() == 4922 && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }
    bool CanBoard(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetTeam() == HORDE && player->GetMapId() == 0 &&
            player->GetQuestRewardStatus(28589) && (player->hasQuest(28590) || player->GetQuestRewardStatus(28590) || player->hasQuest(28591)) &&
            !player->GetQuestRewardStatus(28591);
    }
    bool EligibleInteraction(Player* player, Creature* creature)
    {
        return player && player->IsAlive() && !player->IsInCombat() && !player->GetVehicleBase() && creature->IsPhased(player) &&
            creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) && creature->IsWithinLOSInMap(player);
    }
    void Land(Player* player)
    {
        if (player->GetVehicleBase()) player->ExitVehicle();
        if (Transport* ship = player->GetTransport()) ship->RemovePassenger(player);
        transfers.erase(player->GetGUID()); player->RemoveAurasDueToSpell(91959);
        if (player->IsAlive() && player->IsInWorld() && player->GetMapId() == 0)
            player->TeleportTo(0, Ground.GetPositionX(), Ground.GetPositionY(), Ground.GetPositionZ(), Ground.GetOrientation());
    }
    void ReturnToKrazz(Player* player)
    {
        if (player->GetVehicleBase()) player->ExitVehicle();
        if (Transport* ship = player->GetTransport()) ship->RemovePassenger(player);
        transfers.erase(player->GetGUID()); player->RemoveAurasDueToSpell(91959);
        if (player->IsInWorld() && player->IsAlive() && player->GetMapId() == 0)
            player->TeleportTo(0, Krazz.GetPositionX(), Krazz.GetPositionY(), Krazz.GetPositionZ(), Krazz.GetOrientation());
    }
    void Board(Player* player)
    {
        if (CanBoard(player) && !player->GetVehicleBase() && !player->IsInCombat() && !player->GetTransport())
            transfers[player->GetGUID()] = Transfer();
    }
    void QueueDeck(Player* player)
    {
        if (CanBoard(player)) { Transfer transfer; transfer.teleport = true; transfers[player->GetGUID()] = transfer; }
    }
    Player* FlightOwner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        return summon && IS_PLAYER_GUID(summon->GetSummonerGUID()) ? ObjectAccessor::FindPlayer(summon->GetSummonerGUID()) : nullptr;
    }
    bool Returning(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetTeam() == HORDE &&
            player->GetMapId() == 0 && player->GetZoneId() == 4922 && player->hasQuest(28595);
    }
    bool StartReturn(Player* player)
    {
        if (!Returning(player) || player->IsInCombat() || player->GetVehicleBase() || player->GetTransport()) return false;
        for (TempSummon* summon : player->GetSummons()) if (summon->IsInWorld() && summon->GetEntry() == 50267) return false;
        return player->SummonCreature(50267, *player, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000) != nullptr;
    }
    uint32 BombObjective(uint32 entry) { return entry == 49381 ? 254998 : entry == 49380 ? 254999 : 255000; }
    Creature* BombTarget(Player* player)
    {
        if (!Active(player, 28592)) return nullptr;
        Creature* result = nullptr;
        for (uint32 entry : {49381u, 49380u, 49144u})
        {
            if (player->GetQuestObjectiveCounter(BombObjective(entry))) continue;
            std::list<Creature*> targets; GetCreatureListWithEntryInGrid(targets, player, entry, 8.0f);
            for (Creature* target : targets)
                if (target->IsPhased(player) && target->IsWithinLOSInMap(player) &&
                    (!result || player->GetExactDist(target) < player->GetExactDist(result))) result = target;
        }
        return result;
    }
}

// Called by the existing Skyshredder transport script; Alliance passengers retain their phase.
void UpdateHordeHighbankDeck(Transport* ship)
{
    bool occupied = false;
    for (WorldObject* passenger : ship->GetPassengers())
        if (Player* player = passenger->ToPlayer()) if (HordeHighbank::CanBoard(player)) { occupied = true; break; }
    if (!occupied) return;
    auto& actors = HordeHighbank::deckActors[ship->GetGUID()];
    uint32 const entries[] = {49378, 49379, 49135, 49135, 49135, 49135};
    // Deck surfaces checked against the zeppelin model. These placements are reconstructed.
    Position const positions[] = {{5,0,-4.78346f,0}, {-5,0,-5.91364f,0},
        {10,0,-3.27913f,0}, {-10,0,-4.73734f,3.14f}, {15,0,-0.66173f,0}, {-15,0,-3.56103f,3.14f}};
    for (uint32 i = 0; i < 6; ++i)
    {
        if (Creature* actor = ObjectAccessor::GetCreature(*ship, actors[i])) if (actor->IsInWorld()) continue;
        Position world = Highbank::WorldPosition(ship, positions[i]);
        if (Creature* actor = ship->SummonCreature(entries[i], world, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
        {
            actor->ClearPhases(false); actor->SetPhased(321, true, true); actor->SetReactState(REACT_PASSIVE);
            actor->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            Highbank::Attach(ship, actor, positions[i]); actors[i] = actor->GetGUID();
        }
    }
}

class npc_horde_highbank_dispatcher : public CreatureScript
{
public:
    npc_horde_highbank_dispatcher() : CreatureScript("npc_horde_highbank_dispatcher") { }
    bool OnQuestAccept(Player* player, Creature* /*creature*/, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 28590) HordeHighbank::Board(player);
        return false;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->PrepareQuestMenu(creature->GetGUID());
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(28590);
        if (creature->GetEntry() == 48993 && HordeHighbank::CanBoard(player))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Send me to the attack zeppelin.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        if (creature->GetEntry() == 49378 && player->GetQuestStatus(28591) == QUEST_STATUS_COMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Take me down to the assault force.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
        if ((creature->GetEntry() == 50268 || creature->GetEntry() == 49000) && HordeHighbank::Returning(player))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Fly me back to Krazzworks.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID()); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender != GOSSIP_SENDER_MAIN || player->PlayerTalkClass->GetGossipMenu().GetMenuId() != 28590 || !HordeHighbank::EligibleInteraction(player, creature)) return true;
        player->CLOSE_GOSSIP_MENU();
        if (action == GOSSIP_ACTION_INFO_DEF + 1 && creature->GetEntry() == 48993) HordeHighbank::Board(player);
        if (action == GOSSIP_ACTION_INFO_DEF + 2 && creature->GetEntry() == 49378 && player->GetQuestStatus(28591) == QUEST_STATUS_COMPLETE) HordeHighbank::Land(player);
        if (action == GOSSIP_ACTION_INFO_DEF + 3 && (creature->GetEntry() == 50268 || creature->GetEntry() == 49000)) HordeHighbank::StartReturn(player);
        return true;
    }
};

class npc_horde_highbank_turret : public CreatureScript
{
public:
    npc_horde_highbank_turret() : CreatureScript("npc_horde_highbank_turret") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 rider = 0; uint32 timer = 500;
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            Player* player = passenger->ToPlayer(); if (!player) return;
            if (apply)
            {
                if (!HordeHighbank::Active(player, 28591)) { player->ExitVehicle(); return; }
                rider = player->GetGUID();
            }
            else { rider = 0; HordeHighbank::QueueDeck(player); }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (timer > diff) { timer -= diff; return; } timer = 500;
            Player* player = ObjectAccessor::FindPlayer(rider);
            if (player && player->GetVehicleBase() == me && !HordeHighbank::Active(player, 28591))
                if (player->GetQuestStatus(28591) == QUEST_STATUS_COMPLETE) HordeHighbank::Land(player); else player->ExitVehicle();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (HordeHighbank::Active(player, 28591) && !player->GetVehicleBase() && creature->GetTransport() &&
            player->GetTransport() == creature->GetTransport() && creature->IsPhased(player) &&
            creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) && creature->IsWithinLOSInMap(player) &&
            creature->GetVehicleKit() && !creature->GetVehicleKit()->GetPassenger(0)) player->EnterVehicle(creature, 0);
        return true;
    }
};

class spell_horde_highbank_turret : public SpellScriptLoader
{
public:
    spell_horde_highbank_turret() : SpellScriptLoader("spell_horde_highbank_turret") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->GetEntry() == 49135; }
        SpellCastResult Check()
        {
            Player* player = GetCaster()->GetCharmerOrOwnerPlayerOrPlayerItself();
            return GetCaster()->GetEntry() == 49135 && HordeHighbank::Active(player, 28591) && player->GetVehicleBase() == GetCaster() ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }
        void Filter(std::list<WorldObject*>& targets)
        {
            targets.remove_if([this](WorldObject* object)
            { return !object->ToCreature() || (object->GetEntry() != 49124 && object->GetEntry() != 49025 && object->GetEntry() != 49060) || !object->IsPhased(GetCaster()); });
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            SpellInfo const* spell = sSpellMgr->GetSpellInfo(m_scriptSpellId); if (!spell) return;
            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                if (spell->Effects[i].TargetB.GetTarget() == TARGET_UNIT_DEST_AREA_ENEMY)
                    OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, SpellEffIndex(i), TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_horde_highbank_bombs : public SpellScriptLoader
{
public:
    spell_horde_highbank_bombs() : SpellScriptLoader("spell_horde_highbank_bombs") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        uint64 target = 0;
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer(); Creature* marker = HordeHighbank::BombTarget(player);
            if (!marker || player->IsFlying() || player->GetVehicleBase() || player->GetTransport()) return SpellCastResult::SPELL_FAILED_NOT_HERE;
            target = marker->GetGUID(); return SpellCastResult::SPELL_CAST_OK;
        }
        void Prevent(SpellEffIndex index) { PreventHitDefaultEffect(index); }
        void Place()
        {
            Player* player = GetCaster()->ToPlayer(); Creature* marker = ObjectAccessor::GetCreature(*GetCaster(), target);
            if (!HordeHighbank::Active(player, 28592) || !marker || !marker->IsPhased(player) || !marker->IsWithinDistInMap(player, 8.0f) ||
                !marker->IsWithinLOSInMap(player) || player->GetQuestObjectiveCounter(HordeHighbank::BombObjective(marker->GetEntry()))) return;
            player->KilledMonsterCredit(marker->GetEntry());
            if (Creature* bomb = player->SummonCreature(49384, *marker, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 4000))
            {
                bomb->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                bomb->CastSpell(bomb, 91795, true);
            }
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHit += SpellEffectFn(Script::Prevent, EFFECT_0, SPELL_EFFECT_SUMMON);
            OnEffectHitTarget += SpellEffectFn(Script::Prevent, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
            AfterCast += SpellCastFn(Script::Place);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_horde_highbank_return : public CreatureScript
{
public:
    npc_horde_highbank_return() : CreatureScript("npc_horde_highbank_return") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 age = 0; bool started = false, done = false; Position origin;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return HordeHighbank::FlightOwner(me) == player; }
        void Cleanup(bool arrive)
        {
            if (done) return; done = true;
            if (Player* player = HordeHighbank::FlightOwner(me)) if (player->GetVehicleBase() == me)
            {
                player->ExitVehicle(); player->SetClientControl(player, 1);
                Position const& point = arrive ? HordeHighbank::Krazz : origin;
                if (player->IsAlive() && player->IsInWorld() && player->GetMapId() == 0)
                    player->TeleportTo(0, point.GetPositionX(), point.GetPositionY(), point.GetPositionZ(), point.GetOrientation());
            }
            me->DespawnOrUnsummon(1);
        }
        void DoAction(int32 /*action*/) OVERRIDE { Cleanup(false); }
        void Unsummoned() OVERRIDE { Cleanup(false); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (!summoner || !HordeHighbank::Returning(summoner->ToPlayer())) { Cleanup(false); return; }
            origin.Relocate(*summoner); me->setActive(true); me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true); me->SetDisableGravity(true); me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (apply || done || passenger != HordeHighbank::FlightOwner(me)) return;
            done = true;
            Player* player = passenger->ToPlayer();
            if (player && player->IsInWorld() && player->IsAlive() && player->GetMapId() == 0 && !player->IsBeingTeleported())
                player->TeleportTo(0, origin.GetPositionX(), origin.GetPositionY(), origin.GetPositionZ(), origin.GetOrientation());
            me->DespawnOrUnsummon(1);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (done) return; age += diff; Player* player = HordeHighbank::FlightOwner(me);
            if (!HordeHighbank::Returning(player) || age > 170000) { Cleanup(false); return; }
            if (!started)
            {
                player->EnterVehicle(me, 0); if (player->GetVehicleBase() != me) { Cleanup(false); return; }
                Movement::MoveSplineInit move(me);
                for (G3D::Vector3 const& point : {G3D::Vector3(-4800,-6900,220), G3D::Vector3(-3800,-6900,350),
                    G3D::Vector3(-3000,-6800,350), G3D::Vector3(-2740.57f,-6529.33f,205.0f)}) move.Path().push_back(point);
                move.SetFly(); move.SetSmooth(); move.SetVelocity(35); move.Launch(); started = true;
            }
            else if (player->GetVehicleBase() != me) Cleanup(false);
            else if (me->movespline->Finalized()) Cleanup(me->GetExactDist(&HordeHighbank::Krazz) < 12.0f);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_horde_highbank_transfer : public PlayerScript
{
public:
    player_horde_highbank_transfer() : PlayerScript("player_horde_highbank_transfer") { }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetTeam() != HORDE) return;
        if (player->IsInWorld() && player->GetMapId() == 0 && player->IsAlive() && player->GetTransport() &&
            player->GetTransport()->GetEntry() == 207227 && player->GetQuestStatus(28591) == QUEST_STATUS_COMPLETE)
        { HordeHighbank::Land(player); return; }
        auto it = HordeHighbank::transfers.find(player->GetGUID()); if (it == HordeHighbank::transfers.end()) return;
        it->second.age += diff;
        if (!HordeHighbank::CanBoard(player) || it->second.age > 30000)
        { bool moved = it->second.teleport; HordeHighbank::transfers.erase(it); if (moved && player->IsInWorld() && player->IsAlive() && player->GetMapId() == 0) HordeHighbank::ReturnToKrazz(player); return; }
        Transport* ship = Highbank::Ship(player); if (!ship) return;
        Position point = Highbank::WorldPosition(ship, HordeHighbank::Deck);
        if (!it->second.teleport)
        {
            player->CastSpell(player, 91959, true); player->UpdatePhasing();
            player->TeleportTo(0, point.GetPositionX(), point.GetPositionY(), point.GetPositionZ(), point.GetOrientation());
            it->second.teleport = true; return;
        }
        if (!player->IsBeingTeleported() && !player->GetVehicleBase() && ship->IsWithinDistInMap(player, 180.0f))
        {
            Highbank::Attach(ship, player, HordeHighbank::Deck);
            player->NearTeleportTo(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ(), point.GetOrientation());
            player->RemoveAurasDueToSpell(91959); HordeHighbank::transfers.erase(it);
        }
    }
    void OnLogout(Player* player) OVERRIDE
    {
        auto pending = HordeHighbank::transfers.find(player->GetGUID());
        if (pending != HordeHighbank::transfers.end() && pending->second.teleport) HordeHighbank::ReturnToKrazz(player);
        HordeHighbank::transfers.erase(player->GetGUID()); player->RemoveAurasDueToSpell(91959);
        for (TempSummon* summon : player->GetSummons()) if (summon->GetEntry() == 50267) summon->AI()->DoAction(0);
    }
};

class npc_horde_highbank_target : public CreatureScript
{
public:
    npc_horde_highbank_target() : CreatureScript("npc_horde_highbank_target") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        void AttackStart(Unit* target) OVERRIDE
        {
            if (me->GetEntry() == 49060) { if (target) me->Attack(target, false); }
            else CombatAI::AttackStart(target);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!me->IsPhased(321)) return;
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!attacker || attacker->GetEntry() != 49135 || !HordeHighbank::Active(player, 28591) || player->GetVehicleBase() != attacker) damage = 0;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_horde_highbank_bomb : public CreatureScript
{
public:
    npc_horde_highbank_bomb() : CreatureScript("npc_horde_highbank_bomb") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon = me->ToTempSummon();
            return !summon || !IS_PLAYER_GUID(summon->GetSummonerGUID()) || summon->GetSummonerGUID() == player->GetGUID();
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_horde_highbank()
{
    new npc_horde_highbank_dispatcher(); new npc_horde_highbank_turret(); new spell_horde_highbank_turret();
    new spell_horde_highbank_bombs(); new npc_horde_highbank_return(); new player_horde_highbank_transfer();
    new npc_horde_highbank_target(); new npc_horde_highbank_bomb();
}
