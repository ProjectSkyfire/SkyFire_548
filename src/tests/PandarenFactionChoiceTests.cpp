/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "PandarenFactionChoice.h"
#include <iostream>
#include <limits>
#define CHECK(x) do { if (!(x)) { std::cerr<<"Failed line "<<__LINE__<<'\n';return 1; } } while (false)
int main()
{
    using namespace PandarenFate;
    CHECK(Eligible(true,860,24,true,0) && Eligible(true,860,24,true,1));
    CHECK(!Eligible(true,860,24,true,2));
    CHECK(!Eligible(true,860,24,true,std::numeric_limits<unsigned>::max()));
    CHECK(!Eligible(false,860,24,true,0) && !Eligible(true,0,24,true,0));
    CHECK(!Eligible(true,860,24,false,0));
    CHECK(!Eligible(true,860,25,true,0) && !Eligible(true,860,26,true,1));
    CHECK(ForChoice(0)->race==26 && ForChoice(0)->language==669 && ForChoice(0)->pandarenLanguage==108131 && ForChoice(0)->map==1);
    CHECK(ForChoice(1)->race==25 && ForChoice(1)->language==668 && ForChoice(1)->pandarenLanguage==108130 && ForChoice(1)->map==0);
    CHECK(ForChoice(1)->x==-9066.33f && ForChoice(1)->y==433.165f);
    CHECK(ForRace(26)==ForChoice(0) && ForRace(25)==ForChoice(1) && !ForRace(24));
    Departure departure;
    CHECK(departure.Advance(1999)==DepartureEvent::None);
    CHECK(departure.Advance(1)==DepartureEvent::Movie);
    CHECK(departure.Advance(40249)==DepartureEvent::None);
    CHECK(departure.Advance(1)==DepartureEvent::Travel);
    CHECK(departure.Advance(999999)==DepartureEvent::None);
    Departure lag;
    CHECK(lag.Advance(60000)==DepartureEvent::Movie);
    CHECK(lag.Advance(40249)==DepartureEvent::None);
    CHECK(lag.Advance(1)==DepartureEvent::Travel);
    return 0;
}
