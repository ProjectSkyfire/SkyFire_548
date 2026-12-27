/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "LegacyTransportStartState.h"
#include <cstdlib>
#include <iostream>
int main()
{
    using Skyfire::GameObjects::HeldLegacyTransportState;
    for(unsigned boat=0;boat<4;++boat)
        for(unsigned round=0;round<2;++round)
        {
            unsigned const offshore=HeldLegacyTransportState(true),dock=HeldLegacyTransportState(false);
            unsigned const launch=Skyfire::GameObjects::LegacyTransportLaunchPreamble();
            if(offshore!=25 || dock!=25 || launch!=24 || launch==dock)return EXIT_FAILURE;
            // Neither initial boarding nor a round reset may start the animation.
            if(HeldLegacyTransportState(true)==launch)return EXIT_FAILURE;
        }
    // A held boat has path progress zero, but LEVEL is an absolute stop time.
    // Using zero as its create clock adds server uptime to the client's trip.
    using Skyfire::GameObjects::TransportCreateClock;
    unsigned const serverNow=185000, dockAt=serverNow+60000;
    if(dockAt-TransportCreateClock(false,0,serverNow)!=60000)return EXIT_FAILURE;
    if(dockAt-TransportCreateClock(false,30066,serverNow+30000)!=30000)return EXIT_FAILURE;
    // World transports must retain their independent path timeline.
    if(TransportCreateClock(true,12345,serverNow)!=12345)return EXIT_FAILURE;
    if(TransportCreateClock(false,60133,0xfffffff0u)!=0xfffffff0u)return EXIT_FAILURE;
    std::cout<<"Held boat start and dock transitions passed.\n";
}
