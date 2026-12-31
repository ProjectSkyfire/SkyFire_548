/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_east.h"
#include <cmath>
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while(false)
namespace
{
using namespace WanderingIsle;
struct Sample { CartPoint position, direction; };
float Length(CartPoint a, CartPoint b)
{
    return std::sqrt((b.x-a.x)*(b.x-a.x)+(b.y-a.y)*(b.y-a.y)+(b.z-a.z)*(b.z-a.z));
}
Sample Evaluate(CartPoint start, CartLeg const* legs, std::size_t count, unsigned elapsed)
{
    for (std::size_t n=0;n<count;++n)
    {
        auto const& leg=legs[n];
        if (elapsed>=leg.duration) { elapsed-=leg.duration; start=leg.points[leg.count-1]; continue; }
        float total=0; CartPoint previous=start;
        for (std::size_t i=0;i<leg.count;++i) { total+=Length(previous,leg.points[i]); previous=leg.points[i]; }
        float distance=total*elapsed/leg.duration; previous=start;
        for (std::size_t i=0;i<leg.count;++i)
        {
            auto next=leg.points[i]; float length=Length(previous,next);
            if (distance<=length && length>0)
            {
                CartPoint direction{(next.x-previous.x)/length,(next.y-previous.y)/length,(next.z-previous.z)/length};
                return {{previous.x+direction.x*distance,previous.y+direction.y*distance,previous.z+direction.z*distance},direction};
            }
            distance-=length; previous=next;
        }
        return {previous,{0,0,0}};
    }
    return {start,{0,0,0}};
}
}
int main()
{
    using namespace WanderingIsle;
    CHECK(CartTripFor(57710)->vehicle==57208 && CartTripFor(107784)->quest==29680);
    CHECK(CartTripFor(59497)->vehicle==59496 && CartTripFor(114453)->quest==29775);
    CHECK(CartTripFor(59498)->yak==59498 && !CartTripFor(59499)); // Static yak is not the summoned puller.
    CHECK(!CartTripFor(57740)); // Do not alter the later crash-site route.
    CHECK(CanBoardIslandCart(true,true,false,false,true,true,true));
    for (unsigned condition=0;condition<7;++condition)
    {
        bool v[]={true,true,false,false,true,true,true};v[condition]=!v[condition];
        CHECK(!CanBoardIslandCart(v[0],v[1],v[2],v[3],v[4],v[5],v[6]));
    }
    CHECK(ToFarm[0].duration==75685 && ToFarm[1].duration==18506);
    CHECK(YakToFarm[0].duration==75283 && YakToFarm[1].duration==18506);
    CHECK(YakToTemple[0].duration==79593 && YakToTemple[1].duration==14982);
    CHECK(ToFarm[0].count==28 && ToFarm[1].count==8 && ToTemple[0].count==30 && ToTemple[1].count==6);
    CHECK(std::fabs(ToFarm[1].points[7].x-544.44617f)<0.001f);
    CHECK(std::fabs(ToTemple[1].points[5].x-640.17706f)<0.001f);
    for (auto const& trip : CartTrips)
    {
        // Captured eject spells precede the second spline: that spline is
        // empty departure, not another part of the passenger's ride.
        CHECK(trip.passengerLegs==1 && trip.passengerLegs<trip.count);
        CartJourney journey;
        CHECK(journey.Leg()==0 && !journey.Unloaded());
        CHECK(journey.Arrive(trip)==CartArrival::Unload && journey.Leg()==1);
        CHECK(journey.Unloaded() && !journey.PassengerLeft()); // Eject callback must not cancel departure.
        CHECK(journey.Arrive(trip)==CartArrival::Finish && journey.Leg()==2);
        CHECK(journey.Arrive(trip)==CartArrival::Finish && journey.Leg()==2); // Never unload twice.
        CartJourney abandoned;
        CHECK(abandoned.PassengerLeft()); // Manual dismount before arrival cancels the ride.
        CHECK(abandoned.Arrive(trip)==CartArrival::Finish && !abandoned.Unloaded());
    }
    auto farmStop=ToFarm[0].points[ToFarm[0].count-1];
    CHECK(std::fabs(farmStop.x-615.658f)<0.001f && std::fabs(farmStop.y-3096.2422f)<0.001f);
    auto templeStop=ToTemple[0].points[ToTemple[0].count-1];
    CHECK(std::fabs(templeStop.x-744.53644f)<0.001f && std::fabs(templeStop.y-3595.507f)<0.001f);
    CartPoint const cartStarts[]={{979.06946f,2863.8682f,88.038994f},{588.7031f,3165.64f,89.0208f}};
    CartPoint const yakStarts[]={{979.3733f,2860.2925f,88.377594f},{587.61456f,3161.9185f,89.47642f}};
    // Replay both actors at the same elapsed time through every road bend
    // and the leg transition. The puller must remain ahead, within its hitch
    // spacing, until the captured paths converge at the final stopping point.
    for (unsigned tripIndex=0;tripIndex<2;++tripIndex)
    {
        auto const& trip=CartTrips[tripIndex]; unsigned duration=0;
        for (std::size_t n=0;n<trip.count;++n) duration+=trip.legs[n].duration;
        for (unsigned t=0;t+1500<duration;t+=100)
        {
            auto cart=Evaluate(cartStarts[tripIndex],trip.legs,trip.count,t);
            auto yak=Evaluate(yakStarts[tripIndex],trip.yakLegs,trip.count,t);
            float lead=(yak.position.x-cart.position.x)*cart.direction.x+
                (yak.position.y-cart.position.y)*cart.direction.y+(yak.position.z-cart.position.z)*cart.direction.z;
            CHECK(lead>1.5f && Length(cart.position,yak.position)<6.0f);
        }
    }
    for (auto const& trip : CartTrips)
        for (std::size_t n=0;n<trip.count;++n)
            for (std::size_t i=1;i<trip.legs[n].count;++i)
            {
                auto a=trip.legs[n].points[i-1],b=trip.legs[n].points[i];
                CHECK(std::isfinite(b.z) && std::hypot(a.x-b.x,a.y-b.y)<60.0f);
            }
    return 0;
}
