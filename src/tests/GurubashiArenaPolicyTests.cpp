/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "GurubashiArenaPolicy.h"
#include <iostream>

int main()
{
    using namespace GurubashiArenaPolicy;
    unsigned failures = 0;
    auto check = [&](bool value, char const* message)
    {
        if (!value) { ++failures; std::cerr << message << '\n'; }
    };
    std::uint64_t start = 1200000000;
    auto first = Window(start, start, 180, 120, true);
    check(first.cycle == start && first.remaining == 7200, "First treasure window starts with two hours");
    auto late = Window(start + 7199, start, 180, 120, true);
    check(late.cycle == start && late.remaining == 1, "A late restart must not extend the scheduled window");
    check(!Window(start + 7200, start, 180, 120, false).cycle, "Inactive windows cannot create treasure");
    auto forced = Window(start + 8000, start, 180, 120, true);
    check(forced.cycle == start && forced.remaining == 7200, "Explicit GM activation remains testable");
    auto next = Window(start + 10800, start, 180, 120, true);
    check(next.cycle == start + 10800 && next.remaining == 7200, "Three-hour recurrence advances its persistent identity");
    check(!Window(start - 1, start, 180, 120, true).cycle, "Pre-anchor timestamps must not underflow");
    check(!Window(start, start, 0, 120, true).cycle, "Invalid recurrence cannot divide by zero");
    check(!Window(start, start, 180, 0, true).cycle, "Zero-duration treasure cannot spawn");
    check(ShouldPlace(first, 0, 0, false), "Fresh event must place a chest");
    check(!ShouldPlace(first, 0, first.cycle, false), "An exhausted chest must not respawn within one process");
    check(!ShouldPlace(first, first.cycle, 0, false), "An opened chest must not respawn after restart");
    check(!ShouldPlace(first, next.cycle, 0, false), "A backwards clock must not duplicate past rewards");
    check(!ShouldPlace(first, 0, 0, true), "Existing chest prevents duplicate placement");
    check(ShouldPlace(next, first.cycle, first.cycle, false), "The next event may award fresh treasure");
    check(!ShouldPlace({}, 0, 0, false), "Inactive event cannot place treasure");
    check(ChallengeQuest(true, false, false) == 26451, "The introduction permits its challenger");
    check(ChallengeQuest(false, true, true) == 26452, "The unlocked daily permits its challenger");
    check(ChallengeQuest(false, true, false) == 0, "The daily cannot bypass its introduction");
    check(ChallengeQuest(false, false, true) == 0, "Rewarded players without an active quest get no encounter");
    for (unsigned bits = 0; bits < 32; ++bits)
        check(CanCredit(bits & 1, bits & 2, bits & 4, bits & 8, bits & 16) == (bits == 31),
            "Death, logout, ring exit, distance and abandonment must each block encounter credit");
    return failures ? 1 : 0;
}
