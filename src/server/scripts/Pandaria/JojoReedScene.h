/* Project SkyFire - see LICENSE.md. */
#ifndef SKYFIRE_JOJO_REED_SCENE_H
#define SKYFIRE_JOJO_REED_SCENE_H
#include <cstdint>
#include <cstddef>
namespace WanderingIsle
{
enum class JojoAction { Boast, Step, Headbash, Prove, Follow, End };
struct JojoBeat { std::uint32_t at; JojoAction action; };
static JojoBeat const JojoBeats[] = {
    {1500,JojoAction::Boast}, {4000,JojoAction::Step},
    {7000,JojoAction::Headbash}, {9500,JojoAction::Prove},
    {17000,JojoAction::Follow}, {180000,JojoAction::End}
};
class JojoClock
{
    std::uint32_t elapsed = 0;
    std::size_t next = 0;
public:
    void Advance(std::uint32_t diff) { elapsed += diff; }
    bool Pop(JojoAction& action)
    {
        if (next == sizeof(JojoBeats)/sizeof(JojoBeat) || elapsed < JojoBeats[next].at) return false;
        action = JojoBeats[next++].action;
        return true;
    }
};
inline bool JojoOwns(std::uint64_t owner, std::uint64_t other)
{
    return owner && owner == other;
}
}
#endif
