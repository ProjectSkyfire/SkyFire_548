/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Chat.h"
#include "GameObjectAI.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "zone_wandering_isle.h"
#include "zone_wandering_isle_east.h"
#include <unordered_map>

namespace WanderingIsle
{

Creature* FindPersonalActor(Player const* player, std::uint32_t entry)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->GetEntry() == entry && actor->IsInWorld() && actor->IsAlive()) return actor;
    return nullptr;
}
std::uint64_t SummonerGuid(Creature* actor)
{
    TempSummon* summon = actor ? actor->ToTempSummon() : nullptr;
    return summon ? summon->GetSummonerGUID() : 0;
}
Player* SummonerPlayer(Creature* actor)
{
    std::uint64_t guid = SummonerGuid(actor);
    return guid ? ObjectAccessor::GetPlayer(*actor, guid) : nullptr;
}
}
// Carts
namespace WanderingIsleShared
{
namespace Carts
{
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
}
}

// Jojo
namespace WanderingIsleShared
{
namespace Jojo
{
using WanderingIsle::SummonerGuid;
using WanderingIsle::FindPersonalActor;
namespace
{
constexpr uint32 Jojo = 57638, Reeds = 57636, WoodJojo = 57669, Planks = 57667, StoneJojo = 57670, Blocks = 57668;


void Say(Creature* actor, Player* player, char const* text)
{
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
}

class JojoScene : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), wood(creature->GetEntry() == 55478 || creature->GetEntry() == Planks || creature->GetEntry() == WoodJojo), stone(creature->GetEntry() == 55585 || creature->GetEntry() == Blocks || creature->GetEntry() == StoneJojo), clock(wood,stone) { }
        bool const wood, stone;
        WanderingIsle::JojoClock clock;
        uint64 owner = 0;
        bool ending = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry() == 55021 || me->GetEntry() == 55478 || me->GetEntry() == 55585) return !FindPersonalActor(player, stone ? StoneJojo : wood ? WoodJojo : Jojo);
            // Map insertion precedes IsSummonedBy. The native summoner is already
            // available for the first visibility check, including stationary props.
            return WanderingIsle::JojoOwns(SummonerGuid(me), player->GetGUID());
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (me->GetEntry() == 55021 || me->GetEntry() == 55478 || me->GetEntry() == 55585) return;
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || player->GetMapId() != 860) { me->DespawnOrUnsummon(); return; }
            owner = player->GetGUID();
            // Replaying the scene must not leave another private actor behind.
            std::list<TempSummon*> old = player->GetSummons();
            for (TempSummon* actor : old)
                if (actor != me && actor->GetEntry() == me->GetEntry()) actor->DespawnOrUnsummon();
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->SetWalk(true);
            me->setActive(true);
            me->DespawnOrUnsummon(180000);
            me->UpdateObjectVisibility();
        }
        void End(Player* player)
        {
            if (ending) return;
            ending = true;
            if (player)
                if (Creature* reeds = FindPersonalActor(player, stone ? Blocks : wood ? Planks : Reeds)) reeds->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->GetEntry() != (stone ? StoneJojo : wood ? WoodJojo : Jojo) || ending) return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || player->GetMapId() != 860) { End(player); return; }
            clock.Advance(diff);
            WanderingIsle::JojoAction action;
            while (clock.Pop(action))
                switch (action)
                {
                    case WanderingIsle::JojoAction::Talk:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        break;
                    case WanderingIsle::JojoAction::Boast:
                        if (!wood && !stone) me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        Say(me, player, stone ?
                            "These are the densest stones across all of Shen-zin Su, yet they are as nothing before my mighty head." : wood ?
                            "Our crafters build the finest wooden planks.  They would weather the most brutal of storms.  But they are as water before the storm of my crushing skull." :
                            "The reeds of the Singing Pools are the hardest in all of the land, but they are as air before my mighty brow.");
                        break;
                    case WanderingIsle::JojoAction::Step:
                        if (stone) me->GetMotionMaster()->MovePoint(1,1077.31f,4179.94f,205.77373f);
                        else if (wood) me->GetMotionMaster()->MovePoint(1,599.215f,3132.27f,89.06574f);
                        else me->GetMotionMaster()->MovePoint(1,1039.19f,3284.26f,129.3971f);
                        break;
                    case WanderingIsle::JojoAction::Headbash:
                        if (Creature* reeds = FindPersonalActor(player, stone ? Blocks : wood ? Planks : Reeds))
                        {
                            me->SetFacingToObject(reeds);
                            me->CastSpell(me,stone ? 129294 : wood ? 129293 : 129272,false); // Native missile triggers the matching stack impact.
                        }
                        break;
                    case WanderingIsle::JojoAction::Bow:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                        break;
                    case WanderingIsle::JojoAction::Prove:
                        if (!wood && !stone) me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                        Say(me, player, stone ? "Any who yet doubt my strength are simply foolish." : wood ? "Nothing made by pandaren hands can withstand me." : "Many have tested my claim, and I yet stand proven.");
                        break;
                    case WanderingIsle::JojoAction::Follow:
                        // The capture retains the personal Jojo as a follower
                        // after the demonstration, until the native summon expires.
                        me->GetMotionMaster()->MoveFollow(player,2.0f,0.0f);
                        break;
                    case WanderingIsle::JojoAction::End:
                        End(player);
                        return;
                }
        }
    };
public:
    explicit JojoScene(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class JojoImpact : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* caster = GetCaster()->ToCreature();
            uint64 owner = SummonerGuid(caster);
            uint32 material = GetSpellInfo()->Id == 108846 ? Blocks : GetSpellInfo()->Id == 108831 ? Planks : Reeds;
            targets.remove_if([owner,material](WorldObject* object)
            {
                Creature* actor = object->ToCreature();
                return !actor || actor->GetEntry() != material || !WanderingIsle::JojoOwns(owner,SummonerGuid(actor));
            });
        }
        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };
public:
    explicit JojoImpact(char const* name) : SpellScriptLoader(name) { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class JojoDestination : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        Targets const destinationType;
    public:
        explicit Script(Targets target) : destinationType(target) { }
    private:
        void Select(SpellDestination& destination)
        {
            if (GetCaster()->GetMapId() != 860) return;
            Position position;
            if (GetSpellInfo()->Id == 108786) position.Relocate(1038.5538f,3286.3855f,128.1765f,4.921828f);
            else if (GetSpellInfo()->Id == 108808) position.Relocate(1039.4913f,3283.111f,129.5231f,1.815142f);
            else if (GetSpellInfo()->Id == 108827) position.Relocate(601.6198f,3132.89f,88.097603f,3.3161256f);
            else if (GetSpellInfo()->Id == 108847) position.Relocate(1075.6024f,4177.9688f,204.62984f,0.7853982f);
            else if (GetSpellInfo()->Id == 108845) position.Relocate(1078.0868f,4180.6807f,205.88479f,3.8920841f);
            else position.Relocate(598.3958f,3132.111f,89.17931f,0.12217305f);
            destination.Relocate(position);
        }
        void Register() OVERRIDE
        {
            // Registration also runs during startup, before a spell instance exists.
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::Select,EFFECT_0,destinationType);
        }
    };
    Targets const destinationType;
public:
    JojoDestination(char const* name, Targets target) : SpellScriptLoader(name), destinationType(target) { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(destinationType); }
};

class WisdomScroll : public GameObjectScript
{
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        WanderingIsle::ScrollBurnClock burn;
        void OnStateChanged(uint32 state, Unit* user) OVERRIDE
        {
            // Native goober use handles eligibility, animation and credit.
            if (state==uint32(LootState::GO_ACTIVATED) && user && user->ToPlayer() &&
                user->ToPlayer()->GetQuestStatus(29778)==QUEST_STATUS_INCOMPLETE) burn.Start();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!burn.Advance(diff)) return;
            // Retail sends the scroll model's burn/despawn animation about one
            // second after use. Keep its normal two-minute spawn delay.
            go->SendObjectDeSpawnAnim(go->GetGUID());
            go->RemoveFlag(GAMEOBJECT_FIELD_FLAGS,GO_FLAG_IN_USE);
            go->SetGoState(GOState::GO_STATE_READY);
            go->SetLootState(LootState::GO_READY);
            go->ForcedDespawn();
        }
    };
public:
    WisdomScroll() : GameObjectScript("go_defaced_wisdom_scroll") { }
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

class JojoVisibility : public PlayerScript
{
    struct State { uint32 timer = 0; uint8 personal = 0; };
    std::unordered_map<uint64, State> states;
public:
    JojoVisibility() : PlayerScript("player_jojo_reed_scene") { }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        State& state = states[player->GetGUID()];
        if (state.timer > diff) { state.timer -= diff; return; }
        state.timer = 250;
        uint8 personal = (FindPersonalActor(player, Jojo) ? 1 : 0) | (FindPersonalActor(player, WoodJojo) ? 2 : 0) | (FindPersonalActor(player, StoneJojo) ? 4 : 0);
        if (personal != state.personal)
        {
            state.personal = personal;
            player->UpdateObjectVisibility();
        }
    }
};
}
void AddSC_jojo_reed_scene()
{
    new JojoScene("npc_jojo_reed_scene");
    new JojoScene("npc_jojo_wood_scene");
    new JojoScene("npc_jojo_stone_scene");
    new JojoImpact("spell_jojo_reed_impact");
    new JojoImpact("spell_jojo_wood_impact");
    new JojoImpact("spell_jojo_stone_impact");
    new JojoDestination("spell_jojo_reed_destination",TARGET_DEST_NEARBY_ENTRY_OR_DB);
    new JojoDestination("spell_jojo_wood_destination",TARGET_DEST_NEARBY_ENTRY);
    new JojoDestination("spell_jojo_stone_destination",TARGET_DEST_NEARBY_ENTRY);
    new WisdomScroll();
    new JojoVisibility();
}
}
}

void AddSC_wandering_island()
{
    WanderingIsleNorth::FactionChoice::AddSC_wandering_isle_faction_choice();
    WanderingIsleNorth::FusPond::AddSC_fus_pond_rescue();
    WanderingIsleNorth::Tushui::AddSC_tushui_meditation();
    WanderingIsleWest::Braziers::AddSC_challenger_fires();
    WanderingIsleNorth::HuoArrival::AddSC_huo_temple_arrival();
    WanderingIsleNorth::Temple::AddSC_temple_story_phases();
    WanderingIsleEast::Pools::AddSC_singing_pool_curses();
    WanderingIsleShared::Jojo::AddSC_jojo_reed_scene();
    WanderingIsleWest::Fireworks::AddSC_fe_feng_village();
    WanderingIsleWest::Dafeng::AddSC_dafeng_wind_chamber();
    WanderingIsleWest::Skies::AddSC_battle_for_the_skies();
    WanderingIsleNorth::Training::AddSC_wandering_isle_training();
    WanderingIsleWest::Balloon::AddSC_shen_zin_su_balloon();
    WanderingIsleSouth::Gates::AddSC_bidden_to_greatness();
    WanderingIsleSouth::PeiWu::AddSC_pei_wu_forest();
    WanderingIsleWest::Staves::AddSC_wandering_isle_staves();
    WanderingIsleNorth::Draft::AddSC_wandering_isle_draft();
    WanderingIsleEast::Wugou::AddSC_wugou_wake_scene();
    WanderingIsleNorth::TempleMaster::AddSC_wandering_isle_temple_master();
    WanderingIsleWest::Huo::AddSC_wandering_isle_huo();
    WanderingIsleNorth::Jaomin::AddSC_wandering_isle_jaomin();
}
