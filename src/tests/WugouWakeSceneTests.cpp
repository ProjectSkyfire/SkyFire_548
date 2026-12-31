/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_east.h"
#include <iostream>
#include <vector>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    using namespace WanderingIsle;
    WugouClock clock; WugouBeat beat;
    clock.Advance(60000);CHECK(!clock.Pop(beat)); // No splash means no wake/credit.
    CHECK(clock.StartSplash());
    clock.Advance(5070);CHECK(!clock.Pop(beat));
    clock.Advance(1);CHECK(clock.Pop(beat) && beat==WugouBeat::Wake);
    CHECK(!clock.StartSplash()); // A second hit cannot restart the sequence.
    clock.Advance(233);CHECK(!clock.Pop(beat));
    clock.Advance(1);CHECK(clock.Pop(beat) && beat==WugouBeat::Credit);
    clock.Advance(794);CHECK(!clock.Pop(beat));
    clock.Advance(1);CHECK(clock.Pop(beat) && beat==WugouBeat::Roar);
    clock.Advance(795);CHECK(!clock.Pop(beat));
    clock.Advance(1);CHECK(clock.Pop(beat) && beat==WugouBeat::Laugh);
    clock.Advance(1574);CHECK(!clock.Pop(beat));
    clock.Advance(1);CHECK(clock.Pop(beat) && beat==WugouBeat::Step);
    clock.Advance(826);CHECK(!clock.Pop(beat));
    clock.Advance(1);CHECK(clock.Pop(beat) && beat==WugouBeat::Follow);CHECK(!clock.Pop(beat));
    clock.Advance(60000);CHECK(!clock.Pop(beat));
    WugouClock delayed;CHECK(delayed.StartSplash());delayed.Advance(12000);
    std::vector<WugouBeat> events;while(delayed.Pop(beat)) events.push_back(beat);
    CHECK((events==std::vector<WugouBeat>{WugouBeat::Wake,WugouBeat::Credit,WugouBeat::Roar,WugouBeat::Laugh,WugouBeat::Step,WugouBeat::Follow}));
    CHECK(WugouCanStart(true,true,true,true,false));
    CHECK(!WugouCanStart(true,false,true,true,false));CHECK(!WugouCanStart(true,true,false,true,false));
    CHECK(!WugouCanStart(true,true,true,false,false));CHECK(!WugouCanStart(true,true,true,true,true));
    CHECK(!WugouCanStart(false,true,true,true,false));
    CHECK(WugouNeedsPair(true,true,true,true,false,false));CHECK(!WugouNeedsPair(true,true,true,false,false,false));
    CHECK(WugouNeedsPair(true,true,false,false,true,false)); // Recover finished followers, not another splash.
    CHECK(!WugouNeedsPair(true,true,false,false,true,true));CHECK(!WugouNeedsPair(false,true,true,true,false,false));
    CHECK(!WugouNeedsPair(true,false,true,true,false,false));CHECK(!WugouNeedsPair(true,true,false,false,false,false));
    CHECK(WugouOwns(42,42));CHECK(!WugouOwns(0,42));CHECK(!WugouOwns(42,43));
    CHECK(WugouCanCredit(true,true,true,true));
    CHECK(!WugouCanCredit(false,true,true,true));CHECK(!WugouCanCredit(true,false,true,true));
    CHECK(!WugouCanCredit(true,true,false,true));CHECK(!WugouCanCredit(true,true,true,false));
    CHECK(WugouWalkAt==1623 && WugouSplashAt==10062);
    return 0;
}
