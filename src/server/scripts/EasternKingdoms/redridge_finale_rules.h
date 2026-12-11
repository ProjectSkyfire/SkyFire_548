/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#ifndef REDRIDGE_FINALE_RULES_H
#define REDRIDGE_FINALE_RULES_H
#include <algorithm>
#include <cstdint>

namespace RedridgeFinale
{
    inline unsigned WaveSize(unsigned credited, unsigned living)
    {
        if (credited >= 200 || living >= 8) return 0;
        return std::min(200 - credited, 8 - living);
    }

    // A single, ordered outro handles both ordinary damage and a lethal burst.
    // Losing the participating player cancels the scene instead of awarding credit.
    class DragonSequence
    {
    public:
        enum Phase { Landing, Combat, Outro, Complete, Cancelled };
        enum Action : unsigned { None = 0, Burn = 1, Leap = 2, Depart = 4, Credit = 8 };
        Phase GetPhase() const { return phase; }
        bool Land()
        {
            if (phase != Landing) return false;
            phase = Combat;
            return true;
        }
        bool Damage(std::uint32_t health, std::uint32_t maximum, std::uint32_t amount)
        {
            if (phase != Combat || !amount || !health || !maximum) return false;
            if (amount < health && std::uint64_t(health - amount) * 100 > std::uint64_t(maximum) * 30) return false;
            phase = Outro;
            elapsed = 0;
            return true;
        }
        unsigned Update(std::uint32_t diff, bool participantPresent)
        {
            if (!participantPresent)
            {
                if (phase != Complete) phase = Cancelled;
                return None;
            }
            if (phase != Outro) return None;
            elapsed = std::min<std::uint64_t>(12000, elapsed + diff);
            unsigned actions = 0;
            if (elapsed >= 2000) actions |= Burn;
            if (elapsed >= 4000) actions |= Leap;
            if (elapsed >= 6000) actions |= Depart;
            if (elapsed >= 12000) { actions |= Credit; phase = Complete; }
            unsigned fresh = actions & ~emitted;
            emitted |= actions;
            return fresh;
        }
    private:
        Phase phase = Landing;
        std::uint64_t elapsed = 0;
        unsigned emitted = 0;
    };
}
#endif
