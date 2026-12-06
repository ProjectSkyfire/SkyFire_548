/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#ifndef DEADMINES_TELEPORTER_RULES_H
#define DEADMINES_TELEPORTER_RULES_H
#include <cstdint>
namespace DeadminesTeleporter
{
    // The entrance is always a safe return destination. Forward destinations
    // still require their own completed boss, even for a forged menu selection.
    inline bool Allowed(std::uint32_t action, std::uint8_t completed, bool combat)
    {
        return !combat && (action == 0 || (action < 4 && (completed & (1u << action))));
    }
}
#endif
