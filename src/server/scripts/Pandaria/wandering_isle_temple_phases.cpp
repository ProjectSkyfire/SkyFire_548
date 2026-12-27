/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "QuestDef.h"
#include "WorldSession.h"
#include "TempleStoryPhases.h"
#include <unordered_map>

namespace
{
WanderingIsle::TempleProgress Progress(Player const* player)
{
    bool farewell = player->GetQuestRewardStatus(29790) || player->GetQuestStatus(29791) != QUEST_STATUS_NONE ||
        player->GetQuestRewardStatus(29791) || player->GetQuestRewardStatus(29792);
    return {
        player->GetQuestStatus(29423) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29423),
        player->GetQuestStatus(29680) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(29680),
        player->GetQuestRewardStatus(29775),
        player->GetQuestStatus(29787) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(29787),
        farewell, player->GetQuestRewardStatus(29799)
    };
}

class TempleStoryPlayers : public PlayerScript
{
    std::unordered_map<uint64, uint32> timers;
    void Sync(Player* player)
    {
        bool onIsland = player->GetMapId() == 860;
        bool changed = false;
        auto progress = Progress(player);
        // Rescue phases are local to the central room in the capture. The
        // statue stage remains active throughout the island, so remote quest
        // markers resolve the same Master placement as loaded world objects.
        for (uint32 phase : {1323u,1324u,1325u,1326u,1327u,1027u,1028u,1029u,1030u,545u})
            changed |= player->SetPhased(phase, false, WanderingIsle::TemplePhaseActive(
                phase, onIsland, player->GetAreaId() == 5820, progress));
        if (onIsland || changed)
            changed |= player->SetPhased(169, false, true);
        if (changed && player->IsInWorld())
        {
            player->GetSession()->SendSetPhaseShift(player->GetPhases(), player->GetTerrainSwaps(), player->GetWorldMapSwaps());
            player->UpdateObjectVisibility();
        }
    }
public:
    TempleStoryPlayers() : PlayerScript("player_wandering_isle_temple_phases") { }
    void OnLogin(Player* player, bool) OVERRIDE { Sync(player); }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnMapChanged(Player* player) OVERRIDE { Sync(player); }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { Sync(player); }
    void OnQuestAdd(Player* player, Quest const*) OVERRIDE { Sync(player); }
    void OnQuestReward(Player* player, Quest const*, Object*) OVERRIDE { Sync(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 500;
        Sync(player); // Also handles abandonment without waiting for a relog.
    }
};

class TempleElder : public CreatureScript
{
    struct ElderAI : ScriptedAI
    {
        explicit ElderAI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            auto progress = Progress(player);
            return progress.masterFarewell || progress.healed;
        }
    };
public:
    TempleElder() : CreatureScript("npc_temple_elder_shaopai") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new ElderAI(creature); }
};
}

void AddSC_temple_story_phases()
{
    new TempleStoryPlayers();
    new TempleElder();
}
