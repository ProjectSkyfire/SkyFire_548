/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_JOJO_REED_SCENE_H
#define SKYFIRE_JOJO_REED_SCENE_H
#include <cstdint>
#include <cstddef>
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
#endif
