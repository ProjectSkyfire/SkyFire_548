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
    // The wood headbutt must wait for the longer captured boast, rather than
    // borrowing the reed demonstration's seven-second headbutt.
    JojoClock wood(true);
    wood.Advance(1310);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Talk);CHECK(!wood.Pop(action));
    wood.Advance(108);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Boast);
    wood.Advance(3103);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Step);
    wood.Advance(4820);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Headbash);
    wood.Advance(2354);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Bow);
    wood.Advance(171);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Prove);
    wood.Advance(7924);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::Follow);CHECK(!wood.Pop(action));
    wood.Advance(160202);CHECK(!wood.Pop(action));
    wood.Advance(1);CHECK(wood.Pop(action) && action==JojoAction::End);CHECK(!wood.Pop(action));
    // Catch-up after a delayed tick emits every wood beat once in source order.
    JojoClock delayedWood(true);delayedWood.Advance(200000);actions.clear();
    while(delayedWood.Pop(action)) actions.push_back(action);
    CHECK((actions==std::vector<JojoAction>{JojoAction::Talk,JojoAction::Boast,
        JojoAction::Step,JojoAction::Headbash,JojoAction::Bow,JojoAction::Prove,
        JojoAction::Follow,JojoAction::End}));
    delayedWood.Advance(1000);CHECK(!delayedWood.Pop(action));
    CHECK(JojoOwns(100,100));CHECK(!JojoOwns(100,101));CHECK(!JojoOwns(0,0));
    return 0;
}
