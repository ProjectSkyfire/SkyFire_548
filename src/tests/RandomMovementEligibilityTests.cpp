/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "RandomMovementEligibility.h"
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    using Skyfire::Movement::CanRandomWander;
    // GM note 12: Fe-Feng Hozen 54131, spawn 224557. Its corpse presentation
    // is carried in flags while the previous three death checks can all pass.
    CHECK(!CanRandomWander(true, false, false, 537133824u, 0));
    CHECK(CanRandomWander(true, false, false, 32768u, 0)); // Normal living hozen.
    CHECK(!CanRandomWander(false, false, false, 32768u, 0));
    CHECK(!CanRandomWander(true, true, false, 32768u, 0));
    CHECK(!CanRandomWander(true, false, true, 32768u, 0));
    CHECK(!CanRandomWander(true, false, false, 0x00040000u, 0));
    CHECK(!CanRandomWander(true, false, false, 0x20000000u, 0));
    CHECK(!CanRandomWander(true, false, false, 32768u, 1));
    CHECK(CanRandomWander(true, false, false, 32768u | 0x300u, 2048));
    // Waking actors may resume after the presentation/immobilization clears.
    std::uint32_t flags = 537133824u;
    CHECK(!CanRandomWander(true, false, false, flags, 0));
    flags &= ~Skyfire::Movement::RandomWanderImmobileFlags;
    CHECK(CanRandomWander(true, false, false, flags, 0));
    std::cout << "Flagged corpse, living actor and wake-up movement checks passed\n";
}
