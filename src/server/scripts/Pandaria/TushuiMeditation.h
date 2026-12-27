/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_TUSHUI_MEDITATION_H
#define SKYFIRE_TUSHUI_MEDITATION_H
#include <cstdint>
namespace Tushui
{
// The private encounter's lifetime and the public turn-in actor's lifetime
// differ. Removing scene actors must not revoke sight of the waiting Master.
inline bool KeepTurnInDetection(bool onIsle, bool finished, bool nextQuestStarted = false)
{
    return onIsle && finished && !nextQuestStarted;
}
// Damage eligibility differs from the initially assigned combat opponent.
// The participant and their pet can help either entrance defender.
inline bool CanDamageTroublemaker(std::uint64_t owner, std::uint64_t opponent,
    std::uint64_t attacker, std::uint64_t attackerOwner)
{
    return owner && attacker && (attacker == owner || attackerOwner == owner || attacker == opponent);
}
// Each participant owns this clock. Invalidating an attempt must discard it;
// a replacement attempt never inherits another player's elapsed time.
class Meditation
{
public:
    enum class Result { Running, Completed, Cancelled };
    Result Advance(std::uint32_t diff, bool eligible)
    {
        if (!eligible) { elapsed = 0; return Result::Cancelled; }
        if (elapsed >= Duration) return Result::Running;
        elapsed += diff >= Duration - elapsed ? Duration - elapsed : diff;
        return elapsed == Duration ? Result::Completed : Result::Running;
    }
    std::uint32_t Elapsed() const { return elapsed; }
    static constexpr std::uint32_t Duration = 90000;
private:
    std::uint32_t elapsed = 0;
};
}
#endif
