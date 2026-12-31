/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_ZONE_WANDERING_ISLE_SOUTH_H
#define SKYFIRE_ZONE_WANDERING_ISLE_SOUTH_H

#include <algorithm>
#include <cstdint>

// BiddenGateRules
namespace WanderingIsle
{
inline bool GateCanStart(unsigned gate, bool eligible, bool owner, bool nearby,
    bool first, bool second, bool running)
{
    return gate < 2 && eligible && owner && nearby && !running &&
        (gate == 0 ? !first : first && !second);
}

enum class GateAction
{
    FirstCredit, FirstLine, FirstOpen, Follow,
    Approach, AysaDoor, Use, UseAgain, Surprise, JamEmote, JamLine, JiTry, JiTryLine,
    JiFace, JiFlex, JiLine, JiVisual, JojoRoar, StepAside,
    JojoTry, JojoVisual, SecondOpen, Congratulations
};
struct GateEvent { std::uint32_t at; GateAction action; };

// Original build 18019 capture. Origins: 19:38:47.477 (Mandori summons)
// and 19:39:11.782 (Pei-Wu door summon). Credits are native summoner spells.
static GateEvent const MandoriEvents[] = {
    {967, GateAction::FirstCredit}, {1139, GateAction::FirstLine},
    {3978, GateAction::FirstOpen}, {4617, GateAction::Follow}
};
static GateEvent const ForestEvents[] = {
    {1014, GateAction::Approach}, {3635, GateAction::AysaDoor}, {4820, GateAction::Use},
    {6833, GateAction::UseAgain}, {6942, GateAction::Surprise},
    {9251, GateAction::JamEmote}, {9360, GateAction::JamLine},
    {11669, GateAction::JiTry}, {11762, GateAction::JiTryLine}, {14477, GateAction::JiFace},
    {16505, GateAction::JiFlex}, {16598, GateAction::JiLine},
    {20514, GateAction::JiVisual}, {25334, GateAction::JojoRoar},
    {26146, GateAction::StepAside}, {26941, GateAction::JojoTry},
    {28548, GateAction::JojoVisual}, {30155, GateAction::SecondOpen},
    {31075, GateAction::Congratulations}, {31746, GateAction::Follow}
};
}

// PeiWuEventRules
namespace PeiWu
{
enum class BoardingResult { Waiting, Attached, TimedOut };
class BoardingWait
{
    std::uint32_t remaining = 0;
public:
    void Begin() { remaining = 2000; }
    void Reset() { remaining = 0; }
    bool Pending() const { return remaining != 0; }
    BoardingResult Advance(std::uint32_t diff, bool attached)
    {
        if (attached) { remaining = 0; return BoardingResult::Attached; }
        if (diff < remaining) { remaining -= diff; return BoardingResult::Waiting; }
        remaining = 0;
        return BoardingResult::TimedOut;
    }
};
inline unsigned StoryStage(bool woundOpen, bool healed)
{
    return healed ? 4u : woundOpen ? 2u : 1u;
}
inline bool PopulationVisible(unsigned stages, bool woundOpen, bool healed)
{
    return (stages & StoryStage(woundOpen, healed)) != 0;
}
inline unsigned WoundHealerFor(unsigned trappedEntry)
{
    return trappedEntry == 60770 ? 60834 : trappedEntry == 60877 ? 60878 : 0;
}
// Healing is contributed by living, channeling healers at the wound, never
// by a spawn timer or by healers still trapped in the surrounding wreckage.
class HealingProgress
{
    unsigned power = 0;
    std::uint32_t elapsed = 0;
public:
    void Reset() { power = 0; elapsed = 0; }
    bool Advance(std::uint32_t diff, unsigned channeling)
    {
        elapsed += diff;
        while (elapsed >= 2000)
        {
            elapsed -= 2000;
            // The 18019 capture gains two points per healer every two seconds
            // (for example packets 321164 and 321256), not one point.
            power = std::min(700u, power + 2 * channeling);
        }
        return power == 700;
    }
    unsigned Power() const { return power; }
};
}

class Creature;
namespace PeiWu
{
void SetInjuredSailorState(Creature& sailor);
void ClearInjuredSailorState(Creature& sailor);
bool ResumeWoundHealing(Creature& healer);
}


#endif
