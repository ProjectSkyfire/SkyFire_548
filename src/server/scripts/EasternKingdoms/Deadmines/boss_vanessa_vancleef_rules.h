/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_VANESSA_VANCLEEF_RULES_H
#define SKYFIRE_VANESSA_VANCLEEF_RULES_H

#include <algorithm>
#include <cstdint>

namespace VanessaRules
{
    enum class Transition { None, Ropes, Powder };
    struct Hit { std::uint32_t damage; Transition transition; };

    inline Hit ApplyHit(std::uint32_t health, std::uint32_t maximum, std::uint32_t damage,
        std::uint8_t detonations, bool busy, bool allowDeath)
    {
        if (!health || !maximum)
            return { 0, Transition::None };
        if (busy)
            return { allowDeath ? damage : 0, Transition::None };
        std::uint32_t percent = detonations == 0 ? 50 : (detonations == 1 ? 25 : 1);
        std::uint32_t floor = std::max<std::uint32_t>(1, std::uint64_t(maximum) * percent / 100);
        if (detonations > 2 || (damage < health && health - damage >= floor))
            return { damage, Transition::None };
        return { health > floor ? health - floor : 0, detonations < 2 ? Transition::Ropes : Transition::Powder };
    }
}
#endif
