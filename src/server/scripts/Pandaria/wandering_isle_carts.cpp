/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "SingingPoolsCartRoutes.h"

namespace
{
using WanderingIsle::CartTrip;
using WanderingIsle::CartTripFor;
Creature* OwnTransport(Player const* player, uint32 entry)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->GetEntry()==entry && actor->IsInWorld() && actor->IsAlive()) return actor;
    return nullptr;
}
void LaunchCartLeg(Creature* actor, WanderingIsle::CartLeg const& route)
{
    Movement::PointsArray points;
    points.emplace_back(actor->GetPositionX(),actor->GetPositionY(),actor->GetPositionZ());
    for (std::size_t i=0;i<route.count;++i)
        points.emplace_back(route.points[i].x,route.points[i].y,route.points[i].z);
    float distance=0;
    for (std::size_t i=1;i<points.size();++i) distance+=(points[i]-points[i-1]).length();
    float speed=distance*1000.0f/route.duration;
    // Followers must see the same speed as the explicitly timed road spline.
    float base=actor->GetSpeed(MOVE_RUN)/actor->GetSpeedRate(MOVE_RUN);
    actor->SetSpeed(MOVE_RUN,speed/base);
    Movement::MoveSplineInit spline(actor);
    spline.MovebyPath(points); spline.SetWalk(false);
    spline.SetVelocity(speed);
    spline.Launch();
}
struct CartStopAI : ScriptedAI
{
    explicit CartStopAI(Creature* creature) : ScriptedAI(creature) { }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        uint32 vehicle = (me->GetEntry()==57710 || me->GetEntry()==57712) ? 57208 : 59496;
        return !OwnTransport(player, vehicle);
    }
};
struct DeliveryCartAI : ScriptedAI
{
    explicit DeliveryCartAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner=0;
    uint32 start=6000;
    WanderingIsle::CartJourney journey;
    bool boarded=false, moving=false, ending=false;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        Player* player=summoner ? summoner->ToPlayer() : nullptr;
        if (!player) { me->DespawnOrUnsummon(); return; }
        owner=player->GetGUID(); me->SetReactState(REACT_PASSIVE); me->SetWalk(false);
        me->SetFacingTo(me->GetEntry()==57208 ? 4.7822f : 4.41568f);
        me->DespawnOrUnsummon(180000);
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner==player->GetGUID(); }
    void ReleasePassenger(Player* player)
    {
        // Capture 139753/177312 ejects at the end of the passenger leg;
        // 139754/177313 is the cart leaving the stop without its passenger.
        me->CastSpell(me,50630,true);
        if (player->GetVehicleBase()==me) player->ExitVehicle();
        player->RemoveAurasDueToSpell(me->GetEntry()==57208 ? 107784 : 114453);
        me->CastSpell(player,108888,true); // Cancel Ox Cart Invisibility.
    }
    void Stop()
    {
        if (ending) return;
        ending=true; me->StopMoving();
        if (Player* player=ObjectAccessor::GetPlayer(*me,owner))
        {
            if (CartTrip const* trip=CartTripFor(me->GetEntry()))
                if (Creature* yak=OwnTransport(player,trip->yak)) yak->DespawnOrUnsummon();
            if (!journey.Unloaded()) ReleasePassenger(player);
        }
        me->DespawnOrUnsummon(1);
    }
    void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
    {
        if (passenger->GetGUID()!=owner) return;
        boarded=apply;
        if (Player* player=passenger->ToPlayer()) player->UpdateObjectVisibility();
        if (!apply && journey.PassengerLeft()) Stop();
    }
    void Next()
    {
        CartTrip const* trip=CartTripFor(me->GetEntry());
        if (!trip || journey.Leg()>=trip->count) { Stop(); return; }
        if (!journey.Leg())
        {
            Player* player=ObjectAccessor::GetPlayer(*me,owner);
            Creature* yak=player ? OwnTransport(player,trip->yak) : nullptr;
            if (!yak) { Stop(); return; }
            // Build 18019 starts both actors together. The yak has its own
            // shorter spline timing and leads the cart through each bend.
            yak->AI()->DoAction(1);
        }
        LaunchCartLeg(me,trip->legs[journey.Leg()]); moving=true;
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (ending) return;
        Player* player=ObjectAccessor::GetPlayer(*me,owner);
        if (!player || !player->IsAlive() || player->GetMapId()!=860) { Stop(); return; }
        if (start)
        {
            if (start>diff) { start-=diff; return; }
            start=0;
            if (!boarded || player->GetVehicleBase()!=me) { Stop(); return; }
            Next();
        }
        if (!journey.Unloaded() && (!boarded || player->GetVehicleBase()!=me)) { Stop(); return; }
        if (moving && me->movespline->Finalized())
        {
            CartTrip const* trip=CartTripFor(me->GetEntry());
            if (!trip) { Stop(); return; }
            auto arrival=journey.Arrive(*trip);
            if (arrival==WanderingIsle::CartArrival::Finish) { Stop(); return; }
            if (arrival==WanderingIsle::CartArrival::Unload) ReleasePassenger(player);
            Next();
        }
    }
};
struct DeliveryYakAI : ScriptedAI
{
    explicit DeliveryYakAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner=0;
    std::size_t leg=0;
    bool moving=false;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        if (summoner) owner=summoner->GetGUID();
        me->SetReactState(REACT_PASSIVE); me->SetWalk(false);
        me->SetFacingTo(me->GetEntry()==57207 ? 4.7822f : 4.36332f);
        me->DespawnOrUnsummon(180000);
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner==player->GetGUID(); }
    void Next()
    {
        CartTrip const* trip=CartTripFor(me->GetEntry());
        if (!trip || leg>=trip->count) { moving=false; return; }
        LaunchCartLeg(me,trip->yakLegs[leg++]); moving=true;
    }
    void DoAction(int32 action) OVERRIDE
    {
        if (action==1 && !leg) Next();
    }
    void UpdateAI(uint32 /*diff*/) OVERRIDE
    {
        Player* player=ObjectAccessor::GetPlayer(*me,owner);
        CartTrip const* trip=CartTripFor(me->GetEntry());
        Creature* vehicle=player && trip ? OwnTransport(player,trip->vehicle) : nullptr;
        if (!vehicle) { me->DespawnOrUnsummon(); return; }
        if (moving && me->movespline->Finalized()) Next();
    }
};
class DeliveryTransport : public CreatureScript
{
public:
    DeliveryTransport() : CreatureScript("npc_wandering_isle_delivery_transport") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        switch (creature->GetEntry())
        {
            case 57208: case 59496: return new DeliveryCartAI(creature);
            case 57207: case 59498: return new DeliveryYakAI(creature);
            default: return new CartStopAI(creature);
        }
    }
};
class DeliveryBoarding : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script)
        SpellCastResult Check()
        {
            Player* player=GetCaster()->ToPlayer();
            CartTrip const* trip=CartTripFor(GetSpellInfo()->Id);
            if (!player || !trip) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            Creature* stop=player->FindNearestCreature(trip->stop,8.0f,true);
            bool unlocked=player->GetQuestStatus(trip->quest)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(trip->quest);
            bool visible=stop && player->CanSeeOrDetect(stop) && player->IsWithinLOSInMap(stop);
            return WanderingIsle::CanBoardIslandCart(player->GetMapId()==860,player->IsAlive(),player->IsInCombat(),
                player->GetVehicle()!=nullptr,unlocked,stop!=nullptr,visible)
                ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
public:
    DeliveryBoarding() : SpellScriptLoader("spell_wandering_isle_delivery_boarding") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};
class DeliveryDestination : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script)
        void Select(SpellEffIndex)
        {
            if (GetCaster()->GetMapId()!=860 || !GetCaster()->ToPlayer()) return;
            if (WorldLocation* effect=GetHitDest())
            {
                switch (GetSpellInfo()->Id)
                {
                    case 107783: effect->Relocate(979.3733f,2860.2925f,88.29426f,4.7822f); break;
                    case 107784: effect->Relocate(979.0695f,2863.8682f,87.95566f,4.7822f); break;
                    case 114453: effect->Relocate(588.7031f,3165.6399f,88.93746f,4.41568f); break;
                    case 114454: effect->Relocate(587.6146f,3161.9185f,89.39308f,4.36332f); break;
                    default: return;
                }
                SetExplTargetDest(*effect);
            }
        }
        void Register() OVERRIDE
        {
            OnEffectLaunch += SpellEffectFn(Script::Select,EFFECT_0,SPELL_EFFECT_SUMMON);
        }
    };
public:
    DeliveryDestination() : SpellScriptLoader("spell_wandering_isle_delivery_destination") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};
}
void AddSC_wandering_isle_carts()
{
    new DeliveryTransport();
    new DeliveryBoarding();
    new DeliveryDestination();
}
