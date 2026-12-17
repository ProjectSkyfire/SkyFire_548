/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_STRANGLETHORN_FISHING_H
#define SKYFIRE_STRANGLETHORN_FISHING_H

#include "Define.h"
#include <mutex>

class Player;
class Object;

namespace StranglethornFishing
{
    // MoP contest: https://www.wowhead.com/mop-classic/event=301/stranglethorn-fishing-extravaganza
    uint32 constexpr PlacementState = 20051;
    uint32 constexpr ContestLoot = 17280;
    bool IsPrizeQuest(uint32 questId);
    bool IsContestSchool(uint32 mapId, uint32 zoneId, uint32 goType, bool fishingActive);
    uint32 PrizeForState(uint32 savedState, uint32 cycle);
    uint32 StateAfterPrize(uint32 savedState, uint32 cycle);
    uint32 CurrentCycle();
    bool CanTurnIn(uint32 questId);
    std::recursive_mutex& RewardMutex();
    void CompletePrize(Player* player, uint32 questId);
}
#endif
