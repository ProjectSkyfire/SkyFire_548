/* Project SkyFire - see LICENSE.md. */
#include "JojoReedScene.h"
#include <iostream>
#include <vector>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while(false)
int main()
{
    using namespace WanderingIsle;
    JojoClock clock;JojoAction action;
    clock.Advance(1499);CHECK(!clock.Pop(action));
    clock.Advance(1);CHECK(clock.Pop(action) && action==JojoAction::Boast);CHECK(!clock.Pop(action));
    // A delayed world tick must preserve ordering and emit every beat once.
    clock.Advance(10000);std::vector<JojoAction> actions;
    while(clock.Pop(action)) actions.push_back(action);
    CHECK((actions==std::vector<JojoAction>{JojoAction::Step,JojoAction::Headbash,JojoAction::Prove}));
    clock.Advance(5500);CHECK(clock.Pop(action) && action==JojoAction::Follow);CHECK(!clock.Pop(action));
    clock.Advance(163000);CHECK(clock.Pop(action) && action==JojoAction::End);CHECK(!clock.Pop(action));
    clock.Advance(1000);CHECK(!clock.Pop(action));
    CHECK(JojoOwns(100,100));CHECK(!JojoOwns(100,101));CHECK(!JojoOwns(0,0));
    return 0;
}
