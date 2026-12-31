/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_ZONE_WANDERING_ISLE_EAST_H
#define SKYFIRE_ZONE_WANDERING_ISLE_EAST_H

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

// SingingPoolCurses
namespace WanderingIsle
{
struct PoolCurseBinding { std::uint32_t trigger, spell; };
static PoolCurseBinding const SingingPoolBindings[] = {
    {6988, 102939}, {6989, 102939}, // Both shallow volumes form the skunk pool.
    {6987, 102938}, {7012, 102940}, {6991, 102941}, {6990, 102942}
};
static std::uint32_t const SingingPoolSpells[] = {102938,102939,102940,102941,102942};

struct PoolVolume
{
    float x, y, z, radius, length, width, height, yaw;
    bool Contains(float px, float py, float pz) const
    {
        double dx = px - x, dy = py - y, dz = pz - z;
        if (radius > 0) return dx*dx + dy*dy + dz*dz <= double(radius)*radius;
        double c = std::cos(yaw), s = std::sin(yaw);
        return std::fabs(dx*c + dy*s) <= length/2 &&
            std::fabs(-dx*s + dy*c) <= width/2 && std::fabs(dz) <= height/2;
    }
};

struct PoolRegion { PoolVolume volume; std::uint32_t spell; };
inline std::uint32_t CurseAt(PoolRegion const* regions, std::size_t count, float x, float y, float z)
{
    for (std::size_t i = 0; i < count; ++i)
        if (regions[i].volume.Contains(x,y,z)) return regions[i].spell;
    return 0;
}

inline bool CanUsePoolCurse(bool onIsland, bool alive, bool onVehicle, bool flying)
{
    return onIsland && alive && !onVehicle && !flying;
}

inline std::uint32_t PoolSpellFor(std::uint32_t trigger)
{
    for (auto const& pool : SingingPoolBindings)
        if (pool.trigger == trigger) return pool.spell;
    return 0;
}
}

// SingingPoolStory
namespace WanderingIsle
{
enum class PoolActorPlace { Other, Pavilion, Reflection };
struct PoolStoryProgress
{
    bool shuActive, shuCoaxed, shuComplete, shuRewarded, friendStarted, returnStarted;
};

inline bool AtReflectionStage(PoolStoryProgress const& p)
{
    return (p.shuActive && p.shuCoaxed) || p.shuComplete || p.shuRewarded || p.friendStarted || p.returnStarted;
}

inline PoolActorPlace PoolActorLocation(std::uint32_t entry, float x, float y)
{
    if (entry != 54975 && entry != 55020) return PoolActorPlace::Other;
    // Build 18019 actors 338/333 at the pavilion and 340/339 at the pool.
    float dx = x - 1023.3f, dy = y - 2881.3f;
    if (dx * dx + dy * dy < 36.0f) return PoolActorPlace::Pavilion;
    dx = x - 1086.1f; dy = y - 2845.7f;
    if (dx * dx + dy * dy < 36.0f) return PoolActorPlace::Reflection;
    return PoolActorPlace::Other;
}

inline bool PoolActorVisible(PoolActorPlace place, PoolStoryProgress const& p)
{
    if (place == PoolActorPlace::Other) return true;
    return (place == PoolActorPlace::Reflection) == AtReflectionStage(p);
}
}

// ShuWaterGame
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

// WugouWakeScene
namespace WanderingIsle
{
constexpr std::uint32_t WugouWalkAt = 1623, WugouSplashAt = 10062;
enum class WugouBeat { Wake, Credit, Roar, Laugh, Step, Follow };
struct WugouCue { std::uint32_t at; WugouBeat beat; };
// Delays from Shu's successful 118027 splash (18:04:18.868 in the capture).
static WugouCue const WugouCues[] = {
    {5071,WugouBeat::Wake}, {5305,WugouBeat::Credit},
    {6100,WugouBeat::Roar}, {6896,WugouBeat::Laugh},
    {8471,WugouBeat::Step}, {9298,WugouBeat::Follow}
};
class WugouClock
{
    std::uint64_t elapsed = 0;
    std::size_t next = 0;
    bool started = false;
public:
    bool StartSplash() { if (started) return false; started = true; return true; }
    void Advance(std::uint32_t diff) { if (started) elapsed += diff; }
    bool Pop(WugouBeat& beat)
    {
        if (!started || next == sizeof(WugouCues)/sizeof(WugouCue) || elapsed < WugouCues[next].at) return false;
        beat = WugouCues[next++].beat;
        return true;
    }
};
inline bool WugouNeedsPair(bool island, bool alive, bool incomplete, bool asked, bool finished, bool templeRewarded)
{
    return island && alive && !templeRewarded && ((incomplete && asked) || finished);
}
inline bool WugouCanStart(bool alive, bool incomplete, bool visible, bool withinRange, bool personalShu)
{
    return alive && incomplete && visible && withinRange && !personalShu;
}
inline bool WugouOwns(std::uint64_t owner, std::uint64_t viewer) { return owner && owner == viewer; }
inline bool WugouCanCredit(bool incomplete, bool asked, bool splashHit, bool awake)
{
    return incomplete && asked && splashHit && awake;
}
struct WugouPoint { float x,y,z; };
// Actual ground positions/waypoints from the personal Shu's approach spline.
static WugouPoint const WugouApproach[] = {
    {661.7318f,3133.7173f,88.8208f}, {659.2318f,3131.9673f,89.3208f},
    {655.54114f,3129.2166f,89.529236f}, {650.36163f,3125.4011f,90.25294f},
    {648.6548f,3124.1885f,90.40657f}, {638.93365f,3120.1953f,89.72048f},
    {632.58923f,3120.9697f,88.95569f}, {626.74744f,3122.7615f,88.4045f},
    {623.24695f,3125.7666f,88.12077f}, {620.49695f,3134.7666f,88.12077f},
    {621.7465f,3140.7717f,87.83704f}
};
}

// JojoReedScene
namespace WanderingIsle
{
enum class JojoAction { Talk, Boast, Step, Headbash, Bow, Prove, Follow, End };
struct JojoBeat { std::uint32_t at; JojoAction action; };
static JojoBeat const JojoBeats[] = {
    {1500,JojoAction::Boast}, {4000,JojoAction::Step},
    {7000,JojoAction::Headbash}, {9500,JojoAction::Prove},
    {17000,JojoAction::Follow}, {180000,JojoAction::End}
};
// Native wood demonstration, relative to the reward summons at 17:52:07.676.
static JojoBeat const JojoWoodBeats[] = {
    {1311,JojoAction::Talk}, {1420,JojoAction::Boast},
    {4524,JojoAction::Step}, {9345,JojoAction::Headbash},
    {11700,JojoAction::Bow}, {11872,JojoAction::Prove},
    {19797,JojoAction::Follow}, {180000,JojoAction::End}
};
// Native stone demonstration, relative to reward summons at 18:29:13.311.
static JojoBeat const JojoStoneBeats[] = {
    {1233,JojoAction::Talk}, {1373,JojoAction::Boast},
    {3635,JojoAction::Step}, {6849,JojoAction::Headbash},
    {9251,JojoAction::Bow}, {9360,JojoAction::Prove},
    {180000,JojoAction::End}
};
class JojoClock
{
    JojoBeat const* beats;
    std::size_t count;
    std::uint32_t elapsed = 0;
    std::size_t next = 0;
public:
    explicit JojoClock(bool wood = false, bool stone = false) :
        beats(stone ? JojoStoneBeats : wood ? JojoWoodBeats : JojoBeats),
        count(stone ? sizeof(JojoStoneBeats)/sizeof(JojoBeat) : wood ? sizeof(JojoWoodBeats)/sizeof(JojoBeat) : sizeof(JojoBeats)/sizeof(JojoBeat)) { }
    void Advance(std::uint32_t diff) { elapsed += diff; }
    bool Pop(JojoAction& action)
    {
        if (next == count || elapsed < beats[next].at) return false;
        action = beats[next++].action;
        return true;
    }
};
class ScrollBurnClock
{
    std::uint32_t remaining = 0;
public:
    void Start() { if (!remaining) remaining = 1000; }
    bool Advance(std::uint32_t diff)
    {
        if (!remaining) return false;
        if (diff < remaining) { remaining -= diff; return false; }
        remaining = 0;
        return true;
    }
};
inline bool JojoOwns(std::uint64_t owner, std::uint64_t other)
{
    return owner && owner == other;
}
}

// SingingPoolsCartRoutes
namespace WanderingIsle {
struct CartPoint { float x,y,z; };
struct CartLeg { CartPoint const* points; std::size_t count; std::uint32_t duration; };
static CartPoint const ToFarm0[] = {
    {981.8638000f, 2857.8052000f, 88.8158900f},
    {978.1138000f, 2848.5552000f, 87.3158900f},
    {948.3638000f, 2835.5552000f, 87.3158900f},
    {919.1138000f, 2825.0552000f, 87.3158900f},
    {895.6138000f, 2811.3052000f, 87.0658900f},
    {880.6138000f, 2807.0552000f, 83.8158900f},
    {853.3638000f, 2799.0552000f, 83.8158900f},
    {825.6138000f, 2790.8052000f, 78.5658900f},
    {802.3638000f, 2785.3052000f, 76.8158900f},
    {790.3638000f, 2792.8052000f, 75.8158900f},
    {762.8638000f, 2815.5552000f, 76.0658900f},
    {746.6138000f, 2834.8052000f, 75.8158900f},
    {746.3638000f, 2851.8052000f, 76.0658900f},
    {755.6138000f, 2869.8052000f, 75.3158900f},
    {753.3638000f, 2890.0552000f, 75.0658900f},
    {732.8638000f, 2915.0552000f, 74.5658900f},
    {703.6138000f, 2939.0552000f, 74.5658900f},
    {683.8638000f, 2954.8052000f, 75.3158900f},
    {674.1138000f, 2975.5552000f, 75.0658900f},
    {667.3638000f, 2983.3052000f, 75.3158900f},
    {660.6138000f, 2990.5552000f, 79.8158900f},
    {652.3638000f, 2999.3052000f, 75.0658900f},
    {645.1138000f, 3006.3052000f, 74.8158900f},
    {629.1138000f, 3016.5552000f, 75.3158900f},
    {616.1138000f, 3035.5552000f, 76.5658900f},
    {612.8638000f, 3061.3052000f, 80.5658900f},
    {612.8638000f, 3080.3052000f, 84.3158900f},
    {615.6580000f, 3096.2422000f, 86.5927700f},
};
static CartPoint const ToFarm1[] = {
    {618.0521000f, 3107.1710000f, 87.5441800f},
    {617.0521000f, 3131.9210000f, 87.7941800f},
    {607.0521000f, 3143.9210000f, 87.7941800f},
    {591.3021000f, 3146.6710000f, 88.0441800f},
    {574.5521000f, 3148.6710000f, 87.0441800f},
    {555.0521000f, 3159.1710000f, 78.0441800f},
    {547.3021000f, 3174.9210000f, 77.2941800f},
    {544.4461700f, 3196.5999000f, 76.9955900f},
};
static CartLeg const ToFarm[] = {
    {ToFarm0, 28, 75685},
    {ToFarm1, 8, 18506},
};
static CartPoint const ToTemple0[] = {
    {581.8697500f, 3153.3235000f, 88.2840200f},
    {573.3697500f, 3149.8235000f, 86.5340200f},
    {557.8697500f, 3157.0735000f, 79.2840200f},
    {548.1197500f, 3172.5735000f, 77.5340200f},
    {545.1197500f, 3197.3235000f, 77.2840200f},
    {538.1197500f, 3210.8235000f, 76.2840200f},
    {517.8697500f, 3225.0735000f, 74.5340200f},
    {508.1197500f, 3244.8235000f, 76.5340200f},
    {507.8697500f, 3265.3235000f, 77.7840200f},
    {512.3697500f, 3291.0735000f, 74.5340200f},
    {519.8697500f, 3315.0735000f, 73.5340200f},
    {524.3697500f, 3324.0735000f, 77.7840200f},
    {527.3697500f, 3328.8235000f, 78.2840200f},
    {532.1197500f, 3336.5735000f, 73.7840200f},
    {543.3697500f, 3355.8235000f, 76.7840200f},
    {555.1197500f, 3367.0735000f, 78.5340200f},
    {568.1197500f, 3375.8235000f, 80.5340200f},
    {608.1197500f, 3383.5735000f, 87.0340200f},
    {634.8697500f, 3392.0735000f, 93.0340200f},
    {653.1197500f, 3404.8235000f, 99.0340200f},
    {675.6197500f, 3427.3235000f, 106.7840200f},
    {685.3697500f, 3443.5735000f, 112.0340200f},
    {694.1197500f, 3467.5735000f, 118.0340200f},
    {715.6197500f, 3480.5735000f, 121.5340200f},
    {741.8697500f, 3492.3235000f, 133.7840300f},
    {751.3697500f, 3506.3235000f, 137.7840300f},
    {756.1197500f, 3525.3235000f, 139.2840300f},
    {743.1197500f, 3552.5735000f, 140.5340300f},
    {741.6197500f, 3572.5735000f, 140.7840300f},
    {744.5364400f, 3595.5070000f, 140.5472400f},
};
static CartPoint const ToTemple1[] = {
    {739.6653000f, 3604.4868000f, 140.7511000f},
    {722.4153000f, 3605.2368000f, 140.7511000f},
    {704.1653000f, 3600.9868000f, 142.0011000f},
    {683.9153000f, 3600.7368000f, 146.0011000f},
    {659.9153000f, 3602.2368000f, 147.0011000f},
    {640.1770600f, 3621.6216000f, 138.9469600f},
};
static CartLeg const ToTemple[] = {
    {ToTemple0, 30, 80052},
    {ToTemple1, 6, 15247},
};
static CartPoint const YakToFarm0[] = {
    {981.7656000f, 2857.7673000f, 88.7351800f},
    {978.0156000f, 2848.5173000f, 87.2351800f},
    {948.2656000f, 2835.5173000f, 87.2351800f},
    {919.0156000f, 2825.0173000f, 87.2351800f},
    {895.7656000f, 2811.2673000f, 86.9851800f},
    {880.7656000f, 2807.0173000f, 83.9851800f},
    {853.5156000f, 2799.0173000f, 83.7351800f},
    {825.5156000f, 2790.7673000f, 78.7351800f},
    {802.2656000f, 2785.2673000f, 76.7351800f},
    {790.2656000f, 2792.7673000f, 75.7351800f},
    {763.0156000f, 2815.5173000f, 76.2351800f},
    {746.7656000f, 2834.7673000f, 75.7351800f},
    {746.2656000f, 2851.7673000f, 75.9851800f},
    {755.5156000f, 2869.7673000f, 75.2351800f},
    {753.5156000f, 2890.0173000f, 74.9851800f},
    {732.7656000f, 2915.0173000f, 74.7351800f},
    {703.7656000f, 2939.0173000f, 74.7351800f},
    {683.7656000f, 2954.7673000f, 75.2351800f},
    {674.0156000f, 2975.5173000f, 74.9851800f},
    {667.2656000f, 2983.2673000f, 75.2351800f},
    {660.5156000f, 2990.7673000f, 79.9851800f},
    {652.2656000f, 2999.5173000f, 74.9851800f},
    {645.0156000f, 3006.2673000f, 74.7351800f},
    {629.0156000f, 3016.5173000f, 75.4851800f},
    {616.0156000f, 3035.5173000f, 76.7351800f},
    {612.7656000f, 3061.2673000f, 80.4851800f},
    {612.7656000f, 3080.2673000f, 84.4851800f},
    {615.6580000f, 3096.2422000f, 86.5927700f},
};
static CartPoint const YakToFarm1[] = {
    {618.0521000f, 3107.1710000f, 87.5441800f},
    {617.0521000f, 3131.9210000f, 87.7941800f},
    {607.0521000f, 3143.9210000f, 87.7941800f},
    {591.3021000f, 3146.6710000f, 88.0441800f},
    {574.5521000f, 3148.6710000f, 87.0441800f},
    {555.0521000f, 3159.1710000f, 78.0441800f},
    {547.3021000f, 3174.9210000f, 77.2941800f},
    {544.4461700f, 3196.5999000f, 76.9955900f},
};
static CartLeg const YakToFarm[] = {
    {YakToFarm0, 28, 75283},
    {YakToFarm1, 8, 18506},
};
static CartPoint const YakToTemple0[] = {
    {582.0755000f, 3153.4630000f, 88.2618260f},
    {573.3255000f, 3149.9630000f, 86.7618260f},
    {558.0755000f, 3156.9630000f, 79.2618260f},
    {548.0755000f, 3172.4630000f, 77.5118260f},
    {545.0755000f, 3197.4630000f, 77.5118260f},
    {538.0755000f, 3210.7130000f, 76.5118260f},
    {517.8255000f, 3224.9630000f, 74.5118260f},
    {508.0755000f, 3244.7130000f, 76.5118260f},
    {508.0755000f, 3265.4630000f, 77.7618260f},
    {512.3255000f, 3291.2130000f, 74.5118260f},
    {520.0755000f, 3315.2130000f, 73.5118260f},
    {524.3255000f, 3323.9630000f, 77.7618260f},
    {527.3255000f, 3328.7130000f, 78.2618260f},
    {532.0755000f, 3336.4630000f, 73.7618260f},
    {543.5755000f, 3355.7130000f, 76.7618260f},
    {555.0755000f, 3366.9630000f, 78.5118260f},
    {568.3255000f, 3375.7130000f, 80.5118260f},
    {608.0755000f, 3383.4630000f, 87.0118260f},
    {635.0755000f, 3392.2130000f, 93.2618260f},
    {653.0755000f, 3404.9630000f, 99.0118260f},
    {675.5755000f, 3427.2130000f, 106.7618260f},
    {685.3255000f, 3443.7130000f, 112.0118260f},
    {694.0755000f, 3467.4630000f, 118.0118260f},
    {715.5755000f, 3480.7130000f, 121.5118260f},
    {741.8255000f, 3492.2130000f, 133.7618300f},
    {751.3255000f, 3506.4630000f, 137.7618300f},
    {756.0755000f, 3525.2130000f, 139.2618300f},
    {743.0755000f, 3552.7130000f, 140.5118300f},
    {741.5755000f, 3572.4630000f, 140.7618300f},
    {744.5364400f, 3595.5070000f, 140.5472400f},
};
static CartPoint const YakToTemple1[] = {
    {739.8467400f, 3604.4863000f, 140.7472200f},
    {722.5967400f, 3605.2363000f, 140.7472200f},
    {704.0967400f, 3600.9863000f, 141.9972200f},
    {683.8467400f, 3600.7363000f, 145.9972200f},
    {659.8467400f, 3602.2363000f, 146.9972200f},
    {640.1770600f, 3621.6216000f, 138.9469600f},
};
static CartLeg const YakToTemple[] = {
    {YakToTemple0, 30, 79593},
    {YakToTemple1, 6, 14982},
};
struct CartTrip { std::uint32_t stop, vehicle, yak, spell, quest; CartLeg const* legs; CartLeg const* yakLegs; std::size_t count, passengerLegs; };
static CartTrip const CartTrips[] = {
    {57710,57208,57207,107784,29680,ToFarm,YakToFarm,2,1},
    {59497,59496,59498,114453,29775,ToTemple,YakToTemple,2,1}
};
inline CartTrip const* CartTripFor(std::uint32_t entry) { for (auto const& t : CartTrips) if (entry==t.stop || entry==t.vehicle || entry==t.yak || entry==t.spell) return &t; return nullptr; }
inline bool CanBoardIslandCart(bool onIsland, bool alive, bool inCombat, bool riding, bool unlocked, bool close, bool los) { return onIsland && alive && !inCombat && !riding && unlocked && close && los; }
enum class CartArrival { Continue, Unload, Finish };
class CartJourney
{
    std::size_t leg=0;
    bool unloaded=false, finished=false;
public:
    std::size_t Leg() const { return leg; }
    bool Unloaded() const { return unloaded; }
    bool PassengerLeft()
    {
        // The arrival eject callback is synchronous. Mark unloading before
        // releasing the passenger so it cannot cancel the empty departure.
        if (!unloaded) finished=true;
        return finished;
    }
    CartArrival Arrive(CartTrip const& trip)
    {
        if (finished) return CartArrival::Finish;
        ++leg;
        if (!unloaded && leg==trip.passengerLegs) { unloaded=true; return CartArrival::Unload; }
        if (leg>=trip.count) { finished=true; return CartArrival::Finish; }
        return CartArrival::Continue;
    }
};
}

#endif
