/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_east.h"
#include <cmath>
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while(false)
struct TestDestination
{
    unsigned map;
    float x, y, z, orientation;
    void Relocate(float a, float b, float c, float d) { x=a; y=b; z=c; orientation=d; }
};
int main()
{
    using namespace WanderingIsle;
    // Reproduce the channel-target fallback: the cached effect points at a
    // high rock even if the caller originally supplied a water destination.
    TestDestination cached{860,1127.26f,2859.80f,97.2817f,2.33874f};
    TestDestination explicitTarget{0,0,0,0,0};
    SetShuWaterTarget(cached, explicitTarget, 1100.0781f, 2888.3645f, 92.140175f);
    CHECK(cached.x==1100.0781f && cached.y==2888.3645f && cached.z==92.140175f);
    CHECK(explicitTarget.x==cached.x && explicitTarget.y==cached.y && explicitTarget.z==cached.z);
    CHECK(cached.map==860 && explicitTarget.map==860 && explicitTarget.orientation==0.0f);
    ShuCycle cycle; ShuAction action;
    CHECK(cycle.Pop(action) && action == ShuAction::Spout);
    cycle.Advance(3999); CHECK(!cycle.Pop(action));
    cycle.Advance(1); CHECK(cycle.Pop(action) && action == ShuAction::Cast);
    cycle.Advance(799); CHECK(!cycle.Pop(action));
    cycle.Advance(1); CHECK(cycle.Pop(action) && action == ShuAction::Burst);
    cycle.Advance(1199); CHECK(!cycle.Pop(action));
    cycle.Advance(1); CHECK(cycle.Pop(action) && action == ShuAction::Jump);
    cycle.JumpDuration(2856); // Captured diagonal leap at packet 137062.
    cycle.Advance(4855); CHECK(!cycle.Pop(action));
    cycle.Advance(1); CHECK(cycle.Pop(action) && action == ShuAction::Spout);
    // A stalled update must preserve the cast/burst/jump order, not skip stages.
    cycle.Advance(6100);
    CHECK(cycle.Pop(action) && action == ShuAction::Cast);
    CHECK(cycle.Pop(action) && action == ShuAction::Burst);
    CHECK(cycle.Pop(action) && action == ShuAction::Jump);
    cycle.JumpDuration(0); // The capture sometimes chooses the occupied rock.
    cycle.Advance(1099); CHECK(!cycle.Pop(action));
    cycle.Advance(1); CHECK(cycle.Pop(action) && action == ShuAction::Spout);
    cycle.Reset(); CHECK(cycle.Pop(action) && action == ShuAction::Spout);
    CHECK(ShuParticipant(true, true));
    CHECK(!ShuParticipant(false, true) && !ShuParticipant(true, false));
    CHECK(ShuGameObserver(true, false));
    CHECK(!ShuGameObserver(true, true) && !ShuGameObserver(false, false));
    // A rewarded spectator cannot keep the game running alone. Another
    // unfinished player's attempt must remain available after their turn-in.
    CHECK(!(ShuGameObserver(true,true) || ShuGameObserver(true,true)));
    CHECK(ShuGameObserver(true,true) || ShuGameObserver(true,false));
    CHECK(ShuFollowerNeeded(true,true,true,false,false)); // Fifth credit, before reward.
    CHECK(ShuFollowerNeeded(true,true,false,true,false)); // Turned in; next quest not accepted yet.
    CHECK(!ShuFollowerNeeded(true,true,false,false,false)); // Abandoned before completion.
    CHECK(!ShuFollowerNeeded(true,true,true,true,true)); // Farm handoff finished.
    CHECK(!ShuFollowerNeeded(false,true,true,true,false));
    CHECK(!ShuFollowerNeeded(true,false,true,true,false));
    // Guardian initialization invokes evade after summon. A lost FOLLOW
    // movement must be restored while the already-accepted next quest is active.
    CHECK(ShuFollowState(true,false,true,false,false)==ShuFollowAction::Follow);
    CHECK(ShuFollowState(true,false,true,false,true)==ShuFollowAction::Keep);
    CHECK(ShuFollowState(true,false,false,false,false)==ShuFollowAction::Despawn);
    CHECK(ShuFollowState(true,true,false,false,true)==ShuFollowAction::Handoff);
    // Once sent to the farm's pool, don't interrupt the handoff to follow again.
    CHECK(ShuFollowState(true,true,false,true,false)==ShuFollowAction::Keep);
    CHECK(ShuFollowState(false,true,false,true,false)==ShuFollowAction::Despawn);
    // The road spline is faster than a normal follower. Catch-up must gain
    // ground, remain bounded and return to the cart's speed near the owner.
    CHECK(ShuCartFollowSpeed(7.0f,8.5f,4.0f)==8.5f);
    CHECK(ShuCartFollowSpeed(7.0f,8.5f,9.0f)==10.5f);
    CHECK(ShuCartFollowSpeed(7.0f,8.5f,100.0f)==12.5f);
    CHECK(ShuCartFollowSpeed(7.0f,0.0f,4.0f)==7.0f);
    CHECK(!ShuFarmVisible(false,true)); // Arriving with the private follower.
    CHECK(!ShuFarmVisible(false,false)); // Walking here before the quest.
    CHECK(!ShuFarmVisible(true,true)); // Rewarded, handoff still walking.
    CHECK(ShuFarmVisible(true,false)); // Arrived or logging in after reward.
    // Visibility is evaluated for each player: one unfinished handoff must
    // not hide the settled farm actor from another rewarded player.
    CHECK(!ShuFarmVisible(true,true) && ShuFarmVisible(true,false));
    auto const& end=ShuFarmHandoffPath[sizeof(ShuFarmHandoffPath)/sizeof(ShuHandoffPoint)-1];
    CHECK(std::fabs(end.x-665.788f)<0.001f && std::fabs(end.y-3136.77f)<0.001f);
    CHECK(std::hypot(end.x-628.2232f,end.y-3140.7246f)>35.0f); // Do not mistake the spell's caster destination for the farm.
    return 0;
}
