/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_RANDOM_MOVEMENT_ELIGIBILITY_H
#define SKYFIRE_RANDOM_MOVEMENT_ELIGIBILITY_H
#include <cstdint>
namespace Skyfire { namespace Movement
{
// Creature spawn flags can encode a decorative corpse without changing its
// server death state, stand state, or aura-driven UNIT_STATE_DIED.
constexpr std::uint32_t RandomWanderImmobileFlags = 0x00040000u | 0x20000000u;
constexpr std::uint32_t RandomWanderFeignDeathFlag2 = 0x00000001u;
inline bool CanRandomWander(bool alive, bool deadPose, bool diedState,
    std::uint32_t flags, std::uint32_t flags2)
{
    return alive && !deadPose && !diedState && !(flags & RandomWanderImmobileFlags) &&
        !(flags2 & RandomWanderFeignDeathFlag2);
}
}}
#endif
