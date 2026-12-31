/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_west.h"
#include <iostream>
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    using namespace WanderingIsle;
    CHECK(JiMayAssist(true,true,true,true,false,55634));
    CHECK(!JiMayAssist(false,true,true,true,false,55634));
    CHECK(!JiMayAssist(true,false,true,true,false,55634));
    CHECK(!JiMayAssist(true,true,false,true,false,55634));
    CHECK(!JiMayAssist(true,true,true,false,false,55634));
    CHECK(!JiMayAssist(true,true,true,true,true,55634));
    CHECK(!JiMayAssist(true,true,true,true,false,55583));
    CHECK(FeFengEnemy(55632) && FeFengEnemy(57465) && FeFengEnemy(55633) && FeFengEnemy(57466));
    CHECK(JiNeeded(true,true,true));
    CHECK(!JiNeeded(false,true,true) && !JiNeeded(true,false,true) && !JiNeeded(true,true,false));
    RukRocketClock clock;
    CHECK(!clock.Launch() && !clock.Moving());
    clock.Advance(1215);CHECK(!clock.Launch());
    clock.Advance(1);CHECK(clock.Launch() && clock.Moving());CHECK(!clock.Launch());
    clock.Advance(6783);CHECK(!clock.Expired());
    clock.Advance(1);CHECK(clock.Expired() && !clock.Launch());
    RukRocketClock delayed;delayed.Advance(2000);CHECK(delayed.Launch() && !delayed.Launch());
    return 0;
}
