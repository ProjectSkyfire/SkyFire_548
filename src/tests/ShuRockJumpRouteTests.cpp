/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ShuRockJumpRoute.h"
#include <cmath>
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    using WanderingIsle::ShuRockLanding;
    auto first=ShuRockLanding(860,103069,1040.96f,2851.64f,89.3562f);
    CHECK(first);
    auto second=ShuRockLanding(860,103070,first->x,first->y,first->z);
    CHECK(second);
    auto third=ShuRockLanding(860,103077,second->x,second->y,second->z);
    CHECK(third);
    auto final=ShuRockLanding(860,103069,third->x,third->y,third->z);
    CHECK(first && second && third && final && first!=final);
    CHECK(std::fabs(first->x-1045.349f)<0.001f && std::fabs(first->z-91.039406f)<0.001f);
    CHECK(std::fabs(second->x-1054.53125f)<0.001f);
    CHECK(std::fabs(third->x-1063.5601f)<0.001f);
    CHECK(std::fabs(final->x-1077.0192f)<0.001f);
    // The final trap can fire while the player is still finishing the prior arc.
    CHECK(ShuRockLanding(860,103069,1061.0f,2843.4f,95.0f)==final);
    CHECK(ShuRockLanding(0,103069,1040.96f,2851.64f,89.3562f)==nullptr);
    CHECK(ShuRockLanding(860,1,1040.96f,2851.64f,89.3562f)==nullptr);
    return 0;
}
