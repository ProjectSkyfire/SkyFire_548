/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_WANDERING_ISLE_COMBAT_RULES_H
#define SKYFIRE_WANDERING_ISLE_COMBAT_RULES_H
#include <cstdint>
namespace WanderingIsleCombat
{
inline bool ReachesSurrender(std::uint32_t health, std::uint32_t maximum, std::uint32_t damage)
{
    if (!health || !maximum || !damage) return false;
    return damage >= health || std::uint64_t(health - damage) * 100 <= std::uint64_t(maximum) * 10;
}
inline std::uint32_t SurrenderDamage(std::uint32_t health, std::uint32_t maximum)
{
    std::uint32_t remaining = maximum / 10;
    if (!remaining) remaining = 1;
    return health > remaining ? health - remaining : 0;
}
}
#endif
