/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_BOT_CLIENT_UPDATE_POLICY_H
#define SKYFIRE_BOT_CLIENT_UPDATE_POLICY_H

namespace BotClientUpdatePolicy
{
    inline bool NeedsObjectUpdates(bool isBot, bool hasSocket, bool hasInstanceSocket, bool observerNeedsObjectUpdates)
    {
        return !isBot || hasSocket || hasInstanceSocket || observerNeedsObjectUpdates;
    }
}

#endif
