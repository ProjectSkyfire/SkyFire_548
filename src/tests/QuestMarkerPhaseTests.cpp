/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "QuestMarkerPhase.h"
#include <iostream>

int main()
{
    using namespace Skyfire::QuestMarkers;
    if (!SharesPhase({}, {}) || !SharesPhase({}, {169}) || !SharesPhase({169}, {}) ||
        SharesPhase({170}, {}) || SharesPhase({}, {170}) || SharesPhase({170}, {171}) ||
        !SharesPhase({170, 171}, {171, 172}) || !SharesPhase({170}, {171}, true)) return 1;
    // Original Help Wanted failure: Dorky has phase 170, Dampwick has no phase.
    PhaseView before({170}); before.AddSpawn(35769, 495.031f, 2971.54f, {});
    if (before.HasVisibleEntry(35769) || before.HasVisibleAnchor({35769}, 493, 2972) ||
        before.HasVisibleAnchor({35769}, 9000, 9000)) return 2;
    PhaseView after({170}); after.AddSpawn(35769, 495.031f, 2971.54f, {170});
    if (!after.HasVisibleEntry(35769) || !after.HasVisibleAnchor({35769}, 493, 2972)) return 3;
    PhaseView later({171}); later.AddSpawn(35769, 495.031f, 2971.54f, {170});
    if (later.HasVisibleEntry(35769) || later.HasVisibleAnchor({35769}, 493, 2972)) return 4;
    // A visible copy elsewhere must not reveal an inaccessible location's pin.
    before.AddSpawn(35769, 1500, 1500, {170});
    if (!before.HasVisibleEntry(35769) || before.HasVisibleAnchor({35769}, 493, 2972) ||
        !before.HasVisibleAnchor({35769}, 1500, 1500)) return 5;
    // Unknown actors, remote markers and unanchored areas stay available to the client.
    if (!before.HasVisibleEntry(36608) || !before.HasVisibleAnchor({36608}, 493, 2972) ||
        !before.HasVisibleAnchor({35769}, 9000, 9000) || !before.HasVisibleAnchor({}, 493, 2972)) return 6;
    PhaseView group({170}); group.AddSpawn(1, 0, 0, {171, 170});
    if (!group.HasVisibleAnchor({1}, 0, 0)) return 7;
    PhaseView gm({171}, true); gm.AddSpawn(35769, 495, 2972, {170});
    if (!gm.HasVisibleAnchor({35769}, 493, 2972)) return 8;
    std::cout << "Quest NPC phase, default phase, group, GM, location and unknown-actor cases passed\n";
    return 0;
}
