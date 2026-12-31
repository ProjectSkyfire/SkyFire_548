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
    CHECK(!WindsCalm(0) && !WindsCalm(10849) && WindsCalm(10850));
    CHECK(WindsCalm(21699) && !WindsCalm(21700));
    CHECK(!GuideMayCross(12049) && GuideMayCross(12050));
    CHECK(GuideMayCross(12549) && !GuideMayCross(12550));
    CHECK(GuideMayCross(21700+12050));
    CHECK(MayLocateDafeng(true,true,true,true,true));
    CHECK(!MayLocateDafeng(false,true,true,true,true));
    CHECK(!MayLocateDafeng(true,false,true,true,true));
    CHECK(!MayLocateDafeng(true,true,false,true,true));
    CHECK(!MayLocateDafeng(true,true,true,false,true));
    CHECK(!MayLocateDafeng(true,true,true,true,false));
    return 0;
}
