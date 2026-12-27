/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_SHU_ROCK_JUMP_ROUTE_H
#define SKYFIRE_SHU_ROCK_JUMP_ROUTE_H

#include <cstdint>

namespace WanderingIsle
{
struct RockLanding { float x, y, z; };

inline RockLanding const* ShuRockLanding(std::uint32_t map, std::uint32_t spell, float x, float y, float z)
{
    if (map != 860)
        return nullptr;

    // Retail build 18019: jump spell destinations in capture packets 136563-136583.
    static RockLanding const landings[] = {
        {1045.349f, 2848.408f, 91.039406f},
        {1054.53125f, 2842.6997f, 92.59693f},
        {1063.5601f, 2843.46f, 95.2332f},
        {1077.0192f, 2844.1033f, 95.27103f}
    };
    if (spell == 103070)
        return &landings[1];
    if (spell == 103077)
        return &landings[2];
    if (spell != 103069)
        return nullptr;

    // Both the entrance and final rock use jump A. Choose from the caster's
    // position, independent of which phase copies of nearby rocks are loaded.
    float ax = x - 1040.96f, ay = y - 2851.64f, az = z - 89.3562f;
    float dx = x - 1063.48f, dy = y - 2843.45f, dz = z - 95.5192f;
    return dx * dx + dy * dy + dz * dz < ax * ax + ay * ay + az * az ? &landings[3] : &landings[0];
}
}

#endif
