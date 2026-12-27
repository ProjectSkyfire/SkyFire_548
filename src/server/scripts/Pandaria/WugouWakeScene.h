/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_WUGOU_WAKE_SCENE_H
#define SKYFIRE_WUGOU_WAKE_SCENE_H
#include <cstdint>
#include <cstddef>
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
#endif
