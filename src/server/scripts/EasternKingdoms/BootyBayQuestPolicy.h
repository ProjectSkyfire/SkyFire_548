/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_BOOTY_BAY_QUEST_POLICY_H
#define SKYFIRE_BOOTY_BAY_QUEST_POLICY_H

#include <cstdint>

namespace BootyBayQuestPolicy
{
    inline bool BattleActive(bool doublerumRewarded, bool finaleRewarded)
    {
        return doublerumRewarded && !finaleRewarded;
    }

    inline bool CanBoard(bool battle, bool alive, bool inCombat, bool riding, bool questIncomplete, bool prerequisites)
    {
        return battle && alive && !inCombat && !riding && questIncomplete && prerequisites;
    }

    inline bool CanFinishCampaign(bool flightRewarded, bool raidersRewarded, bool corsairsRewarded)
    {
        return flightRewarded && raidersRewarded && corsairsRewarded;
    }

    inline std::uint32_t MissingActors(std::uint32_t required, std::uint32_t credit, std::uint32_t alive)
    {
        return credit >= required || alive >= required - credit ? 0 : required - credit - alive;
    }

    inline bool OwnsEncounter(std::uint64_t owner, std::uint64_t player)
    {
        return owner && owner == player;
    }
}
#endif
