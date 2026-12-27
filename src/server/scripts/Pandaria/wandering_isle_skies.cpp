/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "AreaTrigger.h"
#include "Chat.h"
#include "WorldSession.h"
#include "Containers.h"
#include "Log.h"
#include "SkiesCombatRules.h"
#include <unordered_map>
#include <set>

namespace
{
using WanderingIsle::SkiesPhase;
Position const LandingPoint={723.163f,4163.8f,204.999f};
Position const Flight[]={{704.30035f,4195.2725f,215.21266f},{688.19617f,4186.408f,214.86598f},
    {682.38196f,4176.079f,214.51819f},{682.0573f,4157.6797f,214.09117f},{691.184f,4145.19f,214.6194f},
    {709.0799f,4137.2173f,216.30153f},{734.2969f,4134.318f,220.84547f},{750.4809f,4142.905f,222.94606f},
    {760.1233f,4158.6597f,223.89026f},{752.1667f,4179.3037f,222.46095f},{736.6215f,4189.5806f,220.0907f},
    {720.88715f,4193.512f,216.79323f}};
Position const DafengWaiting={684.40625f,4193.849f,211.63069f};
Position const DafengFlight[]={{546.7448f,4318.28f,213.003f},{552.7552f,4312.8604f,213.003f},
    {567.0f,4299.0312f,213.003f},{579.7708f,4287.2256f,213.003f},{590.7535f,4277.3223f,211.5544f},
    {602.7708f,4266.646f,209.85478f},{623.2465f,4247.8228f,207.77032f},{637.06946f,4235.155f,207.77032f},
    {646.76044f,4226.1406f,207.77032f},{653.6719f,4218.6665f,211.10626f},{666.00696f,4207.713f,215.08003f},
    {675.1441f,4200.5415f,214.7161f},{684.40625f,4193.849f,211.63069f}};
bool Active(Player const* player) { return player->GetQuestStatus(29786)==QUEST_STATUS_INCOMPLETE; }
bool MasterNeeded(Player const* player)
{
    return player->GetQuestStatus(29786)==QUEST_STATUS_COMPLETE ||
        (player->GetQuestRewardStatus(29786) && player->GetQuestStatus(29787)==QUEST_STATUS_NONE && !player->GetQuestRewardStatus(29787));
}
Creature* OwnActor(Player const* player,uint32 entry)
{
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry()==entry && summon->IsInWorld() && summon->IsAlive()) return summon;
    return nullptr;
}
Player* Owner(Creature* actor)
{
    TempSummon* summon=actor->ToTempSummon();
    return summon ? ObjectAccessor::GetPlayer(*actor,summon->GetSummonerGUID()) : nullptr;
}
bool OwnerSees(Creature* actor,Player const* player)
{
    TempSummon* summon=actor->ToTempSummon();return summon && summon->GetSummonerGUID()==player->GetGUID();
}
Creature* Boss(WorldObject* actor) { return actor->FindNearestCreature(55786,120.0f); }
SkiesPhase Phase(Creature* boss) { return boss ? SkiesPhase(boss->AI()->GetData(1)) : SkiesPhase::Defeated; }
void Say(Creature* actor,Player* player,char const* text)
{
    WorldPacket packet;ChatHandler::BuildChatPacket(packet,ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,actor,player,text);player->SendDirectMessage(&packet);
}

class ZhaoRen : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        SkiesPhase phase=SkiesPhase::Idle;
        uint32 lightning=5000,groundTimer=0,absent=0,landings=0,check=0,hits=0,praise=0;
        bool swept=false,circling=false;
        std::set<uint64> contributors;
        uint32 GetData(uint32) const OVERRIDE { return uint32(phase); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Active(player); }
        void AttackStart(Unit*) OVERRIDE { }
        void EnterEvadeMode() OVERRIDE { Reset(); }
        void Reset() OVERRIDE
        {
            phase=SkiesPhase::Idle;contributors.clear();landings=0;hits=0;praise=0;absent=0;check=0;
            lightning=5000;groundTimer=0;swept=false;circling=false;
            me->InterruptNonMeleeSpells(true);me->CombatStop(true);me->DeleteThreatList();me->StopMoving();
            me->RemoveAllDynObjects();me->RemoveAurasDueToSpell(125992);me->SetFullHealth();
            me->SetReactState(REACT_PASSIVE);me->SetCanFly(true);me->SetDisableGravity(true);
            me->SetFloatValue(UNIT_FIELD_COMBAT_REACH,11.0f);me->SetFloatValue(UNIT_FIELD_BOUNDING_RADIUS,0.6f);
            me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();me->setActive(false);
            if (me->IsInWorld()) me->NearTeleportTo(713.9167f,4168.126f,213.84604f,me->GetOrientation());
            std::list<Creature*> launchers;GetCreatureListWithEntryInGrid(launchers,me,64507,100.0f);
            for (Creature* launcher : launchers) launcher->AI()->Reset();
        }
        void Fly()
        {
            phase=SkiesPhase::Flying;lightning=5000;circling=false;
            me->SetCanFly(true);me->SetDisableGravity(true);me->SetReactState(REACT_PASSIVE);
            Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
            for (Position const& p : Flight) init.Path().push_back(G3D::Vector3(p.GetPositionX(),p.GetPositionY(),p.GetPositionZ()));
            // Enter the ring once; do not make the centre/landing position a
            // recurring cyclic waypoint (this core has no Enter_Cycle flag).
            init.SetFly();init.SetSmooth();init.SetWalk(false);init.SetDuration(landings ? 24000 : 25878);
            if (init.Launch()>0) SF_LOG_INFO("scripts", "Battle for the Skies: Zhao-Ren started the aerial route.");
        }
        void Circle()
        {
            circling=true;Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
            for (uint32 i=0;i<11;++i) init.Path().push_back(G3D::Vector3(Flight[i].GetPositionX(),Flight[i].GetPositionY(),Flight[i].GetPositionZ()));
            init.SetFly();init.SetSmooth();init.SetCyclic();init.SetWalk(false);init.SetDuration(24000);init.Launch();
        }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            Player* player=attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            bool helper=attacker && (attacker->GetEntry()==64505 || attacker->GetEntry()==64506);
            if (phase==SkiesPhase::Defeated || (!helper && (!player || !Active(player) || !player->IsAlive() || !player->CanSeeOrDetect(me)))) { damage=0;return; }
            if (helper && phase!=SkiesPhase::Ground) { damage=0;return; }
            if (player) contributors.insert(player->GetGUID());
            if (phase==SkiesPhase::Idle) { me->setActive(true);Fly(); }
        }
        void SpellHit(Unit* caster,SpellInfo const* spell) OVERRIDE
        {
            if (spell->Id!=104855) return;
            SF_LOG_INFO("scripts", "Battle for the Skies: firework hit Zhao-Ren from entry %u (player=%u), health %u/%u.",
                caster ? caster->GetEntry() : 0,caster && caster->ToPlayer() ? 1u : 0u,me->GetHealth(),me->GetMaxHealth());
            if (++hits==3) praise=1500;
        }
        void Praise(char const* text)
        {
            if (Creature* aysa=me->FindNearestCreature(64506,100.0f))
                for (uint64 guid : contributors)
                    if (Player* player=ObjectAccessor::GetPlayer(*me,guid))
                        if (Active(player) && player->IsAlive() && me->IsWithinDistInMap(player,100.0f)) Say(aysa,player,text);
        }
        void Ground()
        {
            phase=SkiesPhase::Ground;++landings;swept=false;groundTimer=WanderingIsle::SkiesStunTime;
            me->CastSpell(me,125992,true);Praise(landings==1 ? "You've done it!  Now quickly, lets attack it while it's grounded." : "It's down!  Let's finish it off.");
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (phase==SkiesPhase::Defeated) return;
            if (check>diff) check-=diff;
            else
            {
                check=1000;std::list<Player*> players;GetPlayerListInGrid(players,me,100.0f);
                bool present=false;for (Player* player : players) if (Active(player) && player->IsAlive() && player->CanSeeOrDetect(me)) present=true;
                if (WanderingIsle::SkiesShouldStart(phase,present)) { me->setActive(true);Fly(); }
                if (present) absent=0;else absent+=1000;
                if (absent>=30000) { Reset();return; }
            }
            if (phase==SkiesPhase::Idle) return;
            if (phase==SkiesPhase::Flying && !circling && me->movespline->Finalized()) Circle();
            if (praise)
            {
                if (praise>diff) praise-=diff;else { praise=0;Praise("That's the way to do it!"); }
            }
            if (phase==SkiesPhase::Flying && WanderingIsle::SkiesLandingDue(me->GetHealth(),me->GetMaxHealth(),landings))
            {
                phase=SkiesPhase::Landing;me->StopMoving();
                Movement::MoveSplineInit init(me);init.MoveTo(LandingPoint.GetPositionX(),LandingPoint.GetPositionY(),LandingPoint.GetPositionZ(),false);
                init.SetFly();init.SetVelocity(10.0f);init.Launch();return;
            }
            if (phase==SkiesPhase::Landing && me->movespline->Finalized()) { Ground();return; }
            if (phase==SkiesPhase::Ground)
            {
                if (groundTimer>diff) { groundTimer-=diff;return; } groundTimer=0;
                if (!swept)
                {
                    swept=true;me->RemoveAurasDueToSpell(125992);DoCastAOE(125990);
                    groundTimer=WanderingIsle::SkiesSweepTime+1000;return;
                }
                if (!me->HealthBelowPct(10)) { Fly();return; }
                groundTimer=10000;swept=false;
            }
            if (me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (lightning>diff) { lightning-=diff;return; } lightning=5000;
            std::list<Player*> players;GetPlayerListInGrid(players,me,80.0f);
            players.remove_if([this](Player* p){ return !Active(p) || !p->IsAlive() || !p->CanSeeOrDetect(me); });
            if (!players.empty())
            {
                Skyfire::Containers::RandomResizeList(players,1);
                Player* target=players.front();me->CastSpell(target->GetPositionX(),target->GetPositionY(),target->GetPositionZ(),126006,false);
            }
        }
        void JustDied(Unit*) OVERRIDE
        {
            phase=SkiesPhase::Defeated;me->InterruptNonMeleeSpells(true);me->RemoveAllDynObjects();me->setActive(false);
            for (uint64 guid : contributors)
                if (Player* player=ObjectAccessor::GetPlayer(*me,guid))
                    if (WanderingIsle::SkiesCreditAllowed(Active(player),player->IsAlive(),player->CanSeeOrDetect(me),me->IsWithinDistInMap(player,100.0f),true))
                    {
                        player->KilledMonsterCredit(55786);me->CastSpell(player,128808,true);
                        player->SetPhased(524,false,false);player->GetSession()->SendSetPhaseShift(player->GetPhases(),player->GetTerrainSwaps(),player->GetWorldMapSwaps());player->UpdateObjectVisibility();
                    }
            me->StopMoving();me->SetCanFly(false);me->SetDisableGravity(false);
        }
    };
public:
    ZhaoRen() : CreatureScript("boss_skies_zhao_ren") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class Launcher : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 pending=0;uint32 shot=0,visual=0;bool locked=false,departed=false;
        void Reset() OVERRIDE
        {
            pending=0;shot=visual=0;locked=departed=false;me->SetReactState(REACT_PASSIVE);
            me->RemoveAurasDueToSpell(125964);me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_NOT_SELECTABLE);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
        }
        bool Allowed(Player* player,Creature* boss,bool ready)
        {
            return player && boss && WanderingIsle::SkiesLauncherAllowed(Active(player),player->IsAlive(),player->CanSeeOrDetect(boss),
                me->IsWithinDistInMap(player,8.0f),ready,
                me->GetExactDist2d(boss)<=25.0f && player->GetDistance(boss)<20.0f,Phase(boss));
        }
        void SpellHit(Unit* caster,SpellInfo const* spell) OVERRIDE
        {
            if (spell->Id!=125961) return;
            Player* player=caster ? caster->ToPlayer() : nullptr;Creature* boss=Boss(me);
            if (!Allowed(player,boss,!locked && !pending)) return;
            pending=player->GetGUID();shot=400;me->CastSpell(player,125970,true);
        }
        void OnSpellClick(Unit* unit,bool& result) OVERRIDE
        {
            Player* player=unit ? unit->ToPlayer() : nullptr;
            result=player && (pending==player->GetGUID() || Allowed(player,Boss(me),!locked && !pending));
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Creature* boss=Boss(me);
            if (pending)
            {
                if (shot>diff) shot-=diff;
                else
                {
                    Player* player=ObjectAccessor::GetPlayer(*me,pending);pending=0;shot=0;
                    if (Allowed(player,boss,!locked))
                    {
                        player->CastSpell(me,125969,true);player->CastSpell(boss,104855,true);
                        locked=true;departed=false;visual=400;me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_NOT_SELECTABLE);
                    }
                }
            }
            if (visual)
            {
                if (visual>diff) visual-=diff;else { visual=0;me->CastSpell(me,125964,true); }
            }
            if (!locked) return;
            if (!boss || Phase(boss)==SkiesPhase::Idle || Phase(boss)==SkiesPhase::Defeated) { Reset();return; }
            if (me->GetDistance2d(boss)>32.0f) departed=true;
            if (!visual && ((!me->HasAura(125964)) || (departed && me->GetDistance2d(boss)<=25.0f && Phase(boss)==SkiesPhase::Flying))) Reset();
        }
    };
public:
    Launcher() : CreatureScript("npc_skies_launcher") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class LauncherResponse : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Suppress(SpellEffIndex index) { PreventHitDefaultEffect(index); }
        void Register() OVERRIDE
        {
            OnEffectLaunch+=SpellEffectFn(Script::Suppress,EFFECT_0,SpellEffects(160));
            OnEffectLaunchTarget+=SpellEffectFn(Script::Suppress,EFFECT_0,SpellEffects(160));
        }
    };
public:
    LauncherResponse() : SpellScriptLoader("spell_skies_launcher_response") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};
class Firework : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Suppress(SpellEffIndex index) { PreventHitDefaultEffect(index); }
        void Register() OVERRIDE
        {
            OnEffectLaunch+=SpellEffectFn(Script::Suppress,EFFECT_1,SPELL_EFFECT_TRIGGER_SPELL);
            OnEffectLaunchTarget+=SpellEffectFn(Script::Suppress,EFFECT_1,SPELL_EFFECT_TRIGGER_SPELL);
        }
    };
public:
    Firework() : SpellScriptLoader("spell_skies_firework") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};
class PoolGuard : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Creature* caster=GetCaster()->ToCreature();
            return caster && caster->GetEntry()==55786 && caster->IsAlive() && Phase(caster)!=SkiesPhase::Idle && Phase(caster)!=SkiesPhase::Defeated ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_DONT_REPORT;
        }
        void Register() OVERRIDE { OnCheckCast+=SpellCheckCastFn(Script::Check); }
    };
public:
    PoolGuard() : SpellScriptLoader("spell_skies_pool_guard") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class Helper : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check=0,jab=2000,kick=5000,heal=8000;
        bool helping=false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Active(player); }
        void Reset() OVERRIDE { check=0;jab=2000;kick=5000;heal=8000;helping=false;me->SetReactState(REACT_PASSIVE); }
        void EnterEvadeMode() OVERRIDE { me->CombatStop(true);me->DeleteThreatList(); }
        void DamageTaken(Unit*,uint32& damage) OVERRIDE { if (damage>=me->GetHealth()) damage=me->GetHealth()-1; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Creature* boss=Boss(me);SkiesPhase phase=Phase(boss);
            if (phase!=SkiesPhase::Ground)
            {
                if (helping)
                {
                    helping=false;me->CombatStop(true);me->DeleteThreatList();me->GetMotionMaster()->MoveTargetedHome();me->SetFullHealth();
                }
                if (phase==SkiesPhase::Idle || phase==SkiesPhase::Defeated) me->RemoveAreaTrigger(128643);
                return;
            }
            if (!helping) { helping=true;me->GetMotionMaster()->Clear();ScriptedAI::AttackStart(boss); }
            if (me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (me->GetEntry()==64505)
            {
                if (heal>diff) heal-=diff;
                else
                {
                    heal=12500;std::list<Player*> players;GetPlayerListInGrid(players,me,65.0f);
                    players.remove_if([](Player* player){ return !Active(player) || !player->IsAlive(); });
                    if (!players.empty())
                    {
                        players.sort([](Player* a,Player* b){ return a->GetHealthPct()<b->GetHealthPct(); });
                        Player* player=players.front();me->CastSpell(player->GetPositionX(),player->GetPositionY(),player->GetPositionZ(),128643,false);return;
                    }
                }
            }
            if (kick>diff) kick-=diff;else { kick=6000;DoCast(boss,128631);return; }
            if (jab>diff) jab-=diff;else { jab=3500;DoCast(boss,128630); }
            DoMeleeAttackIfReady();
        }
    };
public:
    Helper() : CreatureScript("npc_skies_helper") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class HealingSphere : public IAreaTriggerOnce
{
    bool CheckTriggering(WorldObject* object) OVERRIDE
    {
        Player* player=object->ToPlayer();return player && Active(player) && player->IsAlive() && player->HealthBelowPct(100) && GetCaster()->IsValidAssistTarget(player);
    }
    void OnTrigger(WorldObject* object) OVERRIDE { GetCaster()->CastSpell(object->ToUnit(),128641,true); }
};
class StoryActor : public CreatureScript
{
    bool corpse;
    struct AI : ScriptedAI
    {
        AI(Creature* creature,bool dead) : ScriptedAI(creature),corpse(dead) { }
        bool corpse;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return corpse ? (player->GetQuestStatus(29786)==QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29786)) :
                player->GetQuestStatus(29786)==QUEST_STATUS_NONE && !player->GetQuestRewardStatus(29786);
        }
    };
public:
    StoryActor(char const* name,bool dead) : CreatureScript(name),corpse(dead) { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature,corpse); }
};
class Buddy : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 depart=0;
        bool leaving=false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return OwnerSees(me,player); }
        void EnterEvadeMode() OVERRIDE
        {
            me->CombatStop(true);me->DeleteThreatList();
            if (me->GetEntry()==64532) return; // Keep his scripted flight or waiting position.
            if (Player* player=Owner(me)) me->GetMotionMaster()->MoveFollow(player,3.0f,PET_FOLLOW_ANGLE);
        }
        void IsSummonedBy(Unit*) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            if (me->GetEntry()!=64532) { EnterEvadeMode();return; }
            me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->SetCanFly(true);me->SetDisableGravity(true);
            Player* player=Owner(me);
            if (player && player->GetDistance(543.5643f,4320.9844f,212.40544f)<35.0f)
            {
                me->NearTeleportTo(543.5643f,4320.9844f,212.40544f,me->GetOrientation());depart=5750;
            }
            else
            {
                me->NearTeleportTo(DafengWaiting.GetPositionX(),DafengWaiting.GetPositionY(),DafengWaiting.GetPositionZ(),me->GetOrientation());
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player=Owner(me);
            if (!player || !player->IsAlive() || player->GetMapId()!=860 || (!Active(player) && !MasterNeeded(player)) ||
                (me->GetEntry()==64543 && player->GetDistance(723.163f,4163.8f,196.4f)<80.0f)) { me->DespawnOrUnsummon();return; }
            if (me->GetEntry()!=64532) return;
            if (depart)
            {
                if (depart>diff) { depart-=diff;return; } depart=0;
                Movement::MoveSplineInit init(me);
                init.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
                if (leaving) init.Path().push_back(G3D::Vector3(709.238f,4177.15f,198.79562f));
                else for (Position const& p : DafengFlight) init.Path().push_back(G3D::Vector3(p.GetPositionX(),p.GetPositionY(),p.GetPositionZ()));
                init.SetFly();init.SetSmooth();init.SetWalk(false);init.SetDuration(leaving ? 4071 : 26617);init.Launch();
            }
            if (me->movespline->Finalized())
            {
                if (MasterNeeded(player) && !leaving) { leaving=true;depart=1500; }
            }
        }
    };
public:
    Buddy() : CreatureScript("npc_skies_buddy") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class Master : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return OwnerSees(me,player) && MasterNeeded(player); }
        void EnterEvadeMode() OVERRIDE
        {
            me->CombatStop(true);me->DeleteThreatList();me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
        }
        void IsSummonedBy(Unit*) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->SetFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_QUESTGIVER);
            me->NearTeleportTo(753.1422f,4168.813f,201.7885f,3.4f);
        }
        void UpdateAI(uint32) OVERRIDE
        {
            Player* player=Owner(me);if (!player || player->GetMapId()!=860 || !MasterNeeded(player)) me->DespawnOrUnsummon();
        }
    };
public:
    Master() : CreatureScript("npc_skies_master") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnQuestAccept(Player* player,Creature* creature,Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==29787)
            if (Creature* escort=player->SummonCreature(56159,creature->GetPositionX(),creature->GetPositionY(),creature->GetPositionZ(),creature->GetOrientation(),TempSummonType::TEMPSUMMON_TIMED_DESPAWN,300000))
                escort->GetMotionMaster()->MovePoint(0,escort->GetPositionX(),escort->GetPositionY(),escort->GetPositionZ());
        return true;
    }
};
class SkiesPlayer : public PlayerScript
{
    std::unordered_map<uint64,uint32> timers;
public:
    SkiesPlayer() : PlayerScript("player_battle_for_the_skies") { }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnUpdate(Player* player,uint32 diff) OVERRIDE
    {
        if (player->GetMapId()!=860 && timers.find(player->GetGUID())==timers.end()) return;
        uint32& timer=timers[player->GetGUID()];if (timer>diff) { timer-=diff;return; } timer=500;
        bool active=player->GetMapId()==860 && Active(player);
        if (player->SetPhased(524,false,active))
        {
            player->GetSession()->SendSetPhaseShift(player->GetPhases(),player->GetTerrainSwaps(),player->GetWorldMapSwaps());player->UpdateObjectVisibility();
        }
        if (player->GetMapId()!=860) { timers.erase(player->GetGUID());return; }
        if (!player->IsAlive()) return;
        if (active)
        {
            if (player->GetDistance(543.946f,4317.3135f,212.405f)<25.0f && !OwnActor(player,64543)) player->CastSpell(player,126059,true);
            if (!OwnActor(player,64532)) player->CastSpell(player,126043,true);
        }
        else if (MasterNeeded(player) && player->GetDistance(723.163f,4163.8f,196.4f)<120.0f && !OwnActor(player,64530))
        {
            player->CastSpell(player,126040,true);player->UpdateObjectVisibility();
        }
    }
};
}
bool HasBattleMaster(Player const* player) { return OwnActor(player,64530)!=nullptr; }
void AddSC_battle_for_the_skies()
{
    new ZhaoRen();new Launcher();new LauncherResponse();new Firework();new PoolGuard();new Helper();
    new atrigger_script<HealingSphere>("sat_skies_healing_sphere");
    new StoryActor("npc_skies_corpse",true);new StoryActor("npc_skies_ambient",false);new Buddy();new Master();new SkiesPlayer();
}
