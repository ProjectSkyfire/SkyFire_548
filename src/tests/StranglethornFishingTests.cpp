/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "StranglethornFishing.h"
#include <iostream>
int main()
{
    using namespace StranglethornFishing;
    uint32 state = 0, cycle = 20261213;
    bool passed = PrizeForState(state, cycle) == 8193;
    state = StateAfterPrize(state, cycle);
    passed &= PrizeForState(state, cycle) == 32435; // Old grand-prize windows must now fail.
    uint32 restored = state; // Database round trip / restart must retain the position.
    passed &= PrizeForState(restored, cycle) == 32435;
    state = StateAfterPrize(restored, cycle);
    passed &= PrizeForState(state, cycle) == 32436;
    state = StateAfterPrize(state, cycle);
    passed &= PrizeForState(state, cycle) == 0 && StateAfterPrize(state, cycle) == state;
    passed &= PrizeForState(state, 20261220) == 8193 && StateAfterPrize(state, 20261220) == 20261220 * 4 + 1;
    passed &= PrizeForState(state, 0) == 0;
    passed &= IsContestSchool(0, 33, 25, true) && IsContestSchool(0, 5287, 25, true);
    passed &= !IsContestSchool(0, 33, 25, false) && !IsContestSchool(0, 12, 25, true)
        && !IsContestSchool(1, 33, 25, true) && !IsContestSchool(0, 33, 17, true);
    if (!passed) std::cerr << "Contest placement, restart, exhaustion or loot scope failed\n";
    return passed ? 0 : 1;
}
