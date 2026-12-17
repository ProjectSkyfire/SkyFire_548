/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

/* ScriptData
SDName: Stranglethorn_Vale
SD%Complete: 100
SDComment: Quest support: 592
SDCategory: Stranglethorn Vale
EndScriptData */

/* ContentData
npc_yenniku
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "SpellInfo.h"
#include "GameObject.h"
#include "GameEventMgr.h"
#include "World.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include <map>
#include <mutex>

/*######
## npc_yenniku
######*/

class npc_yenniku : public CreatureScript
{
public:
    npc_yenniku() : CreatureScript("npc_yenniku") { }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_yennikuAI(creature);
    }

    struct npc_yennikuAI : public ScriptedAI
    {
        npc_yennikuAI(Creature* creature) : ScriptedAI(creature)
        {
            bReset = false;
        }

        uint32 Reset_Timer;
        bool bReset;

        void Reset() OVERRIDE
        {
            Reset_Timer = 0;
            me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_NONE);
        }

        void SpellHit(Unit* caster, const SpellInfo* spell) OVERRIDE
        {
            if (bReset || spell->Id != 3607)
                return;

            if (Player* player = caster->ToPlayer())
            {
                if (player->GetQuestStatus(592) == QUEST_STATUS_INCOMPLETE) //Yenniku's Release
                {
                    me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_STUN);
                    me->CombatStop();                   //stop combat
                    me->DeleteThreatList();             //unsure of this
                    me->setFaction(83);                 //horde generic

                    bReset = true;
                    Reset_Timer = 60000;
                }
            }
        }

        void EnterCombat(Unit* /*who*/) OVERRIDE { }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (bReset)
            {
                if (Reset_Timer <= diff)
                {
                    EnterEvadeMode();
                    bReset = false;
                    me->setFaction(28);                     //troll, bloodscalp
                    return;
                }

                Reset_Timer -= diff;

                if (me->IsInCombat() && me->GetVictim())
                {
                    if (Player* player = me->GetVictim()->ToPlayer())
                    {
                        if (player->GetTeam() == HORDE)
                        {
                            me->CombatStop();
                            me->DeleteThreatList();
                        }
                    }
                }
             }

            //Return since we have no target
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

/*######
##
######*/


namespace KurzenRescue
{
    uint32 const QuestId = 26736;
    uint32 const Entries[3] = {43921, 43920, 43919};
    uint32 const Objectives[3] = {266964, 266965, 266966};
    Position const Prisoners[3] =
    {
        {-11589.0f, -575.0f, 33.78f, 0.0f},
        {-11583.0f, -582.0f, 33.78f, 0.0f},
        {-11579.0f, -575.0f, 33.78f, 0.0f}
    };

    Creature* Owned(Player* player, uint32 entry)
    {
        std::list<Creature*> creatures;
        GetCreatureListWithEntryInGrid(creatures, player, entry, 100.0f);
        for (Creature* creature : creatures)
            if (creature->IsAlive() && creature->GetOwnerGUID() == player->GetGUID())
                return creature;
        return nullptr;
    }

    void Sync(Player* player)
    {
        if (!player->IsAlive() || player->GetMapId() != 0 ||
            player->GetQuestStatus(QuestId) != QUEST_STATUS_INCOMPLETE ||
            player->GetDistance(-11571.2f, -568.727f, 33.684f) > 70.0f)
            return;

        // Recreate only this player's unfinished captives after login, death or
        // abandoning/reaccepting the quest. Never alter another player's scene.
        for (uint8 i = 0; i < 3; ++i)
            if (!player->GetQuestObjectiveCounter(Objectives[i]) && !Owned(player, Entries[i]))
                player->SummonCreature(Entries[i], Prisoners[i], TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 300000);
    }
}

class npc_kurzen_rescued_prisoner : public CreatureScript
{
public:
    npc_kurzen_rescued_prisoner() : CreatureScript("npc_kurzen_rescued_prisoner") { }

    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        uint32 escape = 0;
        bool Captive() const { return me->GetEntry() >= 43919 && me->GetEntry() <= 43921; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetOwnerGUID() && me->GetOwnerGUID() != player->GetGUID())
                return false;
            if (Captive())
                return me->GetOwnerGUID() == player->GetGUID() &&
                    (player->GetQuestStatus(KurzenRescue::QuestId) == QUEST_STATUS_INCOMPLETE ||
                     (escape && player->GetQuestStatus(KurzenRescue::QuestId) == QUEST_STATUS_COMPLETE));
            return player->GetQuestRewardStatus(KurzenRescue::QuestId);
        }
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            me->SetOwnerGUID(summoner->GetGUID());
            me->UpdateObjectVisibility();
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (action != 1 || !Captive() || escape)
                return;
            escape = 15000;
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(1, -11569.5f, -568.7f, 33.78f, false);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (escape)
            {
                if (escape <= diff)
                {
                    me->CastSpell(me, 64446, true); // Teleport visual; no player teleport.
                    me->DespawnOrUnsummon(700);
                    escape = 0;
                    return;
                }
                escape -= diff;
            }
            if (!me->ToTempSummon())
                return;
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
            if (!player || !player->IsAlive() || !player->IsInMap(me) || player->GetDistance(me) > 120.0f ||
                (Captive() && player->GetQuestStatus(KurzenRescue::QuestId) != QUEST_STATUS_INCOMPLETE && !escape))
                me->DespawnOrUnsummon();
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        return !player->GetQuestRewardStatus(KurzenRescue::QuestId) ||
            (creature->GetOwnerGUID() && creature->GetOwnerGUID() != player->GetGUID());
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_kurzen_prison_cage : public GameObjectScript
{
public:
    go_kurzen_prison_cage() : GameObjectScript("go_kurzen_prison_cage") { }
    bool OnGossipHello(Player* player, GameObject* cage) OVERRIDE
    {
        if (!player->IsAlive() || player->GetQuestStatus(KurzenRescue::QuestId) != QUEST_STATUS_INCOMPLETE)
            return true;
        KurzenRescue::Sync(player);
        cage->UseDoorOrButton(10000);
        for (uint8 i = 0; i < 3; ++i)
            if (!player->GetQuestObjectiveCounter(KurzenRescue::Objectives[i]))
                if (Creature* prisoner = KurzenRescue::Owned(player, KurzenRescue::Entries[i]))
                {
                    prisoner->AI()->DoAction(1);
                    player->KilledMonsterCredit(prisoner->GetEntry(), prisoner->GetGUID());
                }
        return true;
    }
};

class player_kurzen_prisoners : public PlayerScript
{
public:
    player_kurzen_prisoners() : PlayerScript("player_kurzen_prisoners") { }
    std::map<uint64, uint32> timers;
    std::mutex timerMutex;
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 0 || player->GetZoneId() != 33)
            return;
        {
            std::lock_guard<std::mutex> lock(timerMutex);
            uint32& timer = timers[player->GetGUID()];
            if (timer > diff) { timer -= diff; return; }
            timer = 3000;
        }
        KurzenRescue::Sync(player);
    }
    void OnLogout(Player* player) OVERRIDE
    {
        std::lock_guard<std::mutex> lock(timerMutex);
        timers.erase(player->GetGUID());
    }
    void OnQuestReward(Player* player, Quest const* quest, Object* /*giver*/) OVERRIDE
    {
        if (quest->GetQuestId() == KurzenRescue::QuestId)
            player->UpdateObjectVisibility();
    }
};

class world_stranglethorn_fishing : public WorldScript
{
public:
    world_stranglethorn_fishing() : WorldScript("world_stranglethorn_fishing") { }
    void OnGameEvent(bool start, uint16 eventId) OVERRIDE
    {
        char const* message = nullptr;
        if (eventId == 15)
            message = start ? "Riggle Bassbait: The Stranglethorn Fishing Extravaganza has begun! Bring 40 Speckled Tastyfish to Booty Bay to claim a prize."
                : "Riggle Bassbait: Contest fishing has ended. You have one more hour to turn in your fish in Booty Bay.";
        else if (eventId == 62 && !start)
            message = "Riggle Bassbait: This week's fishing turn-ins are closed. See you next Sunday!";
        if (message)
        {
            sWorld->SendZoneText(33, message);
            sWorld->SendZoneText(5287, message);
        }
    }
};

void AddSC_booty_bay();
void AddSC_gurubashi_arena();

void AddSC_stranglethorn_vale()
{
    AddSC_booty_bay();
    AddSC_gurubashi_arena();
    new world_stranglethorn_fishing();
    new npc_yenniku();
    new npc_kurzen_rescued_prisoner();
    new go_kurzen_prison_cage();
    new player_kurzen_prisoners();
}
