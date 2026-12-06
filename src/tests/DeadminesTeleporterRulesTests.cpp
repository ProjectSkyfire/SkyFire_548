/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "deadmines_teleporter_rules.h"
#include <limits>
int main()
{
    // Returning to the entrance must work even if an earlier boss was skipped.
    // Every forward destination independently requires its completed encounter.
    for (unsigned completed = 0; completed < 16; ++completed)
        for (unsigned action = 0; action < 4; ++action)
        {
            bool expected = action == 0 || (completed & (1u << action));
            if (DeadminesTeleporter::Allowed(action, completed, false) != expected) return 1;
            if (DeadminesTeleporter::Allowed(action, completed, true)) return 2;
        }
    if (DeadminesTeleporter::Allowed(4, 255, false)) return 3;
    if (DeadminesTeleporter::Allowed(std::numeric_limits<unsigned>::max(), 255, false)) return 4;
    return 0;
}
