/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_west.h"
#include <iostream>
#define CHECK(x) do { if (!(x)) { std::cerr<<"Failed line "<<__LINE__<<'\n';return 1; } } while(false)
int main()
{
    using namespace WanderingIsle;
    CHECK(BalloonPlayerSeat==0 && BalloonAysaSeat==1 && BalloonJiSeat==2);
    CHECK(BalloonCanStart(true,true,true,true));
    CHECK(!BalloonCanStart(true,true,false,true));
    CHECK(!BalloonCanStart(true,true,true,false));
    CHECK(!BalloonCanStart(false,true,true,true));
    CHECK(!BalloonCanStart(true,false,true,true));
    CHECK(!BalloonCanDiscover(true,true,true,2));
    CHECK(BalloonCanDiscover(true,true,true,3));
    CHECK(!BalloonCanDiscover(true,true,false,3));
    CHECK(!BalloonCanDiscover(false,true,true,3));
    CHECK(!BalloonCanDiscover(true,false,true,3));
    CHECK(sizeof(BalloonLegs)/sizeof(BalloonLeg)==4);
    CHECK(BalloonLegs[0].duration==44491 && BalloonLegs[1].duration==98889);
    CHECK(BalloonLegs[2].duration==42320 && BalloonLegs[3].duration==29142);
    CHECK(BalloonLines[0].entry==56660 && BalloonLines[0].at==93);
    CHECK(BalloonLines[7].entry==56661);
    bool shen=false;
    for (auto const& line : BalloonLines) if (line.entry==56676) { shen=true;CHECK(line.sound>=27822 && line.sound<=27827); }
    CHECK(shen);
    for (unsigned i=1;i<sizeof(BalloonLines)/sizeof(BalloonLine);++i) CHECK(BalloonLines[i].at>BalloonLines[i-1].at);
    CHECK(BalloonLines[23].at<BalloonFinishTime);
    return 0;
}
