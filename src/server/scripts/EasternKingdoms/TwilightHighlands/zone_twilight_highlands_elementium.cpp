/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CombatAI.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "CreatureTextMgr.h"
#include "SpellScript.h"
#include "ScriptedGossip.h"
#include "PathGenerator.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Vehicle.h"
#include "Chat.h"

namespace Elementium
{
    uint32 Original(uint32 entry)
    {
        switch (entry)
        {
            case 46270: return 46259;
            case 46272: return 46256;
            case 46273: return 46258;
            default: return entry;
        }
    }
    uint32 Weakened(uint32 entry)
    {
        switch (entry)
        {
            case 46259: return 46270;
            case 46256: return 46272;
            case 46258: return 46273;
            default: return 0;
        }
    }
}

class npc_twilight_portal_ascendant : public CreatureScript
{
public:
    npc_twilight_portal_ascendant() : CreatureScript("npc_twilight_portal_ascendant") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature), original(Elementium::Original(creature->GetEntry())) { }
        uint32 original;
        void Reset() OVERRIDE
        {
            CombatAI::Reset();
            if (me->GetEntry() != original)
                me->UpdateEntry(original);
        }
        void SetGUID(uint64 guid, int32 type) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (type != 1 || !player || !player->IsAlive() || player->GetQuestStatus(27659) != QUEST_STATUS_INCOMPLETE ||
                !me->IsAlive() || me->IsInCombat() || me->IsInEvadeMode() || me->GetEntry() != original ||
                !me->IsPhased(player) || !me->IsWithinDistInMap(player, 45.0f))
                return;
            uint32 weakened = Elementium::Weakened(original);
            if (!weakened || !me->UpdateEntry(weakened))
                return;
            me->SetHealth(me->GetMaxHealth());
            me->SetLootRecipient(player);
            me->CastSpell(me, original == 46258 ? 86322 : original == 46259 ? 86313 : 86323, true);
            AttackStart(player);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_twilight_portal_controller : public GameObjectScript
{
public:
    go_twilight_portal_controller() : GameObjectScript("go_twilight_portal_controller") { }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE
    {
        if (!player->IsAlive() || player->IsInCombat() || player->GetQuestStatus(27659) != QUEST_STATUS_INCOMPLETE ||
            !object->IsPhased(player) || !object->IsWithinDistInMap(player, INTERACTION_DISTANCE))
            return true;
        uint32 entry = object->GetEntry() == 206018 ? 46258 : object->GetEntry() == 206019 ? 46259 : 46256;
        if (Creature* ascendant = object->FindNearestCreature(entry, 45.0f))
            if (ascendant->IsAIEnabled)
                ascendant->AI()->SetGUID(player->GetGUID(), 1);
        return true;
    }
};

namespace Elementium
{
    uint32 WaterQuest(Player const* player)
    {
        uint32 quest = player->GetTeam() == ALLIANCE ? 27719 : 27798;
        return player->IsAlive() && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE &&
            !player->GetQuestObjectiveCounter(player->GetTeam() == ALLIANCE ? 262471 : 267485) ? quest : 0;
    }
    Creature* Corpse(Player* player)
    {
        std::list<Creature*> bodies;
        GetCreatureListWithEntryInGrid(bodies, player, 46819, 15.0f);
        for (Creature* corpse : bodies)
            if (!corpse->ToTempSummon() && corpse->IsPhased(player))
                return corpse;
        return nullptr;
    }
    Player* Summoner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        return summon && summon->GetSummoner() ? summon->GetSummoner()->ToPlayer() : nullptr;
    }
}

class npc_twilight_finlay : public CreatureScript
{
public:
    npc_twilight_finlay() : CreatureScript("npc_twilight_finlay") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return !me->ToTempSummon() || Elementium::Summoner(me) == player;
        }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->RemoveAurasDueToSpell(87259);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->RemoveFlag(UNIT_FIELD_FLAGS2, UNIT_FLAG2_FEIGN_DEATH);
            me->SetUInt32Value(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->CastSpell(me, 87256, true);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_water_of_life : public CreatureScript
{
public:
    npc_twilight_water_of_life() : CreatureScript("npc_twilight_water_of_life") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), ghost(0), timer(1500), lifetime(60000), line(0)
        {
            me->SetReactState(REACT_PASSIVE);
        }
        uint64 ghost;
        uint32 timer;
        uint32 lifetime;
        uint8 line;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (TempSummon* summon = me->ToTempSummon())
                summon->SetTempSummonType(TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
            Player* player = summoner->ToPlayer();
            Creature* corpse = player ? Elementium::Corpse(player) : nullptr;
            if (!player || !Elementium::WaterQuest(player) || !corpse || corpse->ToTempSummon() || !corpse->IsPhased(player))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            if (Creature* spirit = player->SummonCreature(46819, corpse->GetPositionX(), corpse->GetPositionY(), corpse->GetPositionZ() + 1.5f,
                corpse->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 65000))
            {
                ghost = spirit->GetGUID();
                spirit->SetFacingToObject(player);
                spirit->CastSpell(spirit, 87254, true);
            }
        }
        void Cleanup()
        {
            if (Creature* spirit = ObjectAccessor::GetCreature(*me, ghost))
                spirit->DespawnOrUnsummon(1);
            me->DespawnOrUnsummon(1);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Elementium::Summoner(me);
            Creature* spirit = ObjectAccessor::GetCreature(*me, ghost);
            if (!player || !Elementium::WaterQuest(player) || !spirit || !spirit->IsPhased(player) || !spirit->IsWithinDistInMap(player, 40.0f) || lifetime <= diff)
            {
                Cleanup();
                return;
            }
            lifetime -= diff;
            if (timer > diff) { timer -= diff; return; }
            if (line < 9)
            {
                sCreatureTextMgr->SendChat(spirit, line++, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
                timer = 5000;
            }
            else
            {
                player->KilledMonsterCredit(46819);
                Cleanup();
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_twilight_water_of_life : public SpellScriptLoader
{
public:
    spell_twilight_water_of_life() : SpellScriptLoader("spell_twilight_water_of_life") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !Elementium::WaterQuest(player) || player->IsInCombat())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            Creature* corpse = Elementium::Corpse(player);
            if (!corpse || corpse->ToTempSummon() || !corpse->IsPhased(player))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            for (TempSummon* summon : player->GetSummons())
                if (summon->IsInWorld() && summon->GetEntry() == 46848)
                    return SpellCastResult::SPELL_FAILED_NOT_READY;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

namespace Elementium
{
    uint32 RideQuest(Player const* player) { return player->GetTeam() == ALLIANCE ? 27720 : 28885; }
    Creature* Goldmine(Player const* player)
    {
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry() == 46513)
                return summon;
        return nullptr;
    }
    bool NeedsGoldmine(Player const* player)
    {
        uint32 quest = RideQuest(player);
        return player->IsAlive() && !player->GetQuestRewardStatus(27745) && player->GetQuestStatus(27745) != QUEST_STATUS_COMPLETE &&
            (player->GetQuestRewardStatus(quest) || player->GetQuestStatus(quest) == QUEST_STATUS_COMPLETE);
    }
    void RecoverGoldmine(Player* player)
    {
        if (!player->IsInWorld() || player->GetZoneId() != 4922 || player->GetAreaId() != 5474 || !NeedsGoldmine(player) ||
            player->IsFlying() || player->GetVehicleBase() || Goldmine(player))
            return;
        if (player->SummonCreature(46513, player->GetPositionX() + 1.0f, player->GetPositionY(), player->GetPositionZ(),
            player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1800000))
            player->UpdateObjectVisibility();
    }
}

class player_twilight_goldmine : public PlayerScript
{
public:
    player_twilight_goldmine() : PlayerScript("player_twilight_goldmine") { }
    void OnLogin(Player* player, bool /*first*/) OVERRIDE { Elementium::RecoverGoldmine(player); }
    void OnUpdateZone(Player* player, uint32 /*zone*/, uint32 /*area*/) OVERRIDE { Elementium::RecoverGoldmine(player); }
    void OnUpdate(Player* player, uint32 /*diff*/) OVERRIDE
    {
        if (player->GetAreaId() == 5474)
            Elementium::RecoverGoldmine(player);
    }
};

class npc_twilight_goldmine_cart : public CreatureScript
{
public:
    npc_twilight_goldmine_cart() : CreatureScript("npc_twilight_goldmine_cart") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), started(false), finished(false), timeout(120000)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        EventMap speech;
        bool started;
        bool finished;
        uint32 timeout;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Elementium::Summoner(me) == player; }
        void SetData(uint32 type, uint32 /*value*/) OVERRIDE
        {
            Player* player = Elementium::Summoner(me);
            if (type != 1 || started || !player || !player->IsAlive() || player->GetQuestStatus(Elementium::RideQuest(player)) != QUEST_STATUS_INCOMPLETE ||
                player->GetVehicleBase() || player->GetTransport())
                return;
            Movement::PointsArray route;
            Position start; me->GetPosition(&start);
            Position const sections[] =
            {
                {-5364.7998f, -4416.8003f, 405.1734f, 0},
                {-5437.6001f, -4510.9336f, 362.5067f, 0},
                {-5457.8667f, -4504.0000f, 358.7734f, 0},
                {-5440.0000f, -4513.6001f, 341.9734f, 0},
                {-5454.27f, -4459.43f, 328.491f, 0}
            };
            bool complete = true;
            for (Position const& end : sections)
            {
                PathGenerator path(me);
                path.SetUseStraightPath(true);
                path.SetPathLengthLimit(1000.0f);
                if (!path.CalculatePath(start.GetPositionX(), start.GetPositionY(), start.GetPositionZ(),
                        end.GetPositionX(), end.GetPositionY(), end.GetPositionZ()) || path.GetPathType() != PATHFIND_NORMAL ||
                    path.GetPath().size() < 2 || (path.GetActualEndPosition() - G3D::Vector3(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ())).squaredLength() > 16.0f)
                {
                    complete = false;
                    break;
                }
                auto const& points = path.GetPath();
                route.insert(route.end(), points.begin() + (route.empty() ? 0 : 1), points.end());
                start.Relocate(end);
            }
            if (!complete || route.size() < 2)
            {
                ChatHandler(player->GetSession()).SendSysMessage("The cart cannot get moving. Try speaking with Goldmine again.");
                me->DespawnOrUnsummon(1);
                return;
            }
            player->EnterVehicle(me, 0);
            if (player->GetVehicleBase() != me)
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            started = true;
            player->KilledMonsterCredit(46472);
            me->CastSpell(me, 87955, true);
            Movement::MoveSplineInit init(me);
            init.Path() = route;
            init.SetWalk(false);
            init.SetVelocity(18.0f);
            // Keep the navigation points on the tunnel floor; smoothing can cut through walls.
            uint32 duration = init.Launch();
            speech.ScheduleEvent(1, std::max(1000u, duration / 5));
            speech.ScheduleEvent(2, duration / 2);
            speech.ScheduleEvent(3, duration * 7 / 10);
            speech.ScheduleEvent(4, duration * 9 / 10);
            if (Creature* pilot = me->GetVehicleKit()->GetPassenger(1) ? me->GetVehicleKit()->GetPassenger(1)->ToCreature() : nullptr)
                sCreatureTextMgr->SendChat(pilot, 0, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (!apply && started && !finished && passenger->GetTypeId() == TypeID::TYPEID_PLAYER)
            {
                finished = true;
                me->DespawnOrUnsummon(1);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!started || finished)
                return;
            Player* player = Elementium::Summoner(me);
            if (!player || !player->IsAlive() || player->GetQuestStatus(Elementium::RideQuest(player)) != QUEST_STATUS_INCOMPLETE || timeout <= diff)
            {
                finished = true;
                if (player && player->GetVehicleBase() == me)
                    player->ExitVehicle();
                me->DespawnOrUnsummon(1);
                return;
            }
            timeout -= diff;
            speech.Update(diff);
            if (uint32 group = speech.ExecuteEvent())
                if (Unit* passenger = me->GetVehicleKit()->GetPassenger(1))
                    if (Creature* pilot = passenger->ToCreature())
                        sCreatureTextMgr->SendChat(pilot, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
            if (me->movespline->Finalized())
            {
                finished = true;
                if (player->GetVehicleBase() == me)
                {
                    player->ExitVehicle();
                    if (me->GetDistance(-5454.27f, -4459.43f, 328.491f) < 5.0f)
                    {
                        player->KilledMonsterCredit(46459);
                        Elementium::RecoverGoldmine(player);
                    }
                }
                me->DespawnOrUnsummon(1);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_goldmine : public CreatureScript
{
public:
    npc_twilight_goldmine() : CreatureScript("npc_twilight_goldmine") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), check(1000)
        {
            me->SetReactState(REACT_PASSIVE);
        }
        uint32 check;
        bool runesAnnounced = false;
        EventMap narration;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (Creature* vehicle = me->GetVehicleCreatureBase())
                return Elementium::Summoner(vehicle) == player;
            if (me->ToTempSummon())
                return Elementium::Summoner(me) == player && Elementium::NeedsGoldmine(player);
            return !Elementium::NeedsGoldmine(player) || !Elementium::Goldmine(player);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (me->GetEntry() != 46513 || !summoner->ToPlayer())
                return;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            me->GetMotionMaster()->MoveFollow(summoner, 3.0f, 2.0f);
            summoner->UpdateObjectVisibility();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->GetEntry() != 46513 || !me->ToTempSummon())
                return;
            narration.Update(diff);
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = Elementium::Summoner(me);
            if (!player || !Elementium::NeedsGoldmine(player) || player->GetZoneId() != 4922 || !me->IsWithinDistInMap(player, 120.0f))
            {
                me->DespawnOrUnsummon(1);
                if (player)
                    player->UpdateObjectVisibility();
                return;
            }
            if (!runesAnnounced && player->GetQuestStatus(27744) == QUEST_STATUS_COMPLETE)
            {
                runesAnnounced = true;
                narration.ScheduleEvent(1, 1);
            }
            if (uint32 event = narration.ExecuteEvent())
            {
                sCreatureTextMgr->SendChat(me, event == 1 ? 4 : event == 2 ? 5 : 6, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
                if (event < 3)
                    narration.ScheduleEvent(event + 1, 2500);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, 0, true);
        if (creature->GetEntry() == 46243 && player->GetQuestStatus(Elementium::RideQuest(player)) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready for the mine cart ride.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1 || creature->GetEntry() != 46243 ||
            !player->IsAlive() || player->IsInCombat() || player->GetQuestStatus(Elementium::RideQuest(player)) != QUEST_STATUS_INCOMPLETE ||
            !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE))
            return true;
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry() == 46485)
                return true;
        if (Creature* cart = player->SummonCreature(46485, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 125000))
            cart->AI()->SetData(1, 1);
        return true;
    }
};

class go_twilight_depths_rune : public GameObjectScript
{
public:
    go_twilight_depths_rune() : GameObjectScript("go_twilight_depths_rune") { }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE
    {
        if (!player->IsAlive() || !object->IsPhased(player) || !object->IsWithinDistInMap(player, INTERACTION_DISTANCE))
            return true;
        if (player->GetQuestStatus(27744) != QUEST_STATUS_INCOMPLETE)
            return true;
        // Goober use supplies the native gameobject objective credit.
        uint32 objective = object->GetEntry() == 206314 ? 265463 : object->GetEntry() == 206312 ? 265464 : 265465;
        if (!player->GetQuestObjectiveCounter(objective))
        {
            object->SendCustomAnim(0);
            if (object->GetEntry() != 206313)
                if (Creature* goldmine = Elementium::Goldmine(player))
                    sCreatureTextMgr->SendChat(goldmine, object->GetEntry() == 206314 ? 2 : 3, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
        }
        return false;
    }
};

class spell_twilight_fire_portal : public SpellScriptLoader
{
public:
    spell_twilight_fire_portal() : SpellScriptLoader("spell_twilight_fire_portal") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !player->IsAlive() || player->GetQuestStatus(27745) != QUEST_STATUS_INCOMPLETE || !player->HasItemCount(62394, 1) ||
                player->GetMapId() != 0 || player->GetAreaId() != 5474)
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            GameObject* portal = player->FindNearestGameObject(301087, 20.0f);
            return portal && portal->IsPhased(player) ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_REQUIRES_SPELL_FOCUS;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_twilight_earth_rune : public CreatureScript
{
public:
    npc_twilight_earth_rune() : CreatureScript("npc_twilight_earth_rune") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !player->GetQuestRewardStatus(27744) && !player->GetQuestObjectiveCounter(265462); }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(27744) == QUEST_STATUS_INCOMPLETE && !player->GetQuestObjectiveCounter(265462) &&
            player->IsAlive() && creature->IsPhased(player) && creature->IsWithinDistInMap(player, INTERACTION_DISTANCE))
        {
            player->KilledMonsterCredit(46671);
            player->CastSpell(player, 86957, true);
            if (Creature* goldmine = Elementium::Goldmine(player))
                sCreatureTextMgr->SendChat(goldmine, 0, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
            player->UpdateObjectVisibility();
            return true;
        }
        player->PrepareGossipMenu(creature, 0, true);
        player->SendPreparedGossip(creature);
        return true;
    }
};

void AddSC_twilight_highlands_elementium()
{
    new npc_twilight_earth_rune();
    new go_twilight_depths_rune();
    new spell_twilight_fire_portal();
    new player_twilight_goldmine();
    new npc_twilight_goldmine_cart();
    new npc_twilight_goldmine();
    new npc_twilight_finlay();
    new npc_twilight_water_of_life();
    new spell_twilight_water_of_life();
    new npc_twilight_portal_ascendant();
    new go_twilight_portal_controller();
}
