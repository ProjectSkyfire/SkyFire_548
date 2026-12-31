/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_west.h"
#include <iostream>
#define CHECK(condition) do { if (!(condition)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    using WanderingIsle::ChallengerFlameMask;
    // Each player sees exactly their own colors, including after reconnecting.
    for (unsigned mask = 0; mask < 8; ++mask)
    {
        CHECK(ChallengerFlameMask(true, false, false, mask & 1, mask & 2, mask & 4) == mask);
        // Abandonment hides every lit visual even if old counters still exist.
        CHECK(ChallengerFlameMask(false, false, false, mask & 1, mask & 2, mask & 4) == 0);
    }
    CHECK(ChallengerFlameMask(true, false, false, 0, 0, 0) == 0);
    CHECK(ChallengerFlameMask(false, true, false, 1, 1, 1) == 7);
    CHECK(ChallengerFlameMask(false, false, true, 0, 0, 0) == 7);
    CHECK(ChallengerFlameMask(true, false, false, 1, 0, 0) !=
        ChallengerFlameMask(true, false, false, 0, 1, 0));
    std::cout << "Personal brazier visibility, abandonment, reconnect and turn-in checks passed\n";
    return 0;
}
