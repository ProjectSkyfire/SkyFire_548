/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_SINGING_POOL_CURSES_H
#define SKYFIRE_SINGING_POOL_CURSES_H
#include <cmath>
#include <cstdint>
#include <cstddef>

namespace WanderingIsle
{
struct PoolCurseBinding { std::uint32_t trigger, spell; };
static PoolCurseBinding const SingingPoolBindings[] = {
    {6988, 102939}, {6989, 102939}, // Both shallow volumes form the skunk pool.
    {6987, 102938}, {7012, 102940}, {6991, 102941}, {6990, 102942}
};
static std::uint32_t const SingingPoolSpells[] = {102938,102939,102940,102941,102942};

struct PoolVolume
{
    float x, y, z, radius, length, width, height, yaw;
    bool Contains(float px, float py, float pz) const
    {
        double dx = px - x, dy = py - y, dz = pz - z;
        if (radius > 0) return dx*dx + dy*dy + dz*dz <= double(radius)*radius;
        double c = std::cos(yaw), s = std::sin(yaw);
        return std::fabs(dx*c + dy*s) <= length/2 &&
            std::fabs(-dx*s + dy*c) <= width/2 && std::fabs(dz) <= height/2;
    }
};

struct PoolRegion { PoolVolume volume; std::uint32_t spell; };
inline std::uint32_t CurseAt(PoolRegion const* regions, std::size_t count, float x, float y, float z)
{
    for (std::size_t i = 0; i < count; ++i)
        if (regions[i].volume.Contains(x,y,z)) return regions[i].spell;
    return 0;
}

inline bool CanUsePoolCurse(bool onIsland, bool alive, bool onVehicle, bool flying)
{
    return onIsland && alive && !onVehicle && !flying;
}

inline std::uint32_t PoolSpellFor(std::uint32_t trigger)
{
    for (auto const& pool : SingingPoolBindings)
        if (pool.trigger == trigger) return pool.spell;
    return 0;
}
}
#endif
