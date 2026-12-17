/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "BootyBayQuestPolicy.h"
#include <iostream>

int main()
{
    using namespace BootyBayQuestPolicy;
    unsigned failures=0;
    auto check=[&](bool value,char const* message) { if (!value) { ++failures;std::cerr<<message<<'\n'; } };
    for (unsigned bits=0;bits<4;++bits)
        check(BattleActive(bits&1,bits&2)==(bits==1),"Battle must begin after Doublerum and end after the final reward");
    for (unsigned bits=0;bits<64;++bits)
        check(CanBoard(bits&1,bits&2,bits&4,bits&8,bits&16,bits&32)==(bits==51),"Flight eligibility must reject combat, death, vehicles, and missing prerequisites");
    for (unsigned bits=0;bits<8;++bits)
        check(CanFinishCampaign(bits&1,bits&2,bits&4)==(bits==7),"All three battle branches must be rewarded before the finale");
    check(MissingActors(10,0,0)==10,"Fresh quest needs its full actor population");
    check(MissingActors(10,7,2)==1,"Partial progress only replaces missing living actors");
    check(MissingActors(10,10,0)==0,"Completed objectives must not repopulate");
    check(MissingActors(10,11,0)==0,"Excess credit must not underflow");
    check(MissingActors(10,7,4)==0,"Extra living actors must not underflow");
    check(OwnsEncounter(123,123),"Encounter owner should be eligible");
    check(!OwnsEncounter(123,124),"Other players cannot use private encounter credit");
    check(!OwnsEncounter(0,0),"Unowned actors cannot become shared quest encounters");
    return failures ? 1 : 0;
}
