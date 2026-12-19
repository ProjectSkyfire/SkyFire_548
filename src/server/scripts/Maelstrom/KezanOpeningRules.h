/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#ifndef SKYFIRE_KEZAN_OPENING_RULES_H
#define SKYFIRE_KEZAN_OPENING_RULES_H

#include <cstdint>

namespace KezanOpening
{
    inline bool InStartingCity(std::uint32_t map, float x)
    {
        // Kezan and the Lost Isles share map 648, but not their quest actors.
        return map == 648 && x < -5000.0f;
    }

    inline std::uint32_t PracticeQuest(std::uint32_t playerClass, std::uint32_t spell)
    {
        switch (playerClass)
        {
            case 1: return spell == 100   ? 14013 : 0; // Charge
            case 3: return spell == 56641 ? 14007 : 0; // Steady Shot
            case 4: return spell == 2098  ? 14010 : 0; // Eviscerate
            case 5: return spell == 589   ? 14009 : 0; // Shadow Word: Pain
            case 7: return spell == 73899 ? 14011 : 0; // Primal Strike
            case 8: return spell == 122   ? 14008 : 0; // Frost Nova
            case 9: return spell == 172   ? 14012 : 0; // Corruption
            default: return 0;
        }
    }

    inline bool MayUseCar(bool goblin, bool inCity, bool questSeen, bool departed)
    {
        return goblin && inCity && questSeen && !departed;
    }

    inline bool MayPickUp(std::uint64_t owner, std::uint64_t player, bool driving,
        bool incomplete, bool pickedUp)
    {
        return owner && owner == player && driving && incomplete && !pickedUp;
    }
}
#endif
