/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_west.h"
#include <iostream>
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    using namespace WanderingIsle;
    CHECK(SkiesShouldStart(SkiesPhase::Idle,true));
    CHECK(!SkiesShouldStart(SkiesPhase::Idle,false));
    CHECK(!SkiesShouldStart(SkiesPhase::Flying,true));
    CHECK(!SkiesShouldStart(SkiesPhase::Ground,true));
    CHECK(!SkiesShouldStart(SkiesPhase::Defeated,true));
    CHECK(SkiesLauncherAllowed(true,true,true,true,true,true,SkiesPhase::Idle));
    CHECK(SkiesLauncherAllowed(true,true,true,true,true,true,SkiesPhase::Flying));
    CHECK(!SkiesLauncherAllowed(true,true,true,true,true,true,SkiesPhase::Ground));
    CHECK(!SkiesLauncherAllowed(true,true,true,true,true,true,SkiesPhase::Defeated));
    CHECK(!SkiesLauncherAllowed(false,true,true,true,true,true,SkiesPhase::Flying));
    CHECK(!SkiesLauncherAllowed(true,false,true,true,true,true,SkiesPhase::Flying));
    CHECK(!SkiesLauncherAllowed(true,true,false,true,true,true,SkiesPhase::Flying));
    CHECK(!SkiesLauncherAllowed(true,true,true,false,true,true,SkiesPhase::Flying));
    CHECK(!SkiesLauncherAllowed(true,true,true,true,false,true,SkiesPhase::Flying));
    CHECK(!SkiesLauncherAllowed(true,true,true,true,true,false,SkiesPhase::Flying));
    CHECK(!SkiesLandingDue(3802,4752,0) && SkiesLandingDue(3564,4752,0));
    CHECK(!SkiesLandingDue(1427,4752,1) && SkiesLandingDue(1190,4752,1));
    CHECK(!SkiesLandingDue(1,4752,2) && !SkiesLandingDue(0,0,0));
    CHECK(!SkiesLandingDue(4000000000u,4000000000u,0));
    CHECK(SkiesCreditAllowed(true,true,true,true,true));
    CHECK(!SkiesCreditAllowed(true,true,true,true,false));
    CHECK(!SkiesCreditAllowed(false,true,true,true,true));
    CHECK(!SkiesCreditAllowed(true,false,true,true,true));
    CHECK(!SkiesCreditAllowed(true,true,false,true,true));
    CHECK(!SkiesCreditAllowed(true,true,true,false,true));
    return 0;
}
