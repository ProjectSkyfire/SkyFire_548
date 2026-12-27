/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_HUO_TEMPLE_SCENE_H
#define SKYFIRE_HUO_TEMPLE_SCENE_H
#include <cstdint>

namespace WanderingIsle
{
// Build 18019 capture, relative to the turn-in controller summon. Keep each
// player's clock independent and catch up cues after a delayed world update.
static std::uint32_t const HuoTempleCueTimes[] =
    {750, 10000, 25250, 39000, 48250, 51000, 58625, 61450};
class HuoTempleSceneClock
{
    std::uint32_t elapsed = 0;
    unsigned next = 0;
public:
    void Update(std::uint32_t diff) { elapsed += diff; }
    bool Next(unsigned& cue)
    {
        if (next == 8 || elapsed < HuoTempleCueTimes[next]) return false;
        cue = next++;
        return true;
    }
    bool Finished() const { return next == 8; }
};
}
#endif
