/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "Group.h"
#include "QuestDef.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"
#include "SpellInfo.h"
#include "Map.h"
#include <map>
#include <set>
#include "SpellAuras.h"

namespace Crucible
{
    bool Quest(uint32 quest) { return quest >= 27861 && quest <= 27868; }
    uint32 Opponent(uint32 quest)
    {
        if (quest >= 27861 && quest <= 27863) return 46944;
        return quest == 27864 ? 46945 : quest == 27865 ? 46946 : quest == 27866 ? 46947 : quest == 27867 ? 46948 : quest == 27868 ? 46949 : 0;
    }
    bool InArena(Player const* player, bool fighting = false)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId() == 0 &&
            player->GetDistance2d(-4190.0f, -5140.0f) < 95.0f && player->GetPositionZ() < (fighting ? 60.0f : 15.0f) && !player->IsFlying();
    }
}

class npc_twilight_crucible_promoter : public CreatureScript
{
public:
    npc_twilight_crucible_promoter() : CreatureScript("npc_twilight_crucible_promoter") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        std::map<uint64, uint32> participants;
        uint64 leader = 0, opponent = 0;
        uint32 quest = 0, timer = 1000, deadline = 0, stage = 0;
        bool busy = false, resetting = false;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 1 && busy ? 1 : 0; }
        void Reset() OVERRIDE { if (busy) Cleanup(); }
        void Cleanup()
        {
            resetting = true;
            if (Creature* enemy = ObjectAccessor::GetCreature(*me, opponent))
            { enemy->AI()->DoAction(1); enemy->DespawnOrUnsummon(1); }
            participants.clear(); leader = opponent = 0; quest = stage = 0; busy = false; resetting = false;
        }
        void AddParticipant(Player* player)
        {
            if (!player || !player->IsInWorld() || player->GetMap() != me->GetMap() || !me->IsWithinDistInMap(player, 150.0f)) return;
            for (uint32 q = 27861; q <= 27868; ++q)
                if (Crucible::Opponent(q) == Crucible::Opponent(quest) && player->GetQuestStatus(q) == QUEST_STATUS_INCOMPLETE)
                { participants[player->GetGUID()] = q; break; }
        }
        void Start(Player* player, uint32 requested)
        {
            if (busy)
            {
                Player* host = ObjectAccessor::GetPlayer(*me, leader);
                if (host && player && player->GetGroup() && player->GetGroup() == host->GetGroup() &&
                    Crucible::Opponent(requested) == Crucible::Opponent(quest)) AddParticipant(player);
                return;
            }
            if (!Crucible::Quest(requested) || !player->IsAlive() || player->GetQuestStatus(requested) != QUEST_STATUS_INCOMPLETE ||
                !me->IsPhased(player) || !me->IsWithinDistInMap(player, INTERACTION_DISTANCE)) return;
            quest = requested; leader = player->GetGUID(); busy = true; stage = 0; timer = 1000; deadline = 90000;
            AddParticipant(player);
            if (Group* group = player->GetGroup())
                for (GroupReference* member = group->GetFirstMember(); member; member = member->next()) AddParticipant(member->GetSource());
            sCreatureTextMgr->SendChat(me, 0, player);
        }
        void JustSummoned(Creature* summon) OVERRIDE { opponent = summon->GetGUID(); }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE
        {
            if (!resetting && busy && summon->GetGUID() == opponent) Cleanup();
        }
        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE
        {
            if (!busy || summon->GetGUID() != opponent) return;
            for (auto const& participant : participants)
                if (Player* player = ObjectAccessor::GetPlayer(*me, participant.first))
                    if (Crucible::InArena(player, true) && player->GetQuestStatus(participant.second) == QUEST_STATUS_INCOMPLETE)
                        player->AreaExploredOrEventHappens(participant.second);
            uint8 line = quest <= 27863 ? 3 : quest == 27864 ? 5 : quest == 27865 ? 8 : quest == 27866 ? 12 : quest == 27867 ? 15 : 19;
            sCreatureTextMgr->SendChat(me, line);
            summon->DespawnOrUnsummon(15000);
            busy = false; participants.clear(); opponent = leader = 0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!busy) return;
            bool alive = false;
            for (auto const& participant : participants)
                if (Player* player = ObjectAccessor::GetPlayer(*me, participant.first))
                    if (Crucible::InArena(player, stage >= 2) && player->GetQuestStatus(participant.second) == QUEST_STATUS_INCOMPLETE) { alive = true; break; }
            if (deadline <= diff || (stage >= 2 && !alive)) { Cleanup(); return; }
            deadline -= diff;
            if (timer > diff) { timer -= diff; return; }
            timer = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, leader);
            if (!player && stage < 2)
                for (auto const& participant : participants)
                    if (Player* candidate = ObjectAccessor::GetPlayer(*me, participant.first))
                        if (Crucible::InArena(candidate)) { player = candidate; leader = candidate->GetGUID(); break; }
            if (!player && stage < 2) { Cleanup(); return; }
            if (stage == 0)
            {
                if (!alive) return;
                uint8 line = quest <= 27863 ? 1 : quest == 27864 ? 4 : quest == 27865 ? 6 : quest == 27866 ? 9 : quest == 27867 ? 14 : 17;
                sCreatureTextMgr->SendChat(me, line, player);
                timer = 10000; stage = 1;
            }
            else if (stage == 1)
            {
                if (!alive) { Cleanup(); return; }
                Creature* enemy = me->SummonCreature(Crucible::Opponent(quest), -4135.44f, -5191.27f, -9.42754f, 2.4f,
                    TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
                if (!enemy) { Cleanup(); return; }
                // An abandoned or dead initiator must not prevent a surviving group from fighting.
                for (auto const& participant : participants)
                    if (Player* target = ObjectAccessor::GetPlayer(*me, participant.first))
                        if (Crucible::InArena(target)) { enemy->AI()->AttackStart(target); break; }
                deadline = 600000; stage = 2;
            }
        }
    };
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (Crucible::Quest(quest->GetQuestId())) static_cast<AI*>(creature->AI())->Start(player, quest->GetQuestId());
        return true;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (!creature->AI()->GetData(1))
            for (uint32 q = 27861; q <= 27868; ++q)
                if (player->GetQuestStatus(q) == QUEST_STATUS_INCOMPLETE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "We're ready to enter the Crucible.", GOSSIP_SENDER_MAIN, q);
        player->SendPreparedGossip(creature); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && Crucible::Quest(action)) static_cast<AI*>(creature->AI())->Start(player, action);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_crucible_champion : public CreatureScript
{
public:
    npc_twilight_crucible_champion() : CreatureScript("npc_twilight_crucible_champion") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        EventMap events;
        bool finishing = false, transformed = false;
        uint32 skyTimer = 1000;
        std::set<uint64> skyPlayers;
        uint32 ending = 0;
        uint64 grabbed = 0;
        uint32 chargeDelay = 0, releaseTimer = 0;
        void Reset() OVERRIDE { events.Reset(); summons.DespawnAll(); }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setFaction(14);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            if (me->GetEntry() == 46944) me->SetSpeed(MOVE_RUN, 0.7f);
        }
        void EnterCombat(Unit* /*target*/) OVERRIDE
        {
            events.ScheduleEvent(1, 6000); events.ScheduleEvent(2, 12000); events.ScheduleEvent(3, 20000);
            if (me->GetEntry() != 46944) Talk(0);
        }
        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            summon->setFaction(14);
            if (summon->GetEntry() == 48591)
            {
                summon->SetReactState(REACT_PASSIVE);
                summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                summon->CastSpell(summon, 90449, true);
                summon->DespawnOrUnsummon(30000);
            }
            else if (summon->GetEntry() == 48549)
            {
                summon->SetReactState(REACT_PASSIVE);
                summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                summon->CastSpell(summon, 90391, true); summon->DespawnOrUnsummon(20000);
            }
            else if (Unit* victim = me->GetVictim()) summon->AI()->AttackStart(victim);
        }
        void SpellHitTarget(Unit* target, SpellInfo const* spell) OVERRIDE
        {
            if (me->GetEntry() == 46949 && spell->Id == 90333 && target)
                me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 90334, true);
        }
        void ClearSky()
        {
            for (uint64 guid : skyPlayers)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid)) player->RemoveAurasDueToSpell(90418);
            skyPlayers.clear();
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (action != 1) return;
            ClearSky(); summons.DespawnAll();
            if (Vehicle* vehicle = me->GetVehicleKit()) vehicle->RemoveAllPassengers();
        }
        void LavaPools()
        {
            Position const pools[] =
            {
                {-4191.1299f,-5185.3901f,-7.3212f,0}, {-4215.4302f,-5161.9199f,-7.4130f,0},
                {-4157.1401f,-5150.7998f,-7.5279f,0}, {-4200.7002f,-5113.9800f,-7.2125f,0}
            };
            for (Position const& pool : pools)
                me->SummonCreature(48549, pool.GetPositionX(), pool.GetPositionY(), pool.GetPositionZ(), 0,
                    TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000);
        }        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            ClearSky(); summons.DespawnAll();
            if (Vehicle* vehicle = me->GetVehicleKit()) vehicle->RemoveAllPassengers();
        }
        void EnterEvadeMode() OVERRIDE
        {
            ClearSky(); summons.DespawnAll();
            if (Vehicle* vehicle = me->GetVehicleKit()) vehicle->RemoveAllPassengers();
            me->DespawnOrUnsummon(1);
        }
        void ReleasePassenger()
        {
            Player* passenger = ObjectAccessor::GetPlayer(*me, grabbed);
            grabbed = 0; releaseTimer = chargeDelay = 0;
            if (passenger && passenger->GetVehicleBase() == me)
            {
                passenger->ExitVehicle();
                DoCast(passenger, 80182, true);
                me->GetMotionMaster()->MoveChase(passenger);
            }
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (me->GetEntry() != 46945 && me->GetEntry() != 46946) return;
            if (apply && passenger->ToPlayer())
            { grabbed = passenger->GetGUID(); chargeDelay = 1000; releaseTimer = 5000; }
            else if (!apply && passenger->GetGUID() == grabbed)
            { grabbed = 0; releaseTimer = chargeDelay = 0; }
        }
        void MovementInform(uint32 /*type*/, uint32 point) OVERRIDE
        {
            if (point == 83 && grabbed) ReleasePassenger();
        }
        void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
        {
            if (finishing) { damage = 0; return; }
            if (me->GetEntry() == 46947 && damage >= me->GetHealth())
            {
                damage = 0; finishing = true; ending = 5000;
                me->SetHealth(1); me->AttackStop(); me->InterruptNonMeleeSpells(true);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                summons.DespawnAll();
                Talk(2); DoCast(me, 88615, true);
                me->SetCanFly(true); me->SetDisableGravity(true);
                me->GetMotionMaster()->MovePoint(1, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 8.0f);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finishing)
            {
                if (ending > diff) { ending -= diff; return; }
                Talk(3); DoCast(me, 88614, true); me->Kill(me); return;
            }
            if (grabbed)
            {
                if (releaseTimer <= diff) ReleasePassenger();
                else
                {
                    releaseTimer -= diff;
                    if (chargeDelay && chargeDelay <= diff)
                    {
                        chargeDelay = 0;
                        me->GetMotionMaster()->MoveCharge(-4157.56f, -5141.31f, -7.74f, 30.0f, 83);
                    }
                    else if (chargeDelay) chargeDelay -= diff;
                }
                if (grabbed) return;
            }
            if (me->GetDistance2d(-4190.0f, -5140.0f) > 115.0f || me->GetPositionZ() > 20.0f) { EnterEvadeMode(); return; }
            if (!UpdateVictim()) return;
            if (me->GetEntry() == 46945 && !transformed && me->HealthBelowPct(40))
            {
                transformed = true; Talk(1);
                me->SummonCreature(47476, me->GetPositionX() + 10.0f, me->GetPositionY(), me->GetPositionZ() + 15.0f, 0,
                    TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
            }
            if (me->GetEntry() == 46948 && !transformed && me->HealthBelowPct(60))
            {
                transformed = true; Talk(1);
                float health = me->GetHealthPct();
                me->UpdateEntry(47517);
                me->SetHealth(std::max<uint32>(1, uint32(me->GetMaxHealth() * health / 100.0f)));
                me->setFaction(14);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            }
            if (me->GetEntry() == 46949 && me->HealthBelowPct(30))
            {
                if (skyTimer <= diff)
                {
                    skyTimer = 5000;
                    std::list<Player*> players; GetPlayerListInGrid(players, me, 100.0f);
                    for (Player* player : players)
                        if (Crucible::InArena(player, true))
                            if (Aura* aura = player->AddAura(90418, player))
                            { aura->SetDuration(15000); skyPlayers.insert(player->GetGUID()); }
                }
                else skyTimer -= diff;
            }
            events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (uint32 event = events.ExecuteEvent())
            {
                switch (me->GetEntry())
                {
                    case 46944:
                        if (event == 1) DoCastVictim(88482);
                        else if (event == 2) DoCastVictim(91933);
                        else DoCast(me, 83016);
                        break;
                    case 46945:
                    case 46946:
                        if (event == 1) DoCastVictim(80182);
                        else if (event == 2)
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true)) DoCast(target, 88288);
                        }
                        else Talk(1);
                        break;
                    case 46947:
                        if (event == 1) DoCast(me, 88607);
                        else if (event == 2) { Talk(1); DoCastVictim(88605); }
                        else DoCast(me, 90447);
                        break;
                    case 46948:
                    case 47517:
                        if (event == 1 && transformed && me->HealthBelowPct(40)) DoCastVictim(80182);
                        else if (event == 2 && transformed) DoCastVictim(80515);
                        else if (event == 3 && !transformed) DoCast(me, 88619);
                        break;
                    case 46949:
                        if (event == 1) DoCastVictim(90446);
                        else if (event == 2) { Talk(1); DoCastVictim(90333); }
                        else { Talk(2); DoCast(me, 90409); LavaPools(); }
                        break;
                }
                events.ScheduleEvent(event, me->GetEntry() == 46949 ? (event == 1 ? 3000 : event == 2 ? 15000 : 35000) :
                    event == 1 ? 8000 : event == 2 ? 15000 : 22000);
            }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_crucible_gloomwing : public CreatureScript
{
public:
    npc_twilight_crucible_gloomwing() : CreatureScript("npc_twilight_crucible_gloomwing") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetCanFly(true); me->SetDisableGravity(true); me->SetAnimTier(ANIM_TIER_FLY);
        }
        uint32 timer = 4000;
        void AttackStart(Unit* target) OVERRIDE { AttackStartNoMove(target); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim()) return;
            if (timer > diff) { timer -= diff; return; }
            timer = 5000;
            Unit* target = me->GetVictim();
            me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 88515, false);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_crucible()
{
    new npc_twilight_crucible_gloomwing();
    new npc_twilight_crucible_promoter();
    new npc_twilight_crucible_champion();
}
