/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_PEI_WU_EVENT_RULES_H
#define SKYFIRE_PEI_WU_EVENT_RULES_H
#include <algorithm>
#include <cstdint>
namespace PeiWu
{
enum class BoardingResult { Waiting, Attached, TimedOut };
class BoardingWait
{
    std::uint32_t remaining = 0;
public:
    void Begin() { remaining = 2000; }
    void Reset() { remaining = 0; }
    bool Pending() const { return remaining != 0; }
    BoardingResult Advance(std::uint32_t diff, bool attached)
    {
        if (attached) { remaining = 0; return BoardingResult::Attached; }
        if (diff < remaining) { remaining -= diff; return BoardingResult::Waiting; }
        remaining = 0;
        return BoardingResult::TimedOut;
    }
};
inline unsigned StoryStage(bool woundOpen, bool healed)
{
    return healed ? 4u : woundOpen ? 2u : 1u;
}
inline bool PopulationVisible(unsigned stages, bool woundOpen, bool healed)
{
    return (stages & StoryStage(woundOpen, healed)) != 0;
}
}
#endif
