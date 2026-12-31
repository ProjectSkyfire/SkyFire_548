/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_north.h"
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    using namespace WanderingIsle;
    // Entrance crossed before the owner's follower catches up; a later check
    // must complete arrival without requiring another entrance crossing.
    CHECK(HuoArrival(true, true, true, true, false, true, true) == HuoArrivalAction::Wait);
    CHECK(HuoArrival(true, true, true, true, true, true, true) == HuoArrivalAction::Arrive);
    // A nearby foreign Huo cannot replace a missing owned follower.
    CHECK(HuoArrival(true, true, true, false, true, true, true) == HuoArrivalAction::Summon);
    // An owned follower outside the radius must not cause duplicate summons.
    CHECK(HuoArrival(true, true, true, true, false, false, false) == HuoArrivalAction::Wait);
    CHECK(HuoArrival(true, true, true, false, false, false, false) == HuoArrivalAction::Summon);
    CHECK(HuoArrival(true, true, true, true, true, false, true) == HuoArrivalAction::Wait);
    CHECK(HuoArrival(true, true, true, true, true, true, false) == HuoArrivalAction::Wait);
    // Abandoned/completed/rewarded quests, death and other maps cannot grant
    // another credit or recreate a follower after the scene has finished.
    CHECK(HuoArrival(false, true, true, false, false, true, true) == HuoArrivalAction::Wait);
    CHECK(HuoArrival(false, true, true, true, true, true, true) == HuoArrivalAction::Wait);
    CHECK(HuoArrival(true, false, true, true, true, true, true) == HuoArrivalAction::Wait);
    CHECK(HuoArrival(true, true, false, true, true, true, true) == HuoArrivalAction::Wait);
    std::cout << "Huo arrival retry, ownership, reconnect and completion checks passed\n";
}
