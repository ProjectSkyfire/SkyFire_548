/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SF_LEGACY_TRANSPORT_START_STATE_H
#define SF_LEGACY_TRANSPORT_START_STATE_H
namespace Skyfire { namespace GameObjects {
    inline unsigned TransportCreateClock(bool usesPathClock, unsigned pathProgress, unsigned serverTime)
    {
        return usesPathClock ? pathProgress : serverTime;
    }
    inline unsigned HeldLegacyTransportState(bool /*waitingAtPathStart*/) { return 25u; }
    inline unsigned LegacyTransportLaunchPreamble() { return 24u; }
} }
#endif
