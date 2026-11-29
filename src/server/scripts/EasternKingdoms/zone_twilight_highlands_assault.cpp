/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"
#include "CombatAI.h"
#include "CreatureTextMgr.h"

namespace TwilightAssault
{
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsAlive() && player->GetMapId() == 0 && player->GetZoneId() == 4922 &&
            player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }

    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        Unit* owner = summon ? summon->GetSummoner() : nullptr;
        if (!owner) return nullptr;
        if (Player* player = owner->ToPlayer()) return player;
        Creature* base = owner->ToCreature();
        Unit* summoner = base && base->ToTempSummon() ? base->ToTempSummon()->GetSummoner() : nullptr;
        return summoner ? summoner->ToPlayer() : nullptr;
    }

    uint32 DropQuest(Player const* player) { return player->GetTeam() == ALLIANCE ? 27490 : 27491; }
    Position const Drop = {-4423.11f, -4502.32f, 204.273f, 0.0f};
}

class npc_twilight_assault_passenger : public CreatureScript
{
public:
    npc_twilight_assault_passenger() : CreatureScript("npc_twilight_assault_passenger") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            Player* owner = TwilightAssault::Owner(me);
            return !me->ToTempSummon() || owner == player;
        }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            if (me->GetEntry() == 45877)
                if (Player* player = TwilightAssault::Owner(me)) me->CastSpell(me, player->GetTeam() == ALLIANCE ? 89436 : 89437, true);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->ToTempSummon())
            {
                Player* player = TwilightAssault::Owner(me);
                if (!player || !player->IsInWorld() || !TwilightAssault::Active(player, TwilightAssault::DropQuest(player)))
                { me->DespawnOrUnsummon(1); return; }
            }
            CombatAI::UpdateAI(diff);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_assault_flight : public CreatureScript
{
public:
    npc_twilight_assault_flight() : CreatureScript("npc_twilight_assault_flight") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        bool departing = false;
        uint32 quest = 0;
        uint32 slot = 0;
        void SetData(uint32 /*id*/, uint32 value) OVERRIDE
        {
            slot = value;
            if (Player* player = TwilightAssault::Owner(me))
                me->GetMotionMaster()->MoveFollow(player, 5.0f + slot * 2.0f, 2.1f + slot * 0.9f);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightAssault::Owner(me) == player; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner->ToPlayer();
            if (!player) { me->DespawnOrUnsummon(1); return; }
            quest = TwilightAssault::DropQuest(player);
            me->setActive(true);
            me->SetReactState(REACT_PASSIVE);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetCanFly(true); me->SetDisableGravity(true); me->SetAnimTier(ANIM_TIER_FLY);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (departing) return;
            if (check > diff) { check -= diff; return; }
            check = 500;
            Player* player = TwilightAssault::Owner(me);
            bool atDrop = player && player->GetExactDist(&TwilightAssault::Drop) <= 13.0f;
            if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId() != me->GetMapId() ||
                (!TwilightAssault::Active(player, quest) && !(atDrop && player->GetQuestStatus(quest) == QUEST_STATUS_COMPLETE)) || !me->IsWithinDistInMap(player, 180.0f))
            { me->DespawnOrUnsummon(1); return; }
            if (!atDrop || me->GetExactDist(&TwilightAssault::Drop) > 25.0f || !player->IsWithinLOSInMap(me)) return;
            departing = true;
            if (Vehicle* vehicle = me->GetVehicleKit())
                if (Unit* passenger = vehicle->GetPassenger(1))
                {
                    passenger->ExitVehicle();
                    passenger->CastSpell(passenger, 58506, true);
                    if (Creature* agent = passenger->ToCreature()) agent->DespawnOrUnsummon(2000);
                }
            if (!slot) player->KilledMonsterCredit(45877);
            Movement::MoveSplineInit away(me);
            away.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
            away.Path().push_back(G3D::Vector3(me->GetPositionX() + 20.0f, me->GetPositionY() - 30.0f, me->GetPositionZ() + 30.0f));
            away.Path().push_back(G3D::Vector3(me->GetPositionX() + 70.0f, me->GetPositionY() - 70.0f, me->GetPositionZ() + 60.0f));
            away.SetFly(); away.SetSmooth(); away.SetWalk(false); away.SetVelocity(15.0f);
            me->DespawnOrUnsummon(away.Launch() + 500);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_assault_dispatcher : public CreatureScript
{
public:
    npc_twilight_assault_dispatcher() : CreatureScript("npc_twilight_assault_dispatcher") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(27490);
        if (TwilightAssault::Active(player, TwilightAssault::DropQuest(player)) &&
            creature->GetEntry() == (player->GetTeam() == ALLIANCE ? 45904u : 45947u))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to escort the squad to the Twilight Gate.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1 ||
            player->PlayerTalkClass->GetGossipMenu().GetMenuId() != 27490 ||
            !TwilightAssault::Active(player, TwilightAssault::DropQuest(player)) || player->IsInCombat() ||
            !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !creature->IsWithinLOSInMap(player) ||
            creature->GetEntry() != (player->GetTeam() == ALLIANCE ? 45904u : 45947u)) return true;
        player->CLOSE_GOSSIP_MENU();
        uint32 entry = player->GetTeam() == ALLIANCE ? 45881 : 45942;
        std::list<Creature*> nearby;
        player->GetCreatureListWithEntryInGrid(nearby, entry, 200.0f);
        for (Creature* flight : nearby)
            if (TwilightAssault::Owner(flight) == player) return true;
        std::vector<Creature*> flights;
        for (uint32 slot = 0; slot < 3; ++slot)
        {
            Creature* flight = player->SummonCreature(entry, player->GetPositionX() + 3.0f + slot * 2.0f,
                player->GetPositionY() + 3.0f, player->GetPositionZ() + 3.0f, player->GetOrientation(),
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 600000);
            if (!flight)
            {
                for (Creature* existing : flights) existing->DespawnOrUnsummon(1);
                return true;
            }
            flights.push_back(flight);
            flight->AI()->SetData(0, slot);
        }
        player->KilledMonsterCredit(45902);
        player->SummonCreature(45877, TwilightAssault::Drop, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 600000);
        return true;
    }
};

class spell_twilight_assault_artillery : public SpellScriptLoader
{
public:
    spell_twilight_assault_artillery() : SpellScriptLoader("spell_twilight_assault_artillery") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        uint64 target = 0;
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!TwilightAssault::Active(player, GetSpellInfo()->Id == 85478 ? 27496 : 27497))
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            Position const* destination = GetExplTargetDest();
            if (!destination) destination = player;
            float nearest = 30.0f;
            for (uint32 entry : {45862u, 45863u, 45864u, 45865u})
            {
                std::list<Creature*> buildings;
                player->GetCreatureListWithEntryInGrid(buildings, entry, 100.0f);
                for (Creature* building : buildings)
                    if (building->IsPhased(player) && building->GetExactDist(destination) < nearest && player->IsWithinLOSInMap(building))
                    { target = building->GetGUID(); nearest = building->GetExactDist(destination); }
            }
            return target ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_BAD_TARGETS;
        }
        void Impact()
        {
            Creature* building = ObjectAccessor::GetCreature(*GetCaster(), target);
            if (!building) return;
            static uint32 const impacts[] = {85485, 85486, 85489, 85493};
            building->CastSpell(building, impacts[building->GetEntry() - 45862], true);
            GetCaster()->ToPlayer()->KilledMonsterCredit(building->GetEntry());
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            AfterCast += SpellCastFn(Script::Impact);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_twilight_assault_signal : public SpellScriptLoader
{
public:
    spell_twilight_assault_signal() : SpellScriptLoader("spell_twilight_assault_signal") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !TwilightAssault::Active(player, player->GetTeam() == ALLIANCE ? 27498 : 27499) || player->IsFlying() || player->GetVehicleBase())
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            // The northern gate tower has distinct ground and rooftop navigation surfaces.
            return player->GetDistance2d(-4348.686f, -4567.275f) <= 18.0f &&
                player->GetPositionZ() >= 213.0f && player->GetPositionZ() <= 224.0f ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_HERE;
        }
        void SuppressMissingTrigger(SpellEffIndex effect) { PreventHitDefaultEffect(effect); }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHitTarget += SpellEffectFn(Script::SuppressMissingTrigger, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_twilight_assault_mountain : public CreatureScript
{
public:
    npc_twilight_assault_mountain() : CreatureScript("npc_twilight_assault_mountain") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool credited = false;
        uint32 age = 0;
        uint32 stage = 0;
        void Say(uint32 group)
        {
            if (Player* player = TwilightAssault::Owner(me)) sCreatureTextMgr->SendChat(me, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightAssault::Owner(me) == player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setActive(true); me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            Say(0);
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != EFFECT_MOTION_TYPE || id != 1 || credited) return;
            Player* player = TwilightAssault::Owner(me);
            uint32 quest = player && player->GetTeam() == ALLIANCE ? 27494 : 27495;
            if (TwilightAssault::Active(player, quest) && player->GetDistance(-4482.83f, -4443.8f, 253.916f) <= 40.0f)
                player->KillCreditGO(205590);
            credited = true; me->DespawnOrUnsummon(2000);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            age += diff;
            Player* player = TwilightAssault::Owner(me);
            if (!player || !player->IsInWorld() || !player->IsAlive() || age > 30000) { me->DespawnOrUnsummon(1); return; }
            if (!stage && age >= 3000) { Say(1); stage = 1; }
            if (stage == 1 && age >= 6500)
            {
                Say(2); stage = 2;
                me->GetMotionMaster()->MoveJump(-4436.68f, -4331.21f, 318.684f, 20.0f, 45.0f, 1);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_twilight_assault_explosives : public GameObjectScript
{
public:
    go_twilight_assault_explosives() : GameObjectScript("go_twilight_assault_explosives") { }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE
    {
        uint32 quest = player->GetTeam() == ALLIANCE ? 27494 : 27495;
        if (!TwilightAssault::Active(player, quest) || player->IsInCombat() || player->IsFlying() || player->GetVehicleBase() ||
            !object->IsPhased(player) || !object->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !object->IsWithinLOSInMap(player)) return true;
        std::list<Creature*> mountains;
        player->GetCreatureListWithEntryInGrid(mountains, 45986, 200.0f);
        for (Creature* mountain : mountains)
            if (TwilightAssault::Owner(mountain) == player) return true;
        // Credit follows the giant's departure; other players retain their own usable crate.
        if (Creature* mountain = player->SummonCreature(45986, -4455.66f, -4464.14f, 231.101f, 5.3524f,
            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 32000)) mountain->CastSpell(mountain, 85238, true);
        return true;
    }
};

class npc_twilight_citadel_squad_actor : public CreatureScript
{
public:
    npc_twilight_citadel_squad_actor() : CreatureScript("npc_twilight_citadel_squad_actor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightAssault::Owner(me) == player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setActive(true); me->SetReactState(REACT_PASSIVE);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            if (me->GetEntry() != 46163) me->CastSpell(me, 58506, true);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_citadel_squad : public CreatureScript
{
public:
    npc_twilight_citadel_squad() : CreatureScript("npc_twilight_citadel_squad") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        std::vector<uint64> agents;
        uint64 adversary = 0;
        uint32 quest = 0, stage = 0, timer = 2000, age = 0;
        bool paused = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightAssault::Owner(me) == player; }
        void Cleanup()
        {
            for (uint64 guid : agents)
                if (Creature* agent = ObjectAccessor::GetCreature(*me, guid)) agent->DespawnOrUnsummon(1);
            if (Creature* cho = ObjectAccessor::GetCreature(*me, adversary)) cho->DespawnOrUnsummon(1);
            me->DespawnOrUnsummon(1);
        }
        void Say(uint32 group)
        {
            if (Player* player = TwilightAssault::Owner(me)) sCreatureTextMgr->SendChat(me, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner->ToPlayer();
            if (!player) { me->DespawnOrUnsummon(1); return; }
            quest = player->GetTeam() == ALLIANCE ? 27502 : 27503;
            me->setActive(true); me->SetReactState(REACT_PASSIVE); me->SetWalk(true);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->CastSpell(me, 58506, true);
            for (uint32 i = 0; i < 9; ++i)
            {
                Creature* agent = me->SummonCreature(player->GetTeam() == ALLIANCE ? 46113 : 46118, *me,
                    TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 240000);
                if (!agent) { Cleanup(); return; }
                agents.push_back(agent->GetGUID()); agent->SetWalk(true);
                agent->GetMotionMaster()->MoveFollow(me, 2.0f + i / 3 * 2.0f, 2.3f + i % 3 * 0.8f);
            }
            player->KilledMonsterCredit(player->GetTeam() == ALLIANCE ? 46076 : 46117);
            Say(0);
        }
        void Walk()
        {
            // Stop below the bend, with Cho'gall farther up the ramp.
            // This route fits the navigation corridor without crossing the retaining wall.
            me->GetMotionMaster()->MovePoint(1, -4466.667f, -4433.067f, 256.533f);
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type == POINT_MOTION_TYPE && id == 1 && stage == 1)
            { stage = 2; timer = 1000; }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            age += diff;
            Player* player = TwilightAssault::Owner(me);
            if (!player || !player->IsInWorld() || !TwilightAssault::Active(player, quest) || age > 210000 || !me->IsWithinDistInMap(player, 120.0f))
            { Cleanup(); return; }
            if (stage == 1)
            {
                bool wait = !me->IsWithinDistInMap(player, 35.0f) || player->IsFlying() || player->GetVehicleBase();
                if (wait && !paused) { me->GetMotionMaster()->Clear(); me->GetMotionMaster()->MoveIdle(); paused = true; }
                else if (!wait && paused) { paused = false; Walk(); }
                return;
            }
            if (timer > diff) { timer -= diff; return; }
            switch (stage)
            {
                case 0: stage = 1; Walk(); break;
                case 2:
                    if (!me->IsWithinDistInMap(player, 35.0f) || player->IsFlying() || player->GetVehicleBase()) { timer = 1000; break; }
                    Say(1); stage = 3; timer = 2500; break;
                case 3:
                {
                    Creature* cho = player->SummonCreature(46163, -4479.073f, -4405.655f, 260.533f, 5.126f,
                        TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000);
                    if (!cho) { Cleanup(); return; }
                    adversary = cho->GetGUID(); Say(2); stage = 4; timer = 2000; break;
                }
                case 4:
                    Say(3);
                    for (uint64 guid : agents)
                        if (Creature* agent = ObjectAccessor::GetCreature(*me, guid))
                        { agent->SetWalk(false); agent->GetMotionMaster()->MovePoint(2, -4476.5f, -4411.0f, 260.0f); }
                    stage = 5; timer = 2500; break;
                case 5:
                {
                    Creature* cho = ObjectAccessor::GetCreature(*me, adversary);
                    if (!cho || !me->IsWithinDistInMap(player, 60.0f) || player->IsFlying() || player->GetVehicleBase()) { Cleanup(); return; }
                    // Use the single-target native blast. The scene must never damage bystanders.
                    for (uint64 guid : agents)
                        if (Creature* agent = ObjectAccessor::GetCreature(*me, guid))
                        {
                            agent->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            cho->CastSpell(agent, 86029, true); cho->Kill(agent);
                            agent->DespawnOrUnsummon(5000);
                        }
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    cho->CastSpell(me, 86029, true);
                    player->KilledMonsterCredit(46121);
                    cho->Kill(me); me->DespawnOrUnsummon(5000); cho->DespawnOrUnsummon(8000);
                    stage = 6; break;
                }
                default: break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_citadel_dispatcher : public CreatureScript
{
public:
    npc_twilight_citadel_dispatcher() : CreatureScript("npc_twilight_citadel_dispatcher") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->PlayerTalkClass->GetGossipMenu().SetMenuId(27502);
        if (TwilightAssault::Active(player, player->GetTeam() == ALLIANCE ? 27502 : 27503) &&
            creature->GetEntry() == (player->GetTeam() == ALLIANCE ? 46076u : 46117u))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready. Let's move out.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID()); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1 ||
            player->PlayerTalkClass->GetGossipMenu().GetMenuId() != 27502 || !player->IsAlive() || player->IsInCombat() ||
            player->IsFlying() || player->GetVehicleBase() || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) ||
            !creature->IsWithinLOSInMap(player) || !creature->IsPhased(player) ||
            creature->GetEntry() != (player->GetTeam() == ALLIANCE ? 46076u : 46117u) ||
            !TwilightAssault::Active(player, player->GetTeam() == ALLIANCE ? 27502 : 27503)) return true;
        player->CLOSE_GOSSIP_MENU();
        uint32 entry = player->GetTeam() == ALLIANCE ? 46114 : 46119;
        std::list<Creature*> squads; player->GetCreatureListWithEntryInGrid(squads, entry, 200.0f);
        for (Creature* squad : squads) if (TwilightAssault::Owner(squad) == player) return true;
        player->SummonCreature(entry, *creature, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 240000);
        return true;
    }
};

void AddSC_twilight_highlands_assault()
{
    new npc_twilight_assault_passenger();
    new npc_twilight_assault_flight();
    new npc_twilight_assault_dispatcher();
    new spell_twilight_assault_artillery();
    new spell_twilight_assault_signal();
    new go_twilight_assault_explosives();
    new npc_twilight_assault_mountain();
    new npc_twilight_citadel_squad_actor();
    new npc_twilight_citadel_squad();
    new npc_twilight_citadel_dispatcher();
}
