/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#ifndef SKYFIRE_VENDOR_REQUIREMENTS_H
#define SKYFIRE_VENDOR_REQUIREMENTS_H

#include <cstdint>

namespace VendorRequirements
{
    inline unsigned BrewMonthForItem(std::uint32_t item)
    {
        return item >= 37898 && item <= 37909 ? item - 37897 : 0;
    }

    inline bool MonthlyBrewAvailable(std::uint32_t item, unsigned month, bool member)
    {
        unsigned brewMonth = BrewMonthForItem(item);
        return !brewMonth || (member && month == brewMonth);
    }

    inline bool MeetsGuildLevel(std::uint32_t current, std::uint32_t required)
    {
        return current >= required;
    }

    inline bool MeetsAchievement(bool guildAchievement, bool personalCompleted, bool guildCompleted)
    {
        return guildAchievement ? guildCompleted : personalCompleted;
    }

    inline bool AchievementAppliesToFaction(std::int32_t requiredFaction, bool horde)
    {
        return requiredFaction == -1 || requiredFaction == (horde ? 0 : 1);
    }

    template<class Reward, class AchievementCheck>
    bool MeetsGuildReward(Reward const& reward, bool hasGuild, std::uint32_t raceMask,
        std::uint32_t standing, AchievementCheck hasAchievement)
    {
        if (!hasGuild || (reward.Racemask && !(static_cast<std::uint32_t>(reward.Racemask) & raceMask)) || standing < reward.Standing)
            return false;
        for (std::uint32_t achievement : reward.Achievements)
            if (!hasAchievement(achievement))
                return false;
        return true;
    }
}
#endif
