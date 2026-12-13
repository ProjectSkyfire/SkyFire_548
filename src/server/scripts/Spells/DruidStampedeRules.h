/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_DRUID_STAMPEDE_RULES_H
#define SKYFIRE_DRUID_STAMPEDE_RULES_H

namespace DruidStampedeRules
{
    inline bool CanApplyFollowup(bool targetAlive, bool removedByDeath)
    {
        return targetAlive && !removedByDeath;
    }
}

#endif
