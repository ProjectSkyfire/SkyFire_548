/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "KrazzCannonTrajectory.h"
#include <iostream>
#include <limits>

int main()
{
    using namespace Krazzworks;
    float distance = 0;
    bool ok = IsWithinShot({0,0,0}, {100,0,0}, 0, 100, {50,0,0}, 15, distance) && distance == 50;
    ok &= IsWithinShot({0,0,0}, {0,-100,0}, 0, 100, {10,-50,0}, 15, distance);
    ok &= !IsWithinShot({0,0,0}, {0,-100,0}, 0, 100, {16,-50,0}, 15, distance);
    ok &= !IsWithinShot({0,0,0}, {100,0,0}, 0, 100, {-1,0,0}, 15, distance);
    ok &= !IsWithinShot({0,0,0}, {100,0,0}, 0, 40, {50,0,0}, 15, distance);
    ok &= !IsWithinShot({0,0,0}, {100,0,0}, 0, 100, {101,0,0}, 15, distance);
    // A 45-degree shot ending back at its source height peaks at z=25 halfway along.
    float angle = std::atan(1.0f);
    ok &= IsWithinShot({0,0,0}, {100,0,0}, angle, 100, {50,0,25}, 1, distance);
    ok &= !IsWithinShot({0,0,0}, {100,0,0}, angle, 100, {50,0,0}, 15, distance);
    ok &= IsWithinShot({100,-200,50}, {100,-100,50}, angle, 100, {100,-150,75}, 1, distance);
    ok &= !IsWithinShot({0,0,0}, {0,0,0}, 0, 100, {0,0,0}, 15, distance);
    ok &= !IsWithinShot({0,0,0}, {100,0,0}, std::numeric_limits<float>::quiet_NaN(), 100, {50,0,0}, 15, distance);
    if (!ok) { std::cerr << "Krazz cannon trajectory checks failed\n"; return 1; }
    return 0;
}
