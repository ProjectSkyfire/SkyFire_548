/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_CHALLENGER_FIRE_VISIBILITY_H
#define SKYFIRE_CHALLENGER_FIRE_VISIBILITY_H
#include <cstdint>

namespace WanderingIsle
{
inline std::uint8_t ChallengerFlameMask(bool incomplete, bool complete, bool rewarded,
    std::uint32_t red, std::uint32_t blue, std::uint32_t violet)
{
    if (complete || rewarded)
        return 7;
    if (!incomplete)
        return 0;
    return (red ? 1 : 0) | (blue ? 2 : 0) | (violet ? 4 : 0);
}
}
#endif
