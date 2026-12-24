/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "TemporarySummon.h"
#include <list>

namespace
{
enum ReckoningIds
{
    QUEST_THE_RECKONING = 27144,
    NPC_SCENE_SYLVANAS = 45111,
    NPC_SCENE_KOLTIRA = 45112
};

enum ReckoningEvents
{
    EVENT_SCENE_LINE = 1,
    EVENT_SCENE_END
};

struct SceneLine
{
    bool koltira;
    uint8 group;
};

SceneLine const sceneLines[] =
{
    { false, 0 }, { true, 0 }, { false, 1 }, { true, 1 },
    { false, 2 }, { false, 3 }, { true, 2 }, { false, 4 },
    { false, 5 }, { true, 3 }, { false, 6 }, { false, 7 }
};
}

class npc_reckoning_sylvanas : public CreatureScript
{
public:
    npc_reckoning_sylvanas() : CreatureScript("npc_reckoning_sylvanas") { }

    struct npc_reckoning_sylvanasAI : public ScriptedAI
    {
        npc_reckoning_sylvanasAI(Creature* creature) : ScriptedAI(creature), koltiraGuid(0), line(0) { }

        EventMap events;
        uint64 koltiraGuid;
        uint8 line;

        void SetGUID(uint64 guid, int32 /*id*/ = 0) OVERRIDE
        {
            koltiraGuid = guid;
            events.ScheduleEvent(EVENT_SCENE_LINE, 1000);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            events.Update(diff);
            while (uint32 eventId = events.ExecuteEvent())
            {
                Creature* koltira = Unit::GetCreature(*me, koltiraGuid);
                if (eventId == EVENT_SCENE_LINE)
                {
                    // Do not award credit for a scene missing one of its speakers.
                    if (!koltira)
                    {
                        me->DespawnOrUnsummon();
                        return;
                    }

                    SceneLine const& current = sceneLines[line++];
                    (current.koltira ? koltira : me)->AI()->Talk(current.group);
                    events.ScheduleEvent(line < 12 ? EVENT_SCENE_LINE : EVENT_SCENE_END, 6000);
                }
                else if (eventId == EVENT_SCENE_END)
                {
                    if (koltira)
                    {
                        if (TempSummon* summon = me->ToTempSummon())
                            if (Unit* owner = summon->GetSummoner())
                                if (Player* player = owner->ToPlayer())
                                    if (player->GetQuestStatus(QUEST_THE_RECKONING) == QUEST_STATUS_INCOMPLETE && me->IsWithinDistInMap(player, 50.0f))
                                        player->KilledMonsterCredit(NPC_SCENE_SYLVANAS);
                        koltira->DespawnOrUnsummon();
                    }
                    me->DespawnOrUnsummon();
                    return;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_reckoning_sylvanasAI(creature);
    }
};

class npc_reckoning_questgiver : public CreatureScript
{
public:
    npc_reckoning_questgiver() : CreatureScript("npc_reckoning_questgiver") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QUEST_THE_RECKONING)
            StartScene(player, creature);
        return false;
    }

    // Talking to Sylvanas again replays a scene that was lost (logout, walking away, or a quest shared by
    // another player, which never calls OnQuestAccept here); the normal quest menu still opens.
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(QUEST_THE_RECKONING) == QUEST_STATUS_INCOMPLETE)
            StartScene(player, creature);
        return false;
    }

private:
    static bool HasScene(Player* player, Creature* creature)
    {
        std::list<Creature*> scenes;
        creature->GetCreatureListWithEntryInGrid(scenes, NPC_SCENE_SYLVANAS, 100.0f);
        for (Creature* scene : scenes)
            if (TempSummon* summon = scene->ToTempSummon())
                if (summon->GetSummonerGUID() == player->GetGUID())
                    return true;
        return false;
    }

    static void StartScene(Player* player, Creature* creature)
    {
        if (HasScene(player, creature))
            return;

        float x, y, z;
        creature->GetClosePoint(x, y, z, 0.0f, 3.0f, -0.35f);
        TempSummon* sylvanas = player->SummonCreature(NPC_SCENE_SYLVANAS, x, y, z, 0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 90000);
        if (!sylvanas)
            return;

        // Timed summons also clean up if the owner leaves or the scene is interrupted.
        sylvanas->SetPrivateObjectOwner(player->GetGUID());
        sylvanas->UpdateObjectVisibility();
        creature->GetClosePoint(x, y, z, 0.0f, 3.0f, 0.35f);
        TempSummon* koltira = player->SummonCreature(NPC_SCENE_KOLTIRA, x, y, z, 0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 90000);
        if (!koltira)
        {
            sylvanas->DespawnOrUnsummon();
            return;
        }

        koltira->SetPrivateObjectOwner(player->GetGUID());
        koltira->UpdateObjectVisibility();
        sylvanas->SetFacingToObject(koltira);
        koltira->SetFacingToObject(sylvanas);
        sylvanas->AI()->SetGUID(koltira->GetGUID());
    }
};

void AddSC_western_plaguelands()
{
    new npc_reckoning_questgiver();
    new npc_reckoning_sylvanas();
}
