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
inline unsigned WoundHealerFor(unsigned trappedEntry)
{
    return trappedEntry == 60770 ? 60834 : trappedEntry == 60877 ? 60878 : 0;
}
// Healing is contributed by living, channeling healers at the wound, never
// by a spawn timer or by healers still trapped in the surrounding wreckage.
class HealingProgress
{
    unsigned power = 0;
    std::uint32_t elapsed = 0;
public:
    void Reset() { power = 0; elapsed = 0; }
    bool Advance(std::uint32_t diff, unsigned channeling)
    {
        elapsed += diff;
        while (elapsed >= 2000)
        {
            elapsed -= 2000;
            // The 18019 capture gains two points per healer every two seconds
            // (for example packets 321164 and 321256), not one point.
            power = std::min(700u, power + 2 * channeling);
        }
        return power == 700;
    }
    unsigned Power() const { return power; }
};
}
#endif
