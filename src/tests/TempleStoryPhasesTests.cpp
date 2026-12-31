/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_north.h"
#include "ServerPhaseGroups.h"
#include "QuestMarkerPhase.h"
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)

int main()
{
    using namespace WanderingIsle;
    using namespace Skyfire::Phases;
    TempleProgress p{};
    std::uint32_t expected[] = {1323,1324,1325,1326,1327};
    for (unsigned stage = 0; stage != 5; ++stage)
    {
        p.fireArrived = stage >= 1;
        p.waterReturnStarted = stage >= 2;
        p.earthDelivered = stage >= 3;
        p.airReturnStarted = stage >= 4;
        CHECK(std::uint32_t(TempleStageFor(p)) == expected[stage]);
        std::set<std::uint32_t> phases{169};
        for (std::uint32_t phase = 1323; phase <= 1327; ++phase)
        {
            CHECK(TemplePhaseActive(phase, true, true, p) == (phase == expected[stage]));
            CHECK(!TemplePhaseActive(phase, false, true, p));
            if (TemplePhaseActive(phase, true, false, p)) phases.insert(phase);
        }
        // The same group data resolves distant and loaded Master placements.
        Skyfire::QuestMarkers::PhaseView view(phases);
        view.AddSpawn(54786, 960, 3606, *ServerGroup(TempleOpeningMasterGroup));
        view.AddSpawn(54786, 925, 3601, *ServerGroup(TempleInnerMasterGroup));
        CHECK(view.HasVisibleEntry(54786) == (stage < 4));
        CHECK(Skyfire::QuestMarkers::SharesPhase(phases, *ServerGroup(TempleOpeningMasterGroup)) == (stage < 2));
        CHECK(Skyfire::QuestMarkers::SharesPhase(phases, *ServerGroup(TempleInnerMasterGroup)) == (stage >= 2 && stage < 4));
        CHECK(TemplePhaseActive(1027, true, true, p) == (stage >= 2));
        CHECK(TemplePhaseActive(1028, true, true, p) == (stage >= 2));
        CHECK(TemplePhaseActive(1029, true, true, p) == (stage >= 3));
        CHECK(TemplePhaseActive(1030, true, true, p) == (stage >= 4));
        for (std::uint32_t phase : {1027u,1028u,1029u,1030u})
            CHECK(!TemplePhaseActive(phase, true, false, p));
        CHECK(!TemplePhaseActive(545, true, true, p));
    }
    // Loading a later checkpoint remains coherent even without earlier flags.
    p = {}; p.healed = true;
    CHECK(TempleStageFor(p) == TempleStage::AfterAir);
    CHECK(TemplePhaseActive(545, true, true, p));
    CHECK(!TemplePhaseActive(545, false, false, p));
    p = {}; p.masterFarewell = true;
    CHECK(TempleStageFor(p) == TempleStage::AfterAir);
    CHECK(!TemplePhaseActive(545, true, true, p));
    // Abandoning an unfinished fire delivery returns the opening layout.
    p = {};
    CHECK(TemplePhaseActive(1323, true, true, p));
    CHECK(!TemplePhaseActive(1324, true, true, p));
    CHECK(!ServerGroup(123456));
    std::cout << "Temple stage exclusivity, remote markers, rescue phases and checkpoint cleanup passed\n";
}
