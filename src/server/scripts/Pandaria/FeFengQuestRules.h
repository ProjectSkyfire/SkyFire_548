/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_FE_FENG_QUEST_RULES_H
#define SKYFIRE_FE_FENG_QUEST_RULES_H
#include <cstdint>
namespace WanderingIsle
{
inline bool FeFengEnemy(std::uint32_t entry)
{
    return entry==55632 || entry==55633 || entry==57465 || entry==57466 || entry==55634;
}
inline bool JiMayAssist(bool ownerFighting, bool ownerVisible, bool hostile, bool targetAlive,
    bool targetPlayerControlled, std::uint32_t entry)
{
    return ownerFighting && ownerVisible && hostile && targetAlive && !targetPlayerControlled && FeFengEnemy(entry);
}
inline bool JiNeeded(bool island, bool alive, bool unfinishedHub)
{
    return island && alive && unfinishedHub;
}
class RukRocketClock
{
    std::uint32_t elapsed = 0;
    bool launched = false;
public:
    void Advance(std::uint32_t diff) { elapsed += diff; }
    bool Launch()
    {
        // Captured spawn 18:39:23.728, first movement 18:39:24.944.
        if (launched || elapsed<1216) return false;
        launched=true; return true;
    }
    bool Moving() const { return launched; }
    bool Expired() const { return elapsed>=8000; }
};
}
#endif
