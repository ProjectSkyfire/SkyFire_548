/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_SHU_WATER_GAME_H
#define SKYFIRE_SHU_WATER_GAME_H
#include <cstdint>
#include <algorithm>

namespace WanderingIsle
{
// Spell initialization discards the explicit destination of 116810 because
// its implicit target is a channel caster. The summon reads the cached effect
// destination; updating only the packet destination leaves it on Shu's rock.
template<class Destination>
void SetShuWaterTarget(Destination& effect, Destination& explicitTarget, float x, float y, float z)
{
    effect.Relocate(x, y, z, 0.0f);
    explicitTarget = effect;
}
enum class ShuAction { Spout, Cast, Burst, Jump };
// Build 18019: 136954/137021/137042/137058 and following cycles.
// Preserve elapsed time across update boundaries and process every due action.
class ShuCycle
{
    std::uint64_t elapsed = 0, next = 0;
    unsigned stage = 0;
public:
    void Reset() { elapsed = next = stage = 0; }
    void Advance(std::uint32_t diff) { elapsed += diff; }
    void JumpDuration(std::uint32_t duration)
    {
        next = 6000 + (duration ? duration + 2000 : 1200);
    }
    bool Pop(ShuAction& action)
    {
        static std::uint32_t const due[] = {0, 4000, 4800, 6000};
        if (stage == 4)
        {
            if (!next || elapsed < next) return false;
            elapsed -= next; stage = 0; next = 0;
        }
        if (elapsed < due[stage]) return false;
        action = static_cast<ShuAction>(stage++);
        return true;
    }
};
inline bool ShuParticipant(bool alive, bool incomplete) { return alive && incomplete; }
inline bool ShuGameObserver(bool alive, bool finished) { return alive && !finished; }
inline bool ShuFarmVisible(bool farmRewarded, bool poolFollowerPresent)
{
    return farmRewarded && !poolFollowerPresent;
}
struct ShuHandoffPoint { float x,y,z; };
// Ground waypoints observed after 105881 (packets 141143 through 141214).
// The spell destination is the player at Ji, not the farm actor's position.
static ShuHandoffPoint const ShuFarmHandoffPath[] = {
    {627.2366f,3141.5550f,88.2926f},
    {633.7366f,3132.3050f,89.0426f},
    {635.15466f,3129.8550f,88.43384f},
    {634.65466f,3126.3550f,88.93384f},
    {637.15466f,3125.8550f,89.43384f},
    {642.3690f,3124.8500f,89.4677f},
    {649.9523f,3126.8018f,90.00682f},
    {655.4019f,3131.5593f,89.538345f},
    {660.0469f,3135.8264f,88.80701f},
    {663.9175f,3136.5483f,88.35327f},
    {665.7880f,3136.7700f,87.899536f}
};
inline bool ShuFollowerNeeded(bool onIsland, bool alive, bool gameComplete, bool gameRewarded, bool farmRewarded)
{
    return onIsland && alive && (gameComplete || gameRewarded) && !farmRewarded;
}
enum class ShuFollowAction { Despawn, Handoff, Follow, Keep };
inline float ShuCartFollowSpeed(float normal, float cartSpeed, float distance)
{
    // Match the road spline, then close a gap without teleporting the spirit.
    float catchup=std::min(4.0f,std::max(0.0f,(distance-5.0f)*0.5f));
    return std::max(normal,cartSpeed)+catchup;
}
inline ShuFollowAction ShuFollowState(bool ownerAvailable, bool farmRewarded, bool needed, bool ending, bool following)
{
    if (!ownerAvailable) return ShuFollowAction::Despawn;
    if (ending) return ShuFollowAction::Keep;
    if (farmRewarded) return ShuFollowAction::Handoff;
    if (!needed) return ShuFollowAction::Despawn;
    return following ? ShuFollowAction::Keep : ShuFollowAction::Follow;
}
}
#endif
