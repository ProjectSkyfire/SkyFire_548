/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "WaterWanderBounds.h"
#include <iostream>
#include <limits>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    float z;
    using Skyfire::Movement::WaterWanderHeight;
    CHECK(WaterWanderHeight(98,100,100,70,z) && z==98); // Deep water must not pull swimmers to the bed.
    CHECK(WaterWanderHeight(98,100,105,70,z) && z==103); // Preserve depth across surface levels.
    CHECK(WaterWanderHeight(100,100,100,70,z) && z==100); // Surface wanderers stay on the surface.
    CHECK(WaterWanderHeight(98,100,100,99,z) && z>99 && z<=100); // Rise over a shallow submerged floor.
    CHECK(!WaterWanderHeight(98,100,100,100,z)); // Dry bank or rock above the water.
    CHECK(!WaterWanderHeight(98,100,100,101,z));
    CHECK(!WaterWanderHeight(98,100,100,-100000,z));
    CHECK(!WaterWanderHeight(98,100,std::numeric_limits<float>::quiet_NaN(),70,z));
    return 0;
}
