/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_TEMPLE_STORY_PHASES_H
#define SKYFIRE_TEMPLE_STORY_PHASES_H
#include <cstdint>

namespace WanderingIsle
{
enum class TempleStage : std::uint32_t
{
    BeforeFire = 1323, AfterFire = 1324, AfterWater = 1325,
    AfterEarth = 1326, AfterAir = 1327
};

struct TempleProgress
{
    bool fireArrived, waterReturnStarted, earthDelivered, airReturnStarted;
    bool masterFarewell, healed;
};

inline TempleStage TempleStageFor(TempleProgress const& p)
{
    if (p.airReturnStarted || p.masterFarewell || p.healed) return TempleStage::AfterAir;
    if (p.earthDelivered) return TempleStage::AfterEarth;
    if (p.waterReturnStarted) return TempleStage::AfterWater;
    return p.fireArrived ? TempleStage::AfterFire : TempleStage::BeforeFire;
}

inline bool TemplePhaseActive(std::uint32_t phase, bool onIsland, bool insideTemple, TempleProgress const& p)
{
    if (!onIsland) return false;
    TempleStage stage = TempleStageFor(p);
    if (phase >= 1323 && phase <= 1327) return phase == std::uint32_t(stage);
    if (phase == 545) return p.healed;
    if (!insideTemple) return false;
    switch (phase)
    {
        case 1027: case 1028: return std::uint32_t(stage) >= 1325;
        case 1029: return std::uint32_t(stage) >= 1326;
        case 1030: return stage == TempleStage::AfterAir;
        default: return false;
    }
}
}
#endif
