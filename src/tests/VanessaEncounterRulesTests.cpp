/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "boss_vanessa_vancleef_rules.h"
#include <cstdint>
#include <limits>
#include <iostream>

int main()
{
    using namespace VanessaRules;
    // A single lethal hit at each checkpoint must still leave both rope phases
    // and the final warning available. Hits during the escape cannot kill her.
    std::uint32_t health = 10000;
    for (std::uint8_t escapes = 0; escapes < 3; ++escapes)
    {
        auto hit = ApplyHit(health, 10000, 50000, escapes, false, false);
        if (hit.transition != (escapes < 2 ? Transition::Ropes : Transition::Powder))
            return 1;
        health -= hit.damage;
        if (health != (escapes == 0 ? 5000u : escapes == 1 ? 2500u : 100u))
            return 2;
        auto protectedHit = ApplyHit(health, 10000, 50000, escapes, true, false);
        if (protectedHit.damage || protectedHit.transition != Transition::None)
            return 3;
    }
    if (ApplyHit(100,10000,50000,2,true,true).damage != 50000)
        return 4;
    if (ApplyHit(10000,10000,4999,0,false,false).transition != Transition::None)
        return 5;
    // Exercise small health pools, exact boundaries, and 32-bit health values.
    for (std::uint32_t maximum : { 1u, 10u, 100u, 10000u, std::numeric_limits<std::uint32_t>::max() })
        for (std::uint8_t escapes = 0; escapes < 3; ++escapes)
        {
            auto hit = ApplyHit(maximum, maximum, maximum, escapes, false, false);
            std::uint32_t expected = std::max<std::uint32_t>(1, std::uint64_t(maximum) * (escapes == 0 ? 50 : escapes == 1 ? 25 : 1) / 100);
            if (maximum - hit.damage != expected || hit.transition == Transition::None)
                return 6;
        }
    if (ApplyHit(0,100,100,0,false,false).damage || ApplyHit(100,0,100,0,false,false).damage)
        return 7;
    std::cout << "Vanessa damage checkpoints preserve encounter phases\n";
    return 0;
}
