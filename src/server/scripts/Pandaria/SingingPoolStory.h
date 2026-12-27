/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_SINGING_POOL_STORY_H
#define SKYFIRE_SINGING_POOL_STORY_H
#include <cstdint>

namespace WanderingIsle
{
enum class PoolActorPlace { Other, Pavilion, Reflection };
struct PoolStoryProgress
{
    bool shuActive, shuCoaxed, shuComplete, shuRewarded, friendStarted, returnStarted;
};

inline bool AtReflectionStage(PoolStoryProgress const& p)
{
    return (p.shuActive && p.shuCoaxed) || p.shuComplete || p.shuRewarded || p.friendStarted || p.returnStarted;
}

inline PoolActorPlace PoolActorLocation(std::uint32_t entry, float x, float y)
{
    if (entry != 54975 && entry != 55020) return PoolActorPlace::Other;
    // Build 18019 actors 338/333 at the pavilion and 340/339 at the pool.
    float dx = x - 1023.3f, dy = y - 2881.3f;
    if (dx * dx + dy * dy < 36.0f) return PoolActorPlace::Pavilion;
    dx = x - 1086.1f; dy = y - 2845.7f;
    if (dx * dx + dy * dy < 36.0f) return PoolActorPlace::Reflection;
    return PoolActorPlace::Other;
}

inline bool PoolActorVisible(PoolActorPlace place, PoolStoryProgress const& p)
{
    if (place == PoolActorPlace::Other) return true;
    return (place == PoolActorPlace::Reflection) == AtReflectionStage(p);
}
}
#endif
