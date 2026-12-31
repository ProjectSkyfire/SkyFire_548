/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_ZONE_WANDERING_ISLE_NORTH_H
#define SKYFIRE_ZONE_WANDERING_ISLE_NORTH_H

#include <cstdint>

// TushuiMeditation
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

// HuoTempleArrival
namespace WanderingIsle
{
enum class HuoArrivalAction { Wait, Summon, Arrive };

inline HuoArrivalAction HuoArrival(bool active, bool alive, bool onIsland,
    bool hasOwnFollower, bool followerNearby, bool atTemple, bool masterNearby)
{
    if (!active || !alive || !onIsland)
        return HuoArrivalAction::Wait;
    if (!hasOwnFollower)
        return HuoArrivalAction::Summon;
    return followerNearby && atTemple && masterNearby ? HuoArrivalAction::Arrive : HuoArrivalAction::Wait;
}
}

// HuoTempleScene
namespace WanderingIsle
{
// Build 18019 capture, relative to the turn-in controller summon. Keep each
// player's clock independent and catch up cues after a delayed world update.
static std::uint32_t const HuoTempleCueTimes[] =
    {750, 10000, 25250, 39000, 48250, 51000, 58625, 61450};
class HuoTempleSceneClock
{
    std::uint32_t elapsed = 0;
    unsigned next = 0;
public:
    void Update(std::uint32_t diff) { elapsed += diff; }
    bool Next(unsigned& cue)
    {
        if (next == 8 || elapsed < HuoTempleCueTimes[next]) return false;
        cue = next++;
        return true;
    }
    bool Finished() const { return next == 8; }
};
}

// TempleStoryPhases
namespace WanderingIsle
{
enum class TempleStage : std::uint32_t
{
    BeforeFire = 1323, AfterFire = 1324, AfterWater = 1325,
    AfterEarth = 1326, AfterAir = 1327
};

struct TempleProgress
{
    bool fireArrived, waterReturnStarted, earthDelivered, airReturnStarted;
    bool masterFarewell, healed;
};

inline TempleStage TempleStageFor(TempleProgress const& p)
{
    if (p.airReturnStarted || p.masterFarewell || p.healed) return TempleStage::AfterAir;
    if (p.earthDelivered) return TempleStage::AfterEarth;
    if (p.waterReturnStarted) return TempleStage::AfterWater;
    return p.fireArrived ? TempleStage::AfterFire : TempleStage::BeforeFire;
}

inline bool TemplePhaseActive(std::uint32_t phase, bool onIsland, bool insideTemple, TempleProgress const& p)
{
    if (!onIsland) return false;
    TempleStage stage = TempleStageFor(p);
    if (phase >= 1323 && phase <= 1327) return phase == std::uint32_t(stage);
    if (phase == 545) return p.healed;
    if (!insideTemple) return false;
    switch (phase)
    {
        case 1027: case 1028: return std::uint32_t(stage) >= 1325;
        case 1029: return std::uint32_t(stage) >= 1326;
        case 1030: return stage == TempleStage::AfterAir;
        default: return false;
    }
}
}

// WanderingIsleCombatRules
namespace WanderingIsleCombat
{
inline bool ReachesSurrender(std::uint32_t health, std::uint32_t maximum, std::uint32_t damage)
{
    if (!health || !maximum || !damage) return false;
    return damage >= health || std::uint64_t(health - damage) * 100 <= std::uint64_t(maximum) * 10;
}
inline std::uint32_t SurrenderDamage(std::uint32_t health, std::uint32_t maximum)
{
    std::uint32_t remaining = maximum / 10;
    if (!remaining) remaining = 1;
    return health > remaining ? health - remaining : 0;
}
}

#endif
