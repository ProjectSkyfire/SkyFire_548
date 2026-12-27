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
#include "ShuWaterGame.h"
#include "WugouWakeScene.h"
#include <unordered_map>

namespace
{
constexpr uint32 WakeQuest = 29774, TempleQuest = 29775;
constexpr uint32 FarmShu = 55556, FarmWugou = 55539, PersonalShu = 55558, PersonalWugou = 60916;
constexpr uint32 SplashHit = 1, WakeEarth = 2, FollowOwner = 3;

bool Finished(Player const* player)
{
    return player->GetQuestStatus(WakeQuest) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(WakeQuest);
}
bool Asked(Player* player) { return player->GetReqKillOrCastCurrentCount(WakeQuest,55548) != 0; }
bool NeedsPair(Player* player)
{
    return WanderingIsle::WugouNeedsPair(player->GetMapId()==860,player->IsAlive(),
        player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE,Asked(player),Finished(player),
        player->GetQuestRewardStatus(TempleQuest));
}
Creature* Own(Player const* player, uint32 entry)
{
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry()==entry && summon->IsInWorld() && summon->IsAlive()) return summon;
    return nullptr;
}
uint64 Owner(Creature* creature)
{
    TempSummon* summon = creature ? creature->ToTempSummon() : nullptr;
    return summon ? summon->GetSummonerGUID() : 0;
}
void EndPair(Player* player)
{
    std::list<TempSummon*> old = player->GetSummons();
    for (TempSummon* summon : old)
        if (summon && (summon->GetEntry()==PersonalShu || summon->GetEntry()==PersonalWugou)) summon->DespawnOrUnsummon();
    player->RemoveAurasDueToSpell(104017);
    player->RemoveAurasDueToSpell(118036);
    player->UpdateObjectVisibility();
}

struct FarmAI : ScriptedAI
{
    explicit FarmAI(Creature* creature) : ScriptedAI(creature) { }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        if (player->GetQuestRewardStatus(TempleQuest)) return false;
        if (me->GetEntry()==FarmWugou) return !Own(player,PersonalWugou);
        bool poolFollower = Own(player,55213) != nullptr;
        return WanderingIsle::ShuFarmVisible(player->GetQuestRewardStatus(29680),poolFollower) && !Own(player,PersonalShu);
    }
};

class FarmShuScript : public CreatureScript
{
public:
    FarmShuScript() : CreatureScript("npc_shu_dailo") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new FarmAI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE && player->IsAlive() && !Own(player,PersonalShu))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Shu, can you wake up Wuguo for me?",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender!=GOSSIP_SENDER_MAIN || action!=GOSSIP_ACTION_INFO_DEF+1) return true;
        if (!WanderingIsle::WugouCanStart(player->IsAlive(),player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE,
            player->CanSeeOrDetect(creature),creature->IsWithinDistInMap(player,INTERACTION_DISTANCE),Own(player,PersonalShu)!=nullptr)) return true;
        // The native spell supplies ask credit and summons both personal actors.
        player->CastSpell(player,104017,true);
        return true;
    }
};

struct WakeActorAI : ScriptedAI
{
    explicit WakeActorAI(Creature* creature) : ScriptedAI(creature), water(creature->GetEntry()==PersonalShu) { }
    bool const water;
    WanderingIsle::WugouClock clock;
    uint32 elapsed = 0, inspect = 0, retrySplash = 0;
    uint64 followTarget = 0;
    bool walked = false, splashed = false, awake = false, following = false;
    void EnterEvadeMode() OVERRIDE
    {
        // SummonGuardian calls this after IsSummonedBy. The generic evade
        // removes sleep/guardian auras and starts following the owner.
        // These passive actors keep their scene-controlled motion and auras.
        me->DeleteThreatList();
        me->CombatStop(true);
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        return WanderingIsle::WugouOwns(Owner(me),player->GetGUID());
    }
    void MatchFollow(Player* player)
    {
        Unit* target = player->GetVehicleBase();
        if (!target || (target->GetEntry()!=57208 && target->GetEntry()!=59496)) target = player;
        float base = me->GetSpeed(MOVE_RUN)/me->GetSpeedRate(MOVE_RUN);
        float speed = target==player ? 8.0f : WanderingIsle::ShuCartFollowSpeed(8.0f,target->GetSpeed(MOVE_RUN),me->GetExactDist(target));
        me->SetSpeed(MOVE_RUN,speed/base);
        me->SetSpeed(MOVE_SWIM,speed/(me->GetSpeed(MOVE_SWIM)/me->GetSpeedRate(MOVE_SWIM)));
        me->SetWalk(false);
        if (followTarget!=target->GetGUID() || !me->HasUnitState(UNIT_STATE_FOLLOW))
        {
            followTarget = target->GetGUID();
            me->GetMotionMaster()->MoveFollow(target,2.5f,water ? PET_FOLLOW_ANGLE : -PET_FOLLOW_ANGLE);
        }
    }
    void Wake()
    {
        me->RemoveAurasDueToSpell(107022);
        me->RemoveAurasDueToSpell(42386);
        me->SetControlled(false,UNIT_STATE_STUNNED);
        me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_STUNNED);
        awake = true;
    }
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player || player->GetMapId()!=860 || !player->IsAlive() || player->GetQuestRewardStatus(TempleQuest) ||
            (player->GetQuestStatus(WakeQuest)!=QUEST_STATUS_INCOMPLETE && !Finished(player))) { me->DespawnOrUnsummon(); return; }
        std::list<TempSummon*> old = player->GetSummons();
        for (TempSummon* actor : old)
            if (actor!=me && actor->GetEntry()==me->GetEntry()) actor->DespawnOrUnsummon();
        me->SetOwnerGUID(player->GetGUID());
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(false);
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->GetMotionMaster()->MoveIdle();
        me->setActive(true);
        me->CastSpell(me,water ? 105890 : 105889,true);
        if (!water)
        {
            me->RemoveAurasDueToSpell(107022);
            if (!Finished(player)) me->CastSpell(me,42386,true);
        }
        if (Finished(player)) { Wake(); following = true; MatchFollow(player); }
        me->UpdateObjectVisibility();
    }
    void SetData(uint32 type, uint32 value) OVERRIDE
    {
        if (!value) return;
        if (type==SplashHit && water) { splashed = true; clock.StartSplash(); }
        if (type==WakeEarth && !water) Wake();
        if (type==FollowOwner)
        {
            following = true;
            Wake();
            if (Player* player = ObjectAccessor::GetPlayer(*me,Owner(me))) MatchFollow(player);
        }
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        Player* player = ObjectAccessor::GetPlayer(*me,Owner(me));
        if (!player || !NeedsPair(player))
        {
            if (player) EndPair(player); else me->DespawnOrUnsummon();
            return;
        }
        if (following)
        {
            if (inspect>diff) inspect-=diff;
            else { inspect=500; MatchFollow(player); }
            return;
        }
        if (!water) return;
        elapsed += diff;
        clock.Advance(diff);
        Creature* earth = Own(player,PersonalWugou);
        if (!earth || elapsed>45000) { EndPair(player); return; }
        if (!walked && elapsed>=WanderingIsle::WugouWalkAt)
        {
            walked = true;
            me->GetMotionMaster()->Clear();
            Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
            for (auto const& point : WanderingIsle::WugouApproach) init.Path().push_back(G3D::Vector3(point.x,point.y,point.z));
            init.SetWalk(false); init.SetVelocity(8.0f); init.Launch();
        }
        if (!splashed && elapsed>=WanderingIsle::WugouSplashAt && elapsed>=retrySplash && me->IsWithinDistInMap(earth,14.0f))
        {
            retrySplash = elapsed+2000;
            me->GetMotionMaster()->Clear(); me->GetMotionMaster()->MoveIdle();
            me->StopMoving(); me->SetFacingToObject(earth);
            me->CastSpell(earth,118027,false);
        }
        WanderingIsle::WugouBeat beat;
        while (clock.Pop(beat))
        {
            switch (beat)
            {
                case WanderingIsle::WugouBeat::Wake:
                    me->CastSpell(me,118034,true);
                    earth->AI()->SetData(WakeEarth,1); awake = true;
                    break;
                case WanderingIsle::WugouBeat::Credit:
                    if (!WanderingIsle::WugouCanCredit(player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE,Asked(player),splashed,awake)) { EndPair(player); return; }
                    me->CastSpell(player,104023,true);
                    break;
                case WanderingIsle::WugouBeat::Roar: earth->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR); break;
                case WanderingIsle::WugouBeat::Laugh: me->CastSpell(me,118035,true); break;
                case WanderingIsle::WugouBeat::Step: earth->GetMotionMaster()->MovePoint(1,626.74634f,3140.732f,87.83704f); break;
                case WanderingIsle::WugouBeat::Follow:
                    earth->AI()->SetData(FollowOwner,1); SetData(FollowOwner,1); return;
            }
        }
    }
};

class WakeActorScript : public CreatureScript
{
public:
    explicit WakeActorScript(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return creature->GetEntry()==FarmWugou ? static_cast<CreatureAI*>(new FarmAI(creature)) : static_cast<CreatureAI*>(new WakeActorAI(creature));
    }
};

class WakeDestination : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Select(SpellDestination& destination)
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || player->GetMapId()!=860) return;
            Position position;
            if (Finished(player)) player->GetNearPosition(position,2.5f,GetSpellInfo()->Id==104017 ? PET_FOLLOW_ANGLE : -PET_FOLLOW_ANGLE);
            else if (GetSpellInfo()->Id==104017) position.Relocate(665.7882f,3136.7656f,88.34879f,3.91165f);
            else position.Relocate(631.4792f,3140.6946f,87.83568f,3.0574505f);
            destination.Relocate(position);
        }
        void Register() OVERRIDE
        {
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::Select,EFFECT_0,TARGET_DEST_NEARBY_ENTRY);
        }
    };
public:
    WakeDestination() : SpellScriptLoader("spell_wugou_personal_destination") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class WakeSplash : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->GetEntry()==PersonalShu && GetCaster()->GetMapId()==860; }
        void Target(WorldObject*& target)
        {
            target = nullptr;
            Player* player = ObjectAccessor::GetPlayer(*GetCaster(),Owner(GetCaster()->ToCreature()));
            if (player && player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE)
                if (Creature* earth = Own(player,PersonalWugou))
                    if (GetCaster()->IsWithinDistInMap(earth,14.0f)) target = earth;
        }
        void Hit()
        {
            Creature* caster = GetCaster()->ToCreature();
            Creature* earth = GetHitCreature();
            if (caster && earth && earth->GetEntry()==PersonalWugou && WanderingIsle::WugouOwns(Owner(caster),Owner(earth))) caster->AI()->SetData(SplashHit,1);
        }
        void Register() OVERRIDE
        {
            OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::Target,EFFECT_0,TARGET_UNIT_NEARBY_ENTRY);
            AfterHit += SpellHitFn(Script::Hit);
        }
    };
public:
    WakeSplash() : SpellScriptLoader("spell_wugou_personal_splash") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class WakeRecovery : public PlayerScript
{
    struct State { uint32 timer=0; uint8 actors=0; };
    std::unordered_map<uint64,State> states;
public:
    WakeRecovery() : PlayerScript("player_wugou_wake_recovery") { }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId()!=860)
        {
            if (Own(player,PersonalShu) || Own(player,PersonalWugou)) EndPair(player);
            states.erase(player->GetGUID()); return;
        }
        State& state = states[player->GetGUID()];
        if (state.timer>diff) { state.timer-=diff; return; }
        state.timer = 1000;
        uint8 actors = (Own(player,PersonalShu) ? 1 : 0) | (Own(player,PersonalWugou) ? 2 : 0);
        if (!NeedsPair(player)) { if (actors) EndPair(player); }
        else if (actors!=3)
        {
            state.timer = 5000;
            EndPair(player);
            player->CastSpell(player,104017,true);
        }
        actors = (Own(player,PersonalShu) ? 1 : 0) | (Own(player,PersonalWugou) ? 2 : 0);
        if (actors!=state.actors) { state.actors=actors; player->UpdateObjectVisibility(); }
    }
};
}
void AddSC_wugou_wake_scene()
{
    new FarmShuScript();
    new WakeActorScript("npc_shu_wugou_scene");
    new WakeActorScript("npc_wugou_wake_actor");
    new WakeDestination(); new WakeSplash(); new WakeRecovery();
}
