/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_BIDDEN_GATE_RULES_H
#define SKYFIRE_BIDDEN_GATE_RULES_H

#include <cstdint>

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
#endif
