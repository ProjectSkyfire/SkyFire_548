/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_DAFENG_WIND_RULES_H
#define SKYFIRE_DAFENG_WIND_RULES_H
#include <cstdint>
namespace WanderingIsle
{
constexpr std::uint32_t WindHalfCycle=10850;
inline std::uint32_t WindPhase(std::uint32_t elapsed) { return elapsed%(2*WindHalfCycle); }
inline bool WindsCalm(std::uint32_t elapsed) { return WindPhase(elapsed)>=WindHalfCycle; }
inline bool GuideMayCross(std::uint32_t elapsed)
{
    auto phase=WindPhase(elapsed);
    // Both crossings began about 1.2 seconds into the recorded calm window.
    return phase>=WindHalfCycle+1200 && phase<WindHalfCycle+1700;
}
inline bool MayLocateDafeng(bool active,bool alive,bool visible,bool nearby,bool lineOfSight)
{
    return active && alive && visible && nearby && lineOfSight;
}
}
#endif
