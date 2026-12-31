/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_north.h"
#include <iostream>
#include <limits>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    using Clock = Tushui::Meditation;
    Clock first, late;
    CHECK(first.Advance(45000, true) == Clock::Result::Running);
    CHECK(late.Advance(1000, true) == Clock::Result::Running);
    CHECK(first.Advance(44999, true) == Clock::Result::Running);
    CHECK(first.Advance(1, true) == Clock::Result::Completed);
    CHECK(first.Advance(1, true) == Clock::Result::Running); // Credit fires once.
    CHECK(late.Elapsed() == 1000); // A late joiner cannot inherit completion.
    for (unsigned interruption : {1u, 45000u, 89999u})
    {
        Clock attempt;
        attempt.Advance(interruption, true);
        CHECK(attempt.Advance(90000, false) == Clock::Result::Cancelled);
        CHECK(attempt.Elapsed() == 0); // Abandon/death/exit win even at completion.
        CHECK(attempt.Advance(89999, true) == Clock::Result::Running);
        CHECK(attempt.Advance(1, true) == Clock::Result::Completed);
    }
    Clock delayed;
    CHECK(delayed.Advance(std::numeric_limits<unsigned>::max(), true) == Clock::Result::Completed);
    CHECK(delayed.Elapsed() == 90000);
    // Regression: the scene is removed after five seconds, but the Master
    // must remain detectable for an arbitrarily delayed turn-in or relog.
    for (unsigned cleanupTick = 0; cleanupTick < 2400; ++cleanupTick)
        CHECK(Tushui::KeepTurnInDetection(true, first.Elapsed() == Clock::Duration));
    CHECK(!Tushui::KeepTurnInDetection(true, late.Elapsed() == Clock::Duration));
    CHECK(!Tushui::KeepTurnInDetection(false, true));
    CHECK(!Tushui::KeepTurnInDetection(true, false));
    CHECK(!Tushui::KeepTurnInDetection(true, true, true)); // Next lesson hides this Master.
    CHECK(Tushui::CanDamageTroublemaker(11, 20, 11, 0)); // Player helps the monk.
    CHECK(Tushui::CanDamageTroublemaker(11, 20, 99, 11)); // Player's pet.
    CHECK(Tushui::CanDamageTroublemaker(11, 20, 20, 0)); // Assigned monk fights back.
    CHECK(Tushui::CanDamageTroublemaker(11, 20, 21, 11)); // Other monk in the same scene helps.
    CHECK(Tushui::CanDamageTroublemaker(11, 0, 11, 0)); // Player can hit before pairing.
    CHECK(!Tushui::CanDamageTroublemaker(11, 20, 12, 0)); // Other player's scene.
    CHECK(!Tushui::CanDamageTroublemaker(11, 20, 99, 12)); // Other player's pet.
    CHECK(!Tushui::CanDamageTroublemaker(0, 20, 20, 0));
    CHECK(!Tushui::CanDamageTroublemaker(11, 0, 0, 0));
    std::cout << "Meditation isolation, cancellation, retry and completion boundaries passed\n";
}
