/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "PeiWuEventRules.h"
#include <iostream>
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    PeiWu::BoardingWait boarding;
    CHECK(!boarding.Pending());
    boarding.Begin();
    CHECK(boarding.Pending());
    CHECK(boarding.Advance(0,false)==PeiWu::BoardingResult::Waiting);
    CHECK(boarding.Advance(16,false)==PeiWu::BoardingResult::Waiting);
    CHECK(boarding.Advance(500,false)==PeiWu::BoardingResult::Waiting);
    CHECK(boarding.Pending()); // A queued vehicle join is not an immediate failure.
    CHECK(boarding.Advance(16,true)==PeiWu::BoardingResult::Attached);
    CHECK(!boarding.Pending());
    boarding.Begin();
    CHECK(boarding.Advance(1999,false)==PeiWu::BoardingResult::Waiting);
    CHECK(boarding.Advance(1,false)==PeiWu::BoardingResult::TimedOut);
    CHECK(!boarding.Pending());
    boarding.Begin();
    CHECK(boarding.Advance(5000,true)==PeiWu::BoardingResult::Attached);
    boarding.Begin(); boarding.Reset();
    CHECK(!boarding.Pending()); // Death, departure or cancellation ends the attempt.
    CHECK(PeiWu::StoryStage(false,false)==1);
    CHECK(PeiWu::StoryStage(true,false)==2);
    CHECK(PeiWu::StoryStage(true,true)==4);
    CHECK(PeiWu::PopulationVisible(5,false,false));
    CHECK(!PeiWu::PopulationVisible(5,true,false));
    CHECK(PeiWu::PopulationVisible(5,true,true));
    CHECK(!PeiWu::PopulationVisible(2,false,false));
    CHECK(PeiWu::PopulationVisible(2,true,false));
    CHECK(!PeiWu::PopulationVisible(2,true,true));
    return 0;
}
