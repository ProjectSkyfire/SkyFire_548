/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_south.h"
#include <iostream>
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed line " << __LINE__ << '\n'; return 1; } } while (false)

int main()
{
    using namespace WanderingIsle;
    CHECK(GateCanStart(0, true, true, true, false, false, false));
    CHECK(!GateCanStart(1, true, true, true, false, false, false)); // Cannot skip Mandori.
    CHECK(GateCanStart(1, true, true, true, true, false, false)); // Resume saved first credit.
    CHECK(!GateCanStart(0, true, true, true, true, false, false));
    CHECK(!GateCanStart(1, true, true, true, true, true, false));
    for (unsigned gate = 0; gate != 2; ++gate)
    {
        bool first = gate == 1;
        CHECK(!GateCanStart(gate, false, true, true, first, false, false));
        CHECK(!GateCanStart(gate, true, false, true, first, false, false)); // Another owner's door.
        CHECK(!GateCanStart(gate, true, true, false, first, false, false));
        CHECK(!GateCanStart(gate, true, true, true, first, false, true)); // Repeated clicks/trigger exits.
    }
    CHECK(!GateCanStart(2, true, true, true, true, false, false));
    // The second objective can complete before the door animation finishes.
    // The remaining events must survive QUEST_STATUS_COMPLETE and a large tick.
    unsigned actions = 0;
    bool credit = false, opened = false, followed = false;
    for (auto const& event : ForestEvents)
    {
        if (event.action == GateAction::JojoTry) credit = true;
        if (event.action == GateAction::SecondOpen) { CHECK(credit); opened = true; }
        if (event.action == GateAction::Follow) { CHECK(opened); followed = true; }
        ++actions;
    }
    CHECK(actions == 20 && credit && opened && followed);
    CHECK(ForestEvents[17].at - ForestEvents[15].at == 3214);
    CHECK(MandoriEvents[2].at - MandoriEvents[0].at == 3011);
    return 0;
}
