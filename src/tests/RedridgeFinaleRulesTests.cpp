/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "redridge_finale_rules.h"
#include <cstdint>
#include <limits>

int main()
{
    using namespace RedridgeFinale;
    for (unsigned credited = 0; credited <= 205; ++credited)
        for (unsigned living = 0; living <= 12; ++living)
        {
            unsigned count = WaveSize(credited, living);
            if (count && (living + count > 8 || credited + count > 200)) return 1;
            if ((credited >= 200 || living >= 8) && count) return 2;
        }
    if (WaveSize(199, 0) != 1 || WaveSize(0, 0) != 8) return 3;
    DragonSequence normal;
    if (normal.Damage(100, 100, 100)) return 4; // Cannot skip the landing.
    if (!normal.Land() || normal.Land()) return 5;
    if (normal.Damage(100, 100, 1)) return 6;
    if (!normal.Damage(100, 100, 70)) return 7;
    if (normal.Update(1999, true)) return 8;
    if (normal.Update(1, true) != DragonSequence::Burn) return 9;
    if (normal.Update(2000, true) != DragonSequence::Leap) return 10;
    if (normal.Update(2000, true) != DragonSequence::Depart) return 11;
    if (normal.Update(6000, true) != DragonSequence::Credit) return 12;
    if (normal.Update(12000, true)) return 13; // Credit is emitted once.
    DragonSequence burst;
    burst.Land();
    if (!burst.Damage(100, 100, std::numeric_limits<std::uint32_t>::max())) return 14;
    if (burst.Update(std::numeric_limits<std::uint32_t>::max(), true) != 15) return 15;
    if (burst.Update(1, true)) return 16;
    DragonSequence interrupted;
    interrupted.Land();interrupted.Damage(100,100,100);
    if (interrupted.Update(12000, false)) return 17;
    if (interrupted.GetPhase() != DragonSequence::Cancelled || interrupted.Update(12000, true)) return 18;
    DragonSequence overflow;
    overflow.Land();
    if (overflow.Damage(std::numeric_limits<std::uint32_t>::max(), std::numeric_limits<std::uint32_t>::max(), 1)) return 19;
    return 0;
}
