/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "SingingPoolStory.h"
#include "SingingPoolCurses.h"
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    using namespace WanderingIsle;
    for (std::uint32_t entry : {54975u, 55020u})
    {
        auto pavilion = PoolActorLocation(entry, 1023.3f, 2881.3f);
        auto reflection = PoolActorLocation(entry, 1086.1f, 2845.7f);
        CHECK(pavilion == PoolActorPlace::Pavilion && reflection == PoolActorPlace::Reflection);
        PoolStoryProgress progress{};
        for (unsigned stage = 0; stage != 7; ++stage)
        {
            progress = {};
            progress.shuActive = stage >= 1 && stage <= 3;
            progress.shuCoaxed = stage == 2;
            progress.shuComplete = stage == 3;
            progress.shuRewarded = stage >= 4;
            progress.friendStarted = stage == 5;
            progress.returnStarted = stage == 6;
            CHECK(PoolActorVisible(pavilion, progress) != PoolActorVisible(reflection, progress));
            CHECK(PoolActorVisible(reflection, progress) == (stage >= 2));
        }
        // Abandonment must ignore a stale objective counter and return the pavilion copy.
        progress = {}; progress.shuCoaxed = true;
        CHECK(PoolActorVisible(pavilion, progress) && !PoolActorVisible(reflection, progress));
        // Later checkpoints remain coherent without every earlier quest flag.
        progress = {}; progress.friendStarted = true;
        CHECK(!PoolActorVisible(pavilion, progress) && PoolActorVisible(reflection, progress));
    }
    CHECK(PoolActorLocation(54975, 1027.4f, 3227.35f) == PoolActorPlace::Other);
    CHECK(PoolActorLocation(55020, 1096.36f, 3093.0f) == PoolActorPlace::Other);
    CHECK(PoolActorLocation(1, 1086.1f, 2845.7f) == PoolActorPlace::Other);
    CHECK(PoolActorVisible(PoolActorPlace::Other, {}));
    PoolVolume crossing{1117.300415f, 2868.506104f, 84.840767f, 0, 69.970001f, 78.870003f, 999, 0.2205f};
    CHECK(!crossing.Contains(1041.188f, 2851.308f, 89.304f)); // Entrance rock.
    CHECK(!crossing.Contains(1077.0192f, 2844.1033f, 95.27103f)); // Last landing is before the pool volume.
    CHECK(crossing.Contains(1090.0f, 2850.0f, 92.0f)); // Walking into the actual pool grants credit.
    CHECK(crossing.Contains(1117.3f, 2868.5f, 90.0f)); // Reaccepting/relogging inside must recover credit.
    CHECK(!crossing.Contains(1023.3f, 2881.3f, 90.97f)); // Pavilion cannot satisfy crossing.
    return 0;
}
