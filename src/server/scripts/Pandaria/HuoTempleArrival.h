/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_HUO_TEMPLE_ARRIVAL_H
#define SKYFIRE_HUO_TEMPLE_ARRIVAL_H

namespace WanderingIsle
{
enum class HuoArrivalAction { Wait, Summon, Arrive };

inline HuoArrivalAction HuoArrival(bool active, bool alive, bool onIsland,
    bool hasOwnFollower, bool followerNearby, bool atTemple, bool masterNearby)
{
    if (!active || !alive || !onIsland)
        return HuoArrivalAction::Wait;
    if (!hasOwnFollower)
        return HuoArrivalAction::Summon;
    return followerNearby && atTemple && masterNearby ? HuoArrivalAction::Arrive : HuoArrivalAction::Wait;
}
}
#endif
