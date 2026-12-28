/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_PEI_WU_HEALER_STATE_H
#define SKYFIRE_PEI_WU_HEALER_STATE_H

#include "Creature.h"
#include "ThreatManager.h"
#include "HostileRefManager.h"

namespace PeiWu
{
inline bool ResumeWoundHealing(Creature& healer)
{
    if (!healer.IsAlive()) return false;
    if (!healer.IsInCombat()) return true;
    if (!healer.getAttackers().empty() ||
        !healer.getThreatManager().isThreatListEmpty() ||
        !healer.getHostileRefManager().isEmpty()) return false;

    // Passive creatures have no player/pet combat timeout. Once the last
    // hostile reference is gone, resume in place without an evade reset,
    // healing to full or sending the rescued actor back to its original home.
    healer.ClearInCombat();
    return true;
}
}
#endif
