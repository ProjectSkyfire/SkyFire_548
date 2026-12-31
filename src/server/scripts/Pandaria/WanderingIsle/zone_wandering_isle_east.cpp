/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "DBCStores.h"
#include "Log.h"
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

// Pools
namespace WanderingIsleEast
{
namespace Pools
{
/*
 * Pool/curse mappings cross-checked with the user-provided build 18019 capture
 * and the GPL WanderingIsland East scripts from alexkulya/pandaria_5.4.8.
 */


namespace
{
bool FinishedShuGame(Player const* player)
{
    return player->GetQuestStatus(29679) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29679);
}
bool NeedsShuFollower(Player const* player)
{
    return WanderingIsle::ShuFollowerNeeded(player->GetMapId() == 860, player->IsAlive(),
        player->GetQuestStatus(29679) == QUEST_STATUS_COMPLETE, player->GetQuestRewardStatus(29679),
        player->GetQuestRewardStatus(29680));
}
bool HasPoolShu(Player const* player)
{
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry()==55213 && summon->IsInWorld() && summon->IsAlive()) return true;
    return false;
}

class ShuPoolFollower : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint64 followTarget = 0;
        bool ending = false;
        uint32 inspectTimer = 2000;
        uint32 speedTimer = 0;
        float normalRunRate = 1.0f, normalSwimRate = 1.0f;
        Unit* Target(Player* player) const
        {
            Unit* cart=player->GetVehicleBase();
            return cart && (cart->GetEntry()==57208 || cart->GetEntry()==59496) ? cart : player;
        }
        void MatchSpeed(Player* player)
        {
            Unit* target=Target(player);
            float runBase=me->GetSpeed(MOVE_RUN)/me->GetSpeedRate(MOVE_RUN);
            float swimBase=me->GetSpeed(MOVE_SWIM)/me->GetSpeedRate(MOVE_SWIM);
            if (target!=player)
            {
                float speed=WanderingIsle::ShuCartFollowSpeed(normalRunRate*runBase,
                    target->GetSpeed(MOVE_RUN),me->GetExactDist(target));
                me->SetSpeed(MOVE_RUN,speed/runBase);
                me->SetSpeed(MOVE_SWIM,speed/swimBase);
                me->SetWalk(false);
            }
            else
            {
                me->SetSpeed(MOVE_RUN,normalRunRate);
                me->SetSpeed(MOVE_SWIM,normalSwimRate);
            }
        }
        void Follow(Player* player)
        {
            if (!player || ending) return;
            me->CombatStop(true);
            me->SetReactState(REACT_PASSIVE);
            Unit* target=Target(player);
            MatchSpeed(player);
            followTarget=target->GetGUID();
            me->GetMotionMaster()->MoveFollow(target, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
            SF_LOG_DEBUG("scripts", "Shu follower %u resumes follow of player %u", me->GetGUIDLow(), player->GetGUIDLow());
        }
        void EnterEvadeMode() OVERRIDE
        {
            // SummonGuardian calls this after IsSummonedBy. Keep the private
            // follower's movement, guardian aura and splash through this reset.
            Follow(ObjectAccessor::GetPlayer(*me, owner));
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || !NeedsShuFollower(player)) { me->DespawnOrUnsummon(); return; }
            owner = player->GetGUID();
            normalRunRate = me->GetSpeedRate(MOVE_RUN);
            normalSwimRate = me->GetSpeedRate(MOVE_SWIM);
            me->SetReactState(REACT_PASSIVE);
            me->CastSpell(me, 103245, true);
            me->CastSpell(me, 107030, true);
            Follow(player);
            me->UpdateObjectVisibility();
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return player->GetGUID() == owner; }
        void DoAction(int32 action) OVERRIDE
        {
            if (action != 1 || ending) return;
            ending = true;
            me->GetMotionMaster()->Clear();
            me->SetSpeed(MOVE_RUN,normalRunRate);
            me->SetSpeed(MOVE_SWIM,normalSwimRate);
            Movement::PointsArray points;
            points.emplace_back(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ());
            for (auto const& point : WanderingIsle::ShuFarmHandoffPath)
                points.emplace_back(point.x,point.y,point.z);
            Movement::MoveSplineInit handoff(me);
            handoff.MovebyPath(points); handoff.SetWalk(false); handoff.SetVelocity(7.0f);
            uint32 duration=handoff.Launch();
            me->DespawnOrUnsummon(duration+200);
        }
        void SpellHit(Unit* caster, SpellInfo const* spell) OVERRIDE
        {
            if (spell->Id == 105881 && caster->GetGUID() == owner) DoAction(1);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            bool available = player && player->GetMapId() == 860 && player->IsAlive();
            auto action = WanderingIsle::ShuFollowState(available,
                available && player->GetQuestRewardStatus(29680), available && NeedsShuFollower(player), ending,
                available && followTarget==Target(player)->GetGUID() &&
                    me->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE);
            switch (action)
            {
                case WanderingIsle::ShuFollowAction::Despawn: me->DespawnOrUnsummon(); break;
                case WanderingIsle::ShuFollowAction::Handoff: DoAction(1); break;
                case WanderingIsle::ShuFollowAction::Follow: Follow(player); break;
                case WanderingIsle::ShuFollowAction::Keep: break;
            }
            if (available && !ending)
            {
                if (speedTimer>diff) speedTimer-=diff;
                else { speedTimer=250; MatchSpeed(player); }
            }
            if (inspectTimer > diff) inspectTimer -= diff;
            else
            {
                inspectTimer = 2000;
                if (available)
                    SF_LOG_DEBUG("scripts", "Shu follower state guid=%u owner=%u follow=%u visible=%u client=%u distance=%.3f at=%.3f,%.3f,%.3f",
                        me->GetGUIDLow(), player->GetGUIDLow(),
                        uint32(me->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE),
                        uint32(player->CanSeeOrDetect(me)), uint32(player->HaveAtClient(me)),
                        me->GetExactDist(player), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            }
        }
    };
public:
    ShuPoolFollower() : CreatureScript("npc_shu_pool_follower") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void SyncShuFollower(Player* player)
{
    bool needed = NeedsShuFollower(player), found = false;
    std::list<TempSummon*> followers;
    player->GetSummons(followers, 55213);
    for (TempSummon* follower : followers)
        if (follower->IsInWorld() && follower->IsAlive())
        {
            if (needed && !found) found = true;
            else if (player->GetMapId() == 860 && player->GetQuestRewardStatus(29680)) follower->AI()->DoAction(1);
            else follower->DespawnOrUnsummon();
        }
    if (needed && !found) player->CastSpell(player, 103538, true);
    if (!needed) player->RemoveAurasDueToSpell(103538);
}

Position const ShuRocks[] = {
    {1111.13f, 2850.21f, 94.6873f, 0.0f}, // 117033, front right
    {1100.83f, 2881.36f, 94.0386f, 0.0f}, // 117034, front left
    {1127.26f, 2859.80f, 97.2817f, 0.0f}, // 117035, back right
    {1120.16f, 2882.66f, 96.3450f, 0.0f}  // 117036, back left
};
// Observed water-level destinations of 116810, not offsets from Shu's rock.
Position const ShuSpouts[] = {
    {1125.6719f,2851.8403f,92.140175f,0}, {1100.0781f,2888.3645f,92.140175f,0},
    {1131.8560f,2852.7805f,92.140175f,0}, {1132.9115f,2864.3810f,92.140175f,0},
    {1123.6997f,2876.5754f,92.140175f,0}, {1118.2205f,2875.4270f,92.140175f,0},
    {1105.9202f,2853.4324f,92.140175f,0}, {1106.7430f,2879.5442f,92.140175f,0},
    {1113.2743f,2879.2317f,92.140175f,0}, {1109.5591f,2843.2551f,92.140175f,0},
    {1134.3733f,2858.6536f,92.140175f,0}, {1126.3577f,2881.0051f,92.140175f,0}
};

class ShuWaterGame : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), summons(creature) { }
        WanderingIsle::ShuCycle clock;
        SummonList summons;
        uint64 spout = 0;
        uint32 check = 0, facing = 0;
        bool running = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return !FinishedShuGame(player);
        }
        void Reset() OVERRIDE
        {
            clock.Reset(); summons.DespawnAll(); spout = 0;
            check = facing = 0; running = false;
            me->SetReactState(REACT_PASSIVE);
        }
        void JustSummoned(Creature* summon) OVERRIDE
        {
            if (summon->GetEntry() != 60488) return;
            summons.Summon(summon); spout = summon->GetGUID();
            summon->SetReactState(REACT_PASSIVE);
            summon->SetDisableGravity(true);
            summon->SetControlled(true, UNIT_STATE_ROOT);
            summon->CastSpell(summon, 116695, true);
            summon->DespawnOrUnsummon(7200);
            SF_LOG_DEBUG("scripts", "Shu water spout %u at %.3f %.3f %.3f", summon->GetGUIDLow(),
                summon->GetPositionX(), summon->GetPositionY(), summon->GetPositionZ());
        }
        void SpellHit(Unit*, SpellInfo const* spell) OVERRIDE
        {
            if (spell->Id == 128576) me->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check <= diff)
            {
                check = 2000;
                std::list<Player*> players;
                me->GetPlayerListInGrid(players, 60.0f);
                bool present = false;
                for (Player* player : players)
                    present |= WanderingIsle::ShuGameObserver(player->IsAlive(), FinishedShuGame(player));
                if (!present) { if (running) Reset(); return; }
                if (!running) { clock.Reset(); running = true; }
            }
            else check -= diff;
            if (!running) return;
            if (facing)
            {
                if (facing <= diff)
                {
                    facing = 0;
                    me->SetFacingTo(me->GetAngle(1117.3f, 2868.5f));
                }
                else facing -= diff;
            }
            clock.Advance(diff);
            WanderingIsle::ShuAction action;
            while (clock.Pop(action))
                switch (action)
                {
                    case WanderingIsle::ShuAction::Spout:
                        me->CastSpell(me, 116810, true);
                        break;
                    case WanderingIsle::ShuAction::Cast:
                        me->CastSpell(me, 117063, true);
                        break;
                    case WanderingIsle::ShuAction::Burst:
                        if (Creature* bunny = me->GetMap()->GetCreature(spout))
                        {
                            bunny->RemoveAurasDueToSpell(116695);
                            bunny->CastSpell(bunny, 117057, true);
                            // Native area knock-up and delayed 117054 credit.
                            bunny->CastSpell(bunny, 116696, true);
                        }
                        break;
                    case WanderingIsle::ShuAction::Jump:
                    {
                        uint32 rock = urand(0, 3), duration = 0;
                        me->CastSpell(me, 117033 + rock, true);
                        if (!me->IsWithinDist3d(&ShuRocks[rock], 0.5f))
                        {
                            Movement::MoveSplineInit jump(me);
                            jump.MoveTo(ShuRocks[rock].GetPositionX(), ShuRocks[rock].GetPositionY(), ShuRocks[rock].GetPositionZ(), false);
                            jump.SetVelocity(12.0f); jump.SetParabolic(5.0f, 0.0f);
                            duration = jump.Launch(); facing = duration;
                        }
                        clock.JumpDuration(duration);
                        break;
                    }
                }
        }
    };
public:
    ShuWaterGame() : CreatureScript("npc_shu_water_game") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class ShuWaterSpout : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return !FinishedShuGame(player);
        }
    };
public:
    ShuWaterSpout() : CreatureScript("npc_shu_water_spout") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class ShuWaterDestination : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script)
        void SetDestination(SpellEffIndex)
        {
            if (GetCaster()->GetMapId() != 860 || GetCaster()->GetEntry() != 65493) return;
            if (WorldLocation* effect = GetHitDest())
            {
                Position const& p = ShuSpouts[urand(0, 11)];
                WorldLocation destination = *effect;
                WanderingIsle::SetShuWaterTarget(*effect, destination,
                    p.GetPositionX(), p.GetPositionY(), p.GetPositionZ());
                SetExplTargetDest(destination);
            }
        }
        void Register() OVERRIDE
        {
            OnEffectLaunch += SpellEffectFn(Script::SetDestination, EFFECT_0, SPELL_EFFECT_SUMMON);
        }
    };
public:
    ShuWaterDestination() : SpellScriptLoader("spell_shu_water_destination") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class ShuSpoutBurst : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script)
        void Filter(std::list<WorldObject*>& targets)
        {
            targets.remove_if([](WorldObject* object)
            {
                Player* player = object->ToPlayer();
                return !player || !WanderingIsle::ShuParticipant(player->IsAlive(),
                    player->GetQuestStatus(29679) == QUEST_STATUS_INCOMPLETE);
            });
        }
        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, EFFECT_1, TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };
public:
    ShuSpoutBurst() : SpellScriptLoader("spell_shu_spout_burst") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class ShuLaughTarget : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script)
        void Select(WorldObject*& target)
        {
            target = GetCaster()->FindNearestCreature(65493, 60.0f, true);
        }
        void Register() OVERRIDE
        {
            OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::Select, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
        }
    };
public:
    ShuLaughTarget() : SpellScriptLoader("spell_shu_laugh_target") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

WanderingIsle::PoolStoryProgress StoryProgress(Player const* player)
{
    auto started = [player](uint32 quest)
    {
        return player->GetQuestStatus(quest) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(quest);
    };
    return {player->GetQuestStatus(29678) != QUEST_STATUS_NONE,
        player->GetQuestObjectiveCounter(251734) != 0,
        player->GetQuestStatus(29678) == QUEST_STATUS_COMPLETE,
        player->GetQuestRewardStatus(29678), started(29679), started(29680)};
}

class SingingPoolActor : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetMapId() != 860) return true;
            Position const& home = me->GetHomePosition();
            return WanderingIsle::PoolActorVisible(WanderingIsle::PoolActorLocation(
                me->GetEntry(), home.GetPositionX(), home.GetPositionY()), StoryProgress(player));
        }
    };
public:
    SingingPoolActor() : CreatureScript("npc_singing_pool_story_actor") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class SingingPoolStoryPlayers : public PlayerScript
{
    struct State { uint32 timer = 0; bool known = false, reflection = false, gameFinished = false, farmShu = false; };
    std::unordered_map<uint64, State> states;
    void Sync(Player* player)
    {
        SyncShuFollower(player);
        if (player->GetMapId() != 860) return;
        if (player->GetQuestStatus(29679) == QUEST_STATUS_COMPLETE && !player->HasAura(128588))
            if (Creature* aysa = player->FindNearestCreature(54975, 60.0f, true))
            {
                player->CastSpell(player, 128588, true);
                aysa->AI()->Talk(0, player);
            }
        if (player->IsAlive() && player->GetQuestStatus(29678) == QUEST_STATUS_INCOMPLETE &&
            !player->GetQuestObjectiveCounter(251733))
            if (AreaTriggerEntry const* trigger = sAreaTriggerStore.LookupEntry(7783))
            {
                WanderingIsle::PoolVolume volume{trigger->x, trigger->y, trigger->z, trigger->radius,
                    trigger->box_x, trigger->box_y, trigger->box_z, trigger->box_orientation};
                if (volume.Contains(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()))
                    player->CastSpell(player, 108590, true);
            }
        State& state = states[player->GetGUID()];
        bool reflection = WanderingIsle::AtReflectionStage(StoryProgress(player));
        bool gameFinished = FinishedShuGame(player);
        bool farmShu=WanderingIsle::ShuFarmVisible(player->GetQuestRewardStatus(29680),HasPoolShu(player));
        if (!state.known || state.reflection != reflection || state.gameFinished != gameFinished || state.farmShu != farmShu)
        {
            state.known = true; state.reflection = reflection; state.gameFinished = gameFinished;
            state.farmShu=farmShu;
            player->UpdateObjectVisibility();
        }
    }
public:
    SingingPoolStoryPlayers() : PlayerScript("player_singing_pool_story") { }
    void OnLogin(Player* player, bool) OVERRIDE { Sync(player); }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnMapChanged(Player* player) OVERRIDE { Sync(player); }
    void OnQuestAdd(Player* player, Quest const*) OVERRIDE { Sync(player); }
    void OnQuestReward(Player* player, Quest const*, Object*) OVERRIDE { Sync(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        State& state = states[player->GetGUID()];
        if (state.timer > diff) { state.timer -= diff; return; }
        state.timer = 250;
        Sync(player);
    }
};

uint32 DesiredCurse(Player const* player)
{
    if (!WanderingIsle::CanUsePoolCurse(player->GetMapId() == 860,
        player->IsAlive(), player->GetVehicle() != nullptr, player->IsFlying())) return 0;

    // These client volumes follow the shallow water surface, including their
    // vertical limits. IsInWater() requires swimming in this core and misses
    // wading; using it would leave this pool's ankle-deep water unimplemented.
    WanderingIsle::PoolRegion regions[sizeof(WanderingIsle::SingingPoolBindings)/sizeof(WanderingIsle::PoolCurseBinding)];
    std::size_t count = 0;
    for (auto const& pool : WanderingIsle::SingingPoolBindings)
        if (AreaTriggerEntry const* trigger = sAreaTriggerStore.LookupEntry(pool.trigger))
        {
            WanderingIsle::PoolVolume volume{trigger->x,trigger->y,trigger->z,trigger->radius,
                trigger->box_x,trigger->box_y,trigger->box_z,trigger->box_orientation};
            regions[count++] = {volume, pool.spell};
        }
    return WanderingIsle::CurseAt(regions, count, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
}

void SyncCurse(Player* player)
{
    uint32 desired = DesiredCurse(player);
    for (uint32 spell : WanderingIsle::SingingPoolSpells)
        if (spell != desired) player->RemoveAurasDueToSpell(spell);
    // Repeated enter/leave notifications must not toggle a valid curse off.
    // The native spell supplies its own transformation and speed modifiers.
    if (desired && !player->HasAura(desired)) player->CastSpell(player, desired, true);
}

class SingingPoolTrigger : public AreaTriggerScript
{
public:
    SingingPoolTrigger() : AreaTriggerScript("at_wandering_isle_pool_curse") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const*) OVERRIDE
    {
        SyncCurse(player);
        return true;
    }
};

class SingingPoolPlayers : public PlayerScript
{
    std::unordered_map<uint64, uint32> timers;
public:
    SingingPoolPlayers() : PlayerScript("player_wandering_isle_pool_curses") { }
    void OnLogin(Player* player, bool) OVERRIDE { SyncCurse(player); }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnMapChanged(Player* player) OVERRIDE { SyncCurse(player); }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { SyncCurse(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 250;
        SyncCurse(player); // Also recovers a login already standing in a pool.
    }
};
}


void AddSC_singing_pool_curses()
{
    WanderingIsleShared::Carts::AddSC_wandering_isle_carts();
    new ShuWaterGame();
    new ShuWaterSpout();
    new ShuPoolFollower();
    new ShuWaterDestination();
    new ShuSpoutBurst();
    new ShuLaughTarget();
    new SingingPoolActor();
    new SingingPoolStoryPlayers();
    new SingingPoolTrigger();
    new SingingPoolPlayers();
}
}
}

// Wugou
namespace WanderingIsleEast
{
namespace Wugou
{
using WanderingIsle::SummonerGuid;
using WanderingIsle::FindPersonalActor;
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
        if (me->GetEntry()==FarmWugou) return !FindPersonalActor(player,PersonalWugou);
        bool poolFollower = FindPersonalActor(player,55213) != nullptr;
        return WanderingIsle::ShuFarmVisible(player->GetQuestRewardStatus(29680),poolFollower) && !FindPersonalActor(player,PersonalShu);
    }
};

class FarmShuScript : public CreatureScript
{
public:
    FarmShuScript() : CreatureScript("npc_shu_dailo") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new FarmAI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE && player->IsAlive() && !FindPersonalActor(player,PersonalShu))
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
            player->CanSeeOrDetect(creature),creature->IsWithinDistInMap(player,INTERACTION_DISTANCE),FindPersonalActor(player,PersonalShu)!=nullptr)) return true;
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
        return WanderingIsle::WugouOwns(SummonerGuid(me),player->GetGUID());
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
            if (Player* player = ObjectAccessor::GetPlayer(*me,SummonerGuid(me))) MatchFollow(player);
        }
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        Player* player = ObjectAccessor::GetPlayer(*me,SummonerGuid(me));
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
        Creature* earth = FindPersonalActor(player,PersonalWugou);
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
            Player* player = ObjectAccessor::GetPlayer(*GetCaster(),SummonerGuid(GetCaster()->ToCreature()));
            if (player && player->GetQuestStatus(WakeQuest)==QUEST_STATUS_INCOMPLETE)
                if (Creature* earth = FindPersonalActor(player,PersonalWugou))
                    if (GetCaster()->IsWithinDistInMap(earth,14.0f)) target = earth;
        }
        void Hit()
        {
            Creature* caster = GetCaster()->ToCreature();
            Creature* earth = GetHitCreature();
            if (caster && earth && earth->GetEntry()==PersonalWugou && WanderingIsle::WugouOwns(SummonerGuid(caster),SummonerGuid(earth))) caster->AI()->SetData(SplashHit,1);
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
            if (FindPersonalActor(player,PersonalShu) || FindPersonalActor(player,PersonalWugou)) EndPair(player);
            states.erase(player->GetGUID()); return;
        }
        State& state = states[player->GetGUID()];
        if (state.timer>diff) { state.timer-=diff; return; }
        state.timer = 1000;
        uint8 actors = (FindPersonalActor(player,PersonalShu) ? 1 : 0) | (FindPersonalActor(player,PersonalWugou) ? 2 : 0);
        if (!NeedsPair(player)) { if (actors) EndPair(player); }
        else if (actors!=3)
        {
            state.timer = 5000;
            EndPair(player);
            player->CastSpell(player,104017,true);
        }
        actors = (FindPersonalActor(player,PersonalShu) ? 1 : 0) | (FindPersonalActor(player,PersonalWugou) ? 2 : 0);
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
}
}
