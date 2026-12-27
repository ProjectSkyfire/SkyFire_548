/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_SKIES_COMBAT_RULES_H
#define SKYFIRE_SKIES_COMBAT_RULES_H
#include <cstdint>
namespace WanderingIsle
{
enum class SkiesPhase : std::uint32_t { Idle,Flying,Landing,Ground,Defeated };
constexpr std::uint32_t SkiesStunTime=12000,SkiesSweepTime=2500,SkiesLauncherCooldown=30000;
inline bool SkiesShouldStart(SkiesPhase phase,bool participantPresent)
{
    return phase==SkiesPhase::Idle && participantPresent;
}
inline bool SkiesLauncherAllowed(bool active,bool alive,bool visible,bool withinReach,bool ready,bool overhead,SkiesPhase phase)
{
    return active && alive && visible && withinReach && ready && overhead &&
        (phase==SkiesPhase::Idle || phase==SkiesPhase::Flying || phase==SkiesPhase::Landing);
}
inline bool SkiesLandingDue(std::uint32_t health,std::uint32_t maximum,std::uint32_t landings)
{
    return maximum && ((landings==0 && std::uint64_t(health)*100<std::uint64_t(maximum)*80) ||
        (landings==1 && std::uint64_t(health)*100<std::uint64_t(maximum)*30));
}
inline bool SkiesCreditAllowed(bool active,bool alive,bool visible,bool nearby,bool contributor)
{
    return active && alive && visible && nearby && contributor;
}
}
#endif
