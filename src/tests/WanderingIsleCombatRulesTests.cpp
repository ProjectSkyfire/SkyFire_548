/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_north.h"
#include <iostream>
#include <limits>
#define CHECK(condition) do { if (!(condition)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    using namespace WanderingIsleCombat;
    CHECK(!ReachesSurrender(497, 497, 447 - 1));
    CHECK(ReachesSurrender(497, 497, 448));
    CHECK(ReachesSurrender(497, 497, 497));
    CHECK(ReachesSurrender(497, 497, 10000));
    CHECK(!ReachesSurrender(40, 497, 0));
    CHECK(!ReachesSurrender(0, 497, 1));
    CHECK(!ReachesSurrender(10, 0, 10));
    CHECK(SurrenderDamage(497, 497) == 448);
    CHECK(SurrenderDamage(40, 497) == 0);
    CHECK(SurrenderDamage(1, 1) == 0);
    auto max = std::numeric_limits<std::uint32_t>::max();
    CHECK(!ReachesSurrender(max, max, 1));
    CHECK(ReachesSurrender(max, max, max));
    // Any hit that crosses the threshold leaves a living sparring opponent.
    for (unsigned health = 1; health <= 497; ++health)
        for (unsigned damage : {0u, 1u, 49u, 448u, 497u, max})
            if (ReachesSurrender(health, 497, damage))
                CHECK(SurrenderDamage(health, 497) < health);
    std::cout << "Sparring surrender boundary and lethal-hit checks passed\n";
    return 0;
}
