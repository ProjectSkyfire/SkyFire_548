/* Project SkyFire - see LICENSE.md. */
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
