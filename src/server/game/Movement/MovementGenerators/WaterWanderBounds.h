/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_WATER_WANDER_BOUNDS_H
#define SKYFIRE_WATER_WANDER_BOUNDS_H
#include <algorithm>
#include <cmath>
namespace Skyfire { namespace Movement
{
inline bool WaterWanderHeight(float homeZ, float homeSurface, float surface, float floor, float& z)
{
    if (!std::isfinite(homeZ) || !std::isfinite(homeSurface) || !std::isfinite(surface) ||
        !std::isfinite(floor) || floor <= -100000.0f || surface-floor < 0.1f) return false;
    // Keep the creature's depth rather than making it walk across the lake bed.
    float depth = std::max(0.0f,homeSurface-homeZ);
    z = std::max(floor+0.05f,std::min(surface,surface-depth));
    return true;
}
}}
#endif
