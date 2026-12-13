/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "DruidStampedeRules.h"
#include <deque>
#include <iostream>

namespace
{
    enum class Aura { Ready, Timer };

    bool DrainDeathAuras(bool targetAlive, Aura initial)
    {
        std::deque<Aura> auras{initial};
        unsigned removed = 0;
        unsigned recast = 0;
        // Death cleanup restarts its aura walk when a removal applies a new aura.
        // The former Ready -> Timer -> Ready cycle never emptied this queue.
        while (!auras.empty() && removed < 10)
        {
            Aura const current = auras.front();
            auras.pop_front();
            ++removed;
            if (DruidStampedeRules::CanApplyFollowup(targetAlive, true))
            {
                auras.push_back(current == Aura::Ready ? Aura::Timer : Aura::Ready);
                ++recast;
            }
        }
        return auras.empty() && removed == 1 && recast == 0;
    }
}

int main()
{
    // IsAlive can still reflect the pre-death state while cleanup is entered.
    for (bool targetAlive : {false, true})
        for (Aura stage : {Aura::Ready, Aura::Timer})
            if (!DrainDeathAuras(targetAlive, stage))
            {
                std::cerr << "Death cleanup must drain either Stampede aura without recasting\n";
                return 1;
            }

    if (!DruidStampedeRules::CanApplyFollowup(true, false))
    {
        std::cerr << "Living Stampede consumption and timer expiry must retain follow-up casts\n";
        return 1;
    }
    if (DruidStampedeRules::CanApplyFollowup(false, false))
    {
        std::cerr << "A dead target must not start another Stampede cycle\n";
        return 1;
    }

    std::cout << "Stampede death cleanup terminates; living cycle remains enabled.\n";
    return 0;
}
