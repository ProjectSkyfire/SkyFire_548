/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_GURUBASHI_ARENA_POLICY_H
#define SKYFIRE_GURUBASHI_ARENA_POLICY_H

#include <cstdint>

namespace GurubashiArenaPolicy
{
    struct TreasureWindow
    {
        std::uint64_t cycle = 0;
        std::uint32_t remaining = 0;
    };

    inline TreasureWindow Window(std::uint64_t now, std::uint64_t start,
        std::uint32_t periodMinutes, std::uint32_t lengthMinutes, bool active)
    {
        TreasureWindow result;
        if (!active || !start || now < start || !periodMinutes || !lengthMinutes)
            return result;
        std::uint64_t period = std::uint64_t(periodMinutes) * 60;
        std::uint64_t length = std::uint64_t(lengthMinutes) * 60;
        std::uint64_t elapsed = (now - start) % period;
        result.cycle = now - elapsed;
        // A GM may explicitly start the event during its normally inactive hour.
        result.remaining = static_cast<std::uint32_t>(elapsed < length ? length - elapsed : length);
        return result;
    }

    inline bool ShouldPlace(TreasureWindow const& window, std::uint64_t opened,
        std::uint64_t handled, bool chestExists)
    {
        return window.cycle && window.remaining && opened < window.cycle &&
            handled != window.cycle && !chestExists;
    }

    inline std::uint32_t ChallengeQuest(bool introIncomplete, bool dailyIncomplete, bool introRewarded)
    {
        return introIncomplete ? 26451 : dailyIncomplete && introRewarded ? 26452 : 0;
    }

    inline bool CanCredit(bool ownerPresent, bool alive, bool inRing, bool inRange, bool incomplete)
    {
        return ownerPresent && alive && inRing && inRange && incomplete;
    }
}
#endif
