/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "StranglethornFishing.h"
#include "GameEventMgr.h"
#include "GameEventSchedule.h"
#include "Player.h"
#include "World.h"
#include "DBCStores.h"
#include "Platform/TimeUtils.h"
#include <string>

std::recursive_mutex& StranglethornFishing::RewardMutex()
{
    static std::recursive_mutex mutex;
    return mutex;
}

uint32 StranglethornFishing::CurrentCycle()
{
    auto const& events = sGameEventMgr->GetEventMap();
    GameEventSchedule::EventWindow window;
    tm start;
    if (events.size() <= 15 || !GameEventSchedule::GetWeeklyDateWindow(time(NULL), events[15].start, 120, window)
        || !Skyfire::LocalTime(window.Start, start))
        return 0;
    return (start.tm_year + 1900) * 10000 + (start.tm_mon + 1) * 100 + start.tm_mday;
}

bool StranglethornFishing::CanTurnIn(uint32 questId)
{
    if (!IsPrizeQuest(questId) && questId != 8194 && questId != 8221 && questId != 8224 && questId != 8225)
        return true;
    if (!sGameEventMgr->IsActiveEvent(62))
        return false;
    if (!IsPrizeQuest(questId))
        return true;
    std::lock_guard<std::recursive_mutex> lock(RewardMutex());
    return PrizeForState(uint32(sWorld->getWorldState(PlacementState)), CurrentCycle()) == questId;
}

void StranglethornFishing::CompletePrize(Player* player, uint32 questId)
{
    // RewardQuest holds the mutex from its final validation through this update.
    uint32 state = uint32(sWorld->getWorldState(PlacementState));
    uint32 cycle = CurrentCycle();
    uint32 next = StateAfterPrize(state, cycle);
    sWorld->setWorldState(PlacementState, next);
    if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(306))
        player->CompletedAchievement(achievement);
    char const* place = questId == 8193 ? "FIRST" : questId == 32435 ? "SECOND" : "THIRD";
    std::string message = "Riggle Bassbait: " + player->GetName() + " has claimed " + place + " PLACE in the Stranglethorn Fishing Extravaganza!";
    sWorld->SendZoneText(33, message.c_str());
    sWorld->SendZoneText(5287, message.c_str());
}
