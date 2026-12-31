/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_north.h"
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    WanderingIsle::HuoTempleSceneClock first, second;
    unsigned cue = 99;
    first.Update(749);
    CHECK(!first.Next(cue));
    first.Update(1);
    CHECK(first.Next(cue) && cue == 0);
    CHECK(!first.Next(cue));
    // A second turn-in does not inherit another player's shared Master timer.
    second.Update(750);
    CHECK(second.Next(cue) && cue == 0);
    // A long update delivers every due cue once, in order.
    first.Update(60700);
    for (unsigned expected = 1; expected != 8; ++expected)
        CHECK(first.Next(cue) && cue == expected);
    CHECK(first.Finished() && !first.Next(cue));
    first.Update(10000);
    CHECK(!first.Next(cue));
    CHECK(!second.Finished() && !second.Next(cue));
    second.Update(9250);
    CHECK(second.Next(cue) && cue == 1);
    CHECK(!second.Next(cue));
    std::cout << "Temple scene timing, delayed updates and independent turn-ins passed\n";
}
