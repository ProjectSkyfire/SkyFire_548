/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "AreaTrigger.h"
#include "Chat.h"
#include "Containers.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Log.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SmartAI.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Timer.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "zone_wandering_isle.h"
#include "zone_wandering_isle_west.h"
#include <cmath>
#include <set>
#include <unordered_map>
#include <vector>

// Fireworks
namespace WanderingIsleWest
{
namespace Fireworks
{
namespace
{
bool HubActive(Player const* player)
{
    for (uint32 quest : {29779u,29780u,29781u})
        if (player->GetQuestStatus(quest)==QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(quest)==QUEST_STATUS_COMPLETE) return true;
    return false;
}
Player* GuardianOwner(Creature* creature)
{
    TempSummon* summon=creature->ToTempSummon();
    return summon ? ObjectAccessor::GetPlayer(*creature,summon->GetSummonerGUID()) : nullptr;
}
Creature* OwnJi(Player const* player)
{
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->IsInWorld() && summon->IsAlive() &&
            summon->GetUInt32Value(UNIT_FIELD_CREATED_BY_SPELL)==105306) return summon;
    return nullptr;
}
void SayOwner(Creature* actor,Player* player,char const* text)
{
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet,ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,actor,player,text);
    player->SendDirectMessage(&packet);
}

class HozenCombat : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), summons(creature) { }
        SummonList summons;
        uint32 ability=0,shot=0;
        void Reset() OVERRIDE
        {
            summons.DespawnAll();
            ability=me->GetEntry()==55634 ? 12000 : 7000;
            shot=2000;
            if (me->GetEntry()==55633) me->CastSpell(me,127932,true);
        }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        void JustDied(Unit*) OVERRIDE { summons.DespawnAll(); }
        void AttackStart(Unit* target) OVERRIDE
        {
            ScriptedAI::AttackStart(target);
            if (target && me->GetEntry()==55633) me->GetMotionMaster()->MoveChase(target,15.0f);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (me->GetEntry()==55633)
            {
                if (shot>diff) shot-=diff;
                else { shot=3000; DoCastVictim(127940); }
            }
            if (ability>diff) ability-=diff;
            else
            {
                ability=urand(12000,16000);
                switch (me->GetEntry())
                {
                    case 55632: case 57465: DoCast(me,128414); break;
                    case 55633: DoCast(me,109104); break;
                    case 57466: DoCastVictim(109098); break;
                    case 55634: me->SetFacingToObject(me->GetVictim());DoCastVictim(125609); break;
                }
            }
            DoMeleeAttackIfReady();
        }
    };
public:
    HozenCombat() : CreatureScript("npc_fe_feng_village_combat") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class FireworksVolley : public SpellScriptLoader
{
    class Aura : public AuraScript
    {
        PrepareAuraScript(Aura);
        void Tick(AuraEffect const*)
        {
            PreventDefaultAction();
            Unit* caster=GetTarget();
            if (Unit* victim=caster->GetVictim())
                if (victim->IsAlive() && caster->IsValidAttackTarget(victim) && caster->IsWithinLOSInMap(victim))
                    caster->CastSpell(victim,109103,true);
        }
        void Register() OVERRIDE
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(Aura::Tick,EFFECT_0,SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
public:
    FireworksVolley() : SpellScriptLoader("spell_fe_feng_fireworks_volley") { }
    AuraScript* GetAuraScript() const OVERRIDE { return new Aura(); }
};

class RukRocketVisual : public IAreaTrigger
{
    void OnInit() OVERRIDE
    {
        Unit* caster=GetCaster();
        if (!caster || !caster->isMoving()) return;
        Position start,end;
        caster->GetPosition(&start);end=start;
        end.m_positionX+=50.0f*std::cos(start.GetOrientation());
        end.m_positionY+=50.0f*std::sin(start.GetOrientation());
        caster->UpdateAllowedPositionZ(end.m_positionX,end.m_positionY,end.m_positionZ);
        // The visual gets the same straight flight as the contact actor.
        GetAreaTrigger()->InitSpline({start,end},int32(start.GetExactDist(&end)/8.0f*IN_MILLISECONDS));
    }
};

class RukRocket : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        WanderingIsle::RukRocketClock clock;
        void IsSummonedBy(Unit* boss) OVERRIDE
        {
            if (boss) me->SetFacingTo(boss->GetOrientation());
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->CastSpell(me,125613,true);
            me->DespawnOrUnsummon(8500);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            TempSummon* summon=me->ToTempSummon();
            Unit* boss=summon ? summon->GetSummoner() : nullptr;
            if (!boss || !boss->IsAlive()) { me->DespawnOrUnsummon(); return; }
            clock.Advance(diff);
            if (clock.Expired()) { me->DespawnOrUnsummon();return; }
            if (clock.Launch())
            {
                // The capture moves straight ahead at eight yards/second.
                float facing=me->GetOrientation();
                float x=me->GetPositionX()+50.0f*std::cos(facing),y=me->GetPositionY()+50.0f*std::sin(facing),z=me->GetPositionZ();
                me->UpdateAllowedPositionZ(x,y,z);
                Movement::MoveSplineInit init(me);init.MoveTo(x,y,z);init.SetWalk(false);init.SetVelocity(8.0f);init.Launch();
                // Recreate at launch so the client receives the flight spline.
                me->RemoveAurasDueToSpell(125613);me->CastSpell(me,125613,true);
            }
            if (clock.Moving())
            {
                std::list<Player*> players;GetPlayerListInGrid(players,me,1.5f);
                for (Player* player : players)
                    if (player->IsAlive() && me->IsValidAttackTarget(player) && me->IsWithinLOSInMap(player))
                    {
                        me->StopMoving();me->CastSpell(player,125612,true);me->CastSpell(me,125619,true);
                        me->DespawnOrUnsummon();return;
                    }
            }
            if (clock.Expired()) me->DespawnOrUnsummon();
        }
    };
public:
    RukRocket() : CreatureScript("npc_ruk_ruk_rocket") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class JiGuardian : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check=0,intro=1653,jab=2000,kick=5000,combo=15000,heal=8000,bossTime=0;
        uint64 bossGuid=0;
        bool ending=false,firstTaunt=false,secondTaunt=false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon=me->ToTempSummon();
            return summon && summon->GetSummonerGUID()==player->GetGUID();
        }
        void EnterEvadeMode() OVERRIDE
        {
            // Guardian initialization must retain the native guardian auras.
            me->CombatStop(true);me->DeleteThreatList();
            if (Player* player=GuardianOwner(me)) me->GetMotionMaster()->MoveFollow(player,2.0f,PET_FOLLOW_ANGLE);
        }
        void IsSummonedBy(Unit* unit) OVERRIDE
        {
            Player* player=unit ? unit->ToPlayer() : nullptr;
            if (!player || !HubActive(player) || player->GetMapId()!=860) { me->DespawnOrUnsummon();return; }
            me->SetOwnerGUID(player->GetGUID());
            // Retail keeps a 65558 summon GUID but exposes Ji's entry and model.
            me->SetEntry(56134);me->SetDisplayId(39637);
            me->SetReactState(REACT_DEFENSIVE);me->SetWalk(false);
            me->CastSpell(me,105305,true);me->CastSpell(me,99203,true);
            me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveFollow(player,2.0f,PET_FOLLOW_ANGLE);
            me->setActive(true);me->UpdateObjectVisibility();
        }
        void Assist(Unit* target)
        {
            Player* player=GuardianOwner(me);
            if (!player || !target || ending) return;
            if (!WanderingIsle::JiMayAssist(player->IsInCombat(),player->CanSeeOrDetect(target),
                me->IsValidAttackTarget(target),target->IsAlive(),target->GetCharmerOrOwnerPlayerOrPlayerItself()!=nullptr,target->GetEntry())) return;
            if (me->IsWithinDistInMap(target,40.0f) && me->IsWithinLOSInMap(target))
            {
                AttackStart(target);
                if (target->GetEntry()==55634 && !bossGuid)
                {
                    bossGuid=target->GetGUID();bossTime=0;firstTaunt=false;secondTaunt=false;
                    SayOwner(me,player,"Let's do this, monkeyface!");
                }
            }
        }
        void OwnerAttacked(Unit* target) OVERRIDE { Assist(target); }
        void OwnerAttackedBy(Unit* target) OVERRIDE { Assist(target); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player=GuardianOwner(me);
            if (!player || !WanderingIsle::JiNeeded(player->GetMapId()==860,player->IsAlive(),HubActive(player)))
            {
                if (player) player->RemoveAurasDueToSpell(105306);
                me->DespawnOrUnsummon();return;
            }
            if (ending) return;
            if (intro)
            {
                if (intro>diff) intro-=diff;
                else { intro=0;SayOwner(me,player,"Let's tackle this one together!"); }
            }
            if (bossGuid)
            {
                bossTime+=diff;
                if (Creature* boss=ObjectAccessor::GetCreature(*me,bossGuid))
                {
                    if (!boss->IsAlive()) { SayOwner(me,player,"And he's down for the count! Good going.");bossGuid=0; }
                    else
                    {
                        if (!firstTaunt && bossTime>=5632) { firstTaunt=true;SayOwner(me,player,"That all you've got?!"); }
                        if (!secondTaunt && bossTime>=15272) { secondTaunt=true;SayOwner(me,player,"This monkey's about to get slapped!"); }
                    }
                }
                else bossGuid=0;
            }
            if (check>diff) check-=diff;
            else
            {
                check=500;
                if (player->GetAreaId()!=5831)
                    if (Creature* dock=player->FindNearestCreature(55583,25.0f))
                    {
                        ending=true;SayOwner(me,player,"See you at the dock!");
                        player->RemoveAurasDueToSpell(105306);me->CombatStop(true);
                        me->GetMotionMaster()->MovePoint(1,dock->GetPositionX(),dock->GetPositionY(),dock->GetPositionZ());
                        me->DespawnOrUnsummon(5000);return;
                    }
                if (!me->GetVictim()) Assist(player->getAttackerForHelper());
            }
            if (Unit* target=me->GetVictim())
                if (!WanderingIsle::JiMayAssist(player->IsInCombat(),player->CanSeeOrDetect(target),
                    me->IsValidAttackTarget(target),target->IsAlive(),target->GetCharmerOrOwnerPlayerOrPlayerItself()!=nullptr,target->GetEntry()))
                { EnterEvadeMode();return; }
            if (!UpdateVictim()) return;
            if (me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (heal>diff) heal-=diff;
            else { heal=8000;if (player->HealthBelowPct(60)) DoCast(player,128641); }
            if (combo>diff) combo-=diff;
            else { combo=18000;DoCast(me,me->getAttackers().size()>=3 ? 128632 : 128635);return; }
            if (kick>diff) kick-=diff;
            else { kick=6000;DoCastVictim(128631);return; }
            if (jab>diff) jab-=diff;
            else { jab=2000;DoCastVictim(128630); }
            DoMeleeAttackIfReady();
        }
    };
public:
    JiGuardian() : CreatureScript("npc_ji_fe_feng_guardian") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class JiRecovery : public PlayerScript
{
    std::unordered_map<uint64,uint32> timers;
public:
    JiRecovery() : PlayerScript("player_ji_fe_feng_guardian") { }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnUpdate(Player* player,uint32 diff) OVERRIDE
    {
        if (player->GetMapId()!=860 || !player->IsAlive() || !HubActive(player))
        {
            if (Creature* guardian=OwnJi(player)) guardian->DespawnOrUnsummon();
            player->RemoveAurasDueToSpell(105306);timers.erase(player->GetGUID());return;
        }
        uint32& timer=timers[player->GetGUID()];
        if (timer>diff) { timer-=diff;return; }
        timer=1000;
        if (player->GetAreaId()==5831 && player->IsAlive() && HubActive(player) && !OwnJi(player))
        {
            timer=5000;player->RemoveAurasDueToSpell(105306);player->CastSpell(player,105306,true);
        }
    }
};
}
void AddSC_fe_feng_village()
{
    new HozenCombat();new FireworksVolley();new RukRocket();new JiGuardian();new JiRecovery();
    new atrigger_script<RukRocketVisual>("sat_ruk_ruk_rocket");
}
}
}

// Dafeng
namespace WanderingIsleWest
{
namespace Dafeng
{
using WanderingIsle::SummonerPlayer;
namespace
{
uint32 ChamberTime()
{
    static uint32 const epoch=getMSTime();
    return getMSTime()-epoch;
}
bool Seeking(Player const* player) { return player->GetQuestStatus(29785)==QUEST_STATUS_INCOMPLETE; }

Creature* OwnGuide(Player const* player)
{
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry()==55744 && summon->IsInWorld() && summon->IsAlive()) return summon;
    return nullptr;
}
void SayTo(Creature* actor,Player* player,char const* text)
{
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet,ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,actor,player,text);
    player->SendDirectMessage(&packet);
}
class ChamberWinds : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check=0;
        void Reset() OVERRIDE
        {
            check=0;me->SetReactState(REACT_PASSIVE);
            me->RemoveAurasDueToSpell(107278);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check>diff) { check-=diff;return; } check=100;
            bool calm=WanderingIsle::WindsCalm(ChamberTime());
            uint32 aura=calm ? 105678 : 104333;
            if (!me->HasAura(aura))
            {
                me->RemoveAurasDueToSpell(calm ? 104333 : 105678);
                me->CastSpell(me,aura,true);
                if (GameObject* cloud=me->FindNearestGameObject(209685,12.0f))
                    cloud->SetGoState(calm ? GOState::GO_STATE_READY : GOState::GO_STATE_ACTIVE);
            }
        }
    };
public:
    ChamberWinds() : CreatureScript("npc_dafeng_winds") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class WindTargets : public SpellScriptLoader
{
    class Spell : public SpellScript
    {
        PrepareSpellScript(Spell);
        void Filter(std::list<WorldObject*>& targets)
        {
            Unit* caster=GetCaster();
            targets.remove_if([caster](WorldObject* target)
            {
                Player* player=target->ToPlayer();
                return !player || !player->IsAlive() || !caster->IsWithinLOSInMap(player) ||
                    std::fabs(caster->GetPositionZ()-player->GetPositionZ())>4.0f;
            });
        }
        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect+=SpellObjectAreaTargetSelectFn(Spell::Filter,EFFECT_0,TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };
public:
    WindTargets() : SpellScriptLoader("spell_dafeng_wind_targets") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Spell(); }
};

class PersonalAysa : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        enum Stage { Approach,Intro,StepToCover,FirstWait,FirstCross,SecondWait,SecondCross,Finished };
        Stage stage=Approach;
        uint32 timer=0;
        bool moving=false,explained=false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon=me->ToTempSummon();
            return summon && summon->GetSummonerGUID()==player->GetGUID();
        }
        void EnterEvadeMode() OVERRIDE { me->CombatStop(true);me->DeleteThreatList(); }
        Position Current() const { Position pos;me->GetPosition(&pos);return pos; }
        void Move(std::initializer_list<Position> points)
        {
            Movement::MoveSplineInit init(me);
            for (Position const& p : points)
                init.Path().push_back(G3D::Vector3(p.GetPositionX(),p.GetPositionY(),p.GetPositionZ()));
            init.SetWalk(false);init.SetVelocity(8.0f);init.Launch();moving=true;
        }
        void IsSummonedBy(Unit* unit) OVERRIDE
        {
            Player* player=unit ? unit->ToPlayer() : nullptr;
            if (!player || !Seeking(player)) { me->DespawnOrUnsummon();return; }
            me->SetReactState(REACT_PASSIVE);me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->CastSpell(me,104734,true);me->setActive(true);
            me->NearTeleportTo(666.514f,4218.27f,200.93433f,2.16245f);
            Move({{666.514f,4218.27f,200.93433f},{665.6331f,4219.5806f,201.3785f},
                {664.5901f,4221.133f,202.391f},{663.1198f,4223.3203f,202.90913f},{653.1528f,4224.6396f,202.90913f}});
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player=SummonerPlayer(me);
            if (!player || !player->IsAlive() || !Seeking(player) || !me->IsWithinDistInMap(player,100.0f))
            {
                if (player) { player->RemoveAurasDueToSpell(104571);player->RemoveAurasDueToSpell(104734,me->GetGUID()); }
                me->DespawnOrUnsummon();return;
            }
            if (moving)
            {
                if (!me->movespline->Finalized()) return;
                moving=false;
                if (stage==Approach) { stage=Intro;timer=1200;SayTo(me,player,"Wait!");return; }
                if (stage==StepToCover) { stage=FirstWait;me->SetFacingTo(2.426f); }
                if (stage==FirstCross) { stage=SecondWait;timer=1800;explained=false; }
                if (stage==SecondCross)
                {
                    stage=Finished;me->CastSpell(me,104748,true);
                    player->RemoveAurasDueToSpell(104571);me->DespawnOrUnsummon(2000);return;
                }
            }
            if (stage==Finished) return;
            if (timer>diff) { timer-=diff;return; } timer=0;
            if (stage==Intro)
            {
                SayTo(me,player,"We need to wait for the winds to settle, then make a break for the cover of the far hallway.");
                stage=StepToCover;timer=3900;return;
            }
            if (stage==StepToCover && !moving)
            {
                Move({Current(),{647.493f,4224.63f,202.90913f}});return;
            }
            if (stage==SecondWait && !explained)
            {
                SayTo(me,player,"Wait for another opening. I'll meet you on the far side.");explained=true;
            }
            if (!WanderingIsle::GuideMayCross(ChamberTime()) || !me->IsWithinDistInMap(player,45.0f)) return;
            if (stage==FirstWait)
            {
                stage=FirstCross;Move({Current(),{632.82465f,4237.7466f,202.60175f},{619.88544f,4249.558f,202.60175f},
                    {611.4601f,4257.678f,203.2988f},{603.92883f,4261.9375f,206.55223f},{598.57294f,4266.665f,206.55223f}});
            }
            else if (stage==SecondWait)
            {
                stage=SecondCross;Move({Current(),{580.1649f,4283.193f,210.19534f},{562.18054f,4298.9595f,210.5253f},
                    {551.33f,4308.6484f,210.8786f},{548.33f,4310.8984f,210.6286f},{543.9549f,4317.2744f,212.23901f}});
            }
        }
    };
public:
    PersonalAysa() : CreatureScript("npc_dafeng_personal_aysa") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class AysaGiver : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetHomePosition().GetPositionX()>650.0f && me->GetHomePosition().GetPositionX()<800.0f)
                return player->GetQuestStatus(29786)==QUEST_STATUS_NONE && !player->GetQuestRewardStatus(29786);
            if (me->GetHomePosition().GetPositionX()>560.0f) return true;
            return (player->GetQuestStatus(29785)==QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29785)) &&
                player->GetQuestStatus(29786)==QUEST_STATUS_NONE && !player->GetQuestRewardStatus(29786);
        }
    };
public:
    AysaGiver() : CreatureScript("npc_dafeng_aysa_giver") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnQuestAccept(Player* player,Creature*,Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==29786) player->SetPhased(524,true,true);
        return true;
    }
};
class DafengArrival : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check=0;
        std::unordered_map<uint64,uint32> speech;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            for (auto it=speech.begin();it!=speech.end();)
            {
                if (it->second>diff) { it->second-=diff;++it;continue; }
                if (Player* player=ObjectAccessor::GetPlayer(*me,it->first))
                    if (player->IsAlive() && me->IsWithinDistInMap(player,20.0f))
                        if (Creature* aysa=me->FindNearestCreature(55595,8.0f))
                            SayTo(aysa,player,"Dafeng! What's wrong? Why are you hiding back here?");
                it=speech.erase(it);
            }
            if (check>diff) { check-=diff;return; } check=250;
            std::list<Player*> players;GetPlayerListInGrid(players,me,9.0f);
            for (Player* player : players)
                if (WanderingIsle::MayLocateDafeng(Seeking(player),player->IsAlive(),player->CanSeeOrDetect(me),
                    me->IsWithinDistInMap(player,9.0f) && std::fabs(player->GetPositionZ()-me->GetPositionZ())<4.0f,me->IsWithinLOSInMap(player)))
                {
                    me->CastSpell(player,104616,true);player->KilledMonsterCredit(55666);
                    player->UpdateObjectVisibility();speech[player->GetGUID()]=1800;
                }
        }
    };
public:
    DafengArrival() : CreatureScript("npc_dafeng_arrival") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class ChamberRecovery : public PlayerScript
{
    std::unordered_map<uint64,uint32> timers;
public:
    ChamberRecovery() : PlayerScript("player_dafeng_chamber_recovery") { }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnUpdate(Player* player,uint32 diff) OVERRIDE
    {
        if (player->GetMapId()!=860 && timers.find(player->GetGUID())==timers.end()) return;
        if (player->GetMapId()!=860 || !player->IsAlive() || !Seeking(player))
        {
            if (Creature* guide=OwnGuide(player)) guide->DespawnOrUnsummon();
            player->RemoveAurasDueToSpell(104571);player->RemoveAurasDueToSpell(104734);timers.erase(player->GetGUID());return;
        }
        uint32& timer=timers[player->GetGUID()];if (timer>diff) { timer-=diff;return; } timer=500;
        if (player->GetDistance(653.1528f,4224.6396f,202.90913f)<35.0f && !OwnGuide(player))
        {
            player->RemoveAurasDueToSpell(104571);player->CastSpell(player,104571,true);timer=3000;
        }
    }
};
}
void AddSC_dafeng_wind_chamber()
{
    new ChamberWinds();new WindTargets();new PersonalAysa();new AysaGiver();new DafengArrival();new ChamberRecovery();
}
}
}

// Skies
namespace WanderingIsleWest
{
namespace Skies
{
using WanderingIsle::SummonerPlayer;
using WanderingIsle::FindPersonalActor;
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
            if (Player* player=SummonerPlayer(me)) me->GetMotionMaster()->MoveFollow(player,3.0f,PET_FOLLOW_ANGLE);
        }
        void IsSummonedBy(Unit*) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            if (me->GetEntry()!=64532) { EnterEvadeMode();return; }
            me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->SetCanFly(true);me->SetDisableGravity(true);
            Player* player=SummonerPlayer(me);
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
            Player* player=SummonerPlayer(me);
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
            Player* player=SummonerPlayer(me);if (!player || player->GetMapId()!=860 || !MasterNeeded(player)) me->DespawnOrUnsummon();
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
            if (player->GetDistance(543.946f,4317.3135f,212.405f)<25.0f && !FindPersonalActor(player,64543)) player->CastSpell(player,126059,true);
            if (!FindPersonalActor(player,64532)) player->CastSpell(player,126043,true);
        }
        else if (MasterNeeded(player) && player->GetDistance(723.163f,4163.8f,196.4f)<120.0f && !FindPersonalActor(player,64530))
        {
            player->CastSpell(player,126040,true);player->UpdateObjectVisibility();
        }
    }
};
}
bool HasBattleMaster(Player const* player) { return FindPersonalActor(player,64530)!=nullptr; }
void AddSC_battle_for_the_skies()
{
    new ZhaoRen();new Launcher();new LauncherResponse();new Firework();new PoolGuard();new Helper();
    new atrigger_script<HealingSphere>("sat_skies_healing_sphere");
    new StoryActor("npc_skies_corpse",true);new StoryActor("npc_skies_ambient",false);new Buddy();new Master();new SkiesPlayer();
}
}
}

// Balloon
namespace WanderingIsleWest
{
namespace Balloon
{
using WanderingIsle::SummonerPlayer;
namespace
{
using namespace WanderingIsle;
Position const Launch={915.559f,4563.6665f,231.23793f,2.29809f};
std::unordered_map<uint64,uint64> rides;
bool Eligible(Player const* p)
{
    QuestStatus s=p->GetQuestStatus(BalloonQuest);
    return (s==QUEST_STATUS_INCOMPLETE || s==QUEST_STATUS_COMPLETE) && !p->GetQuestRewardStatus(BalloonQuest);
}

Creature* Ride(Player const* p)
{
    auto i=rides.find(p->GetGUID());return i==rides.end() ? nullptr : ObjectAccessor::GetCreature(*p,i->second);
}
void Speak(Creature* c,Player* p,char const* words,uint32 sound,bool yell=false)
{
    std::string text=words;
    for (char const* token : {"$n","$p"})
        for (std::size_t pos=0;(pos=text.find(token,pos))!=std::string::npos;pos+=p->GetName().size()) text.replace(pos,2,p->GetName());
    WorldPacket packet;ChatHandler::BuildChatPacket(packet,yell ? ChatMsg::CHAT_MSG_MONSTER_YELL : ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,c,p,text);
    p->SendDirectMessage(&packet);if (sound) p->SendPlaySound(sound,true);
}
void StartFor(Player* p)
{
    if (!p || !p->IsAlive() || p->GetMapId()!=860 || !Eligible(p) || p->IsInCombat() || p->GetVehicle() || Ride(p) || p->GetDistance(Launch)>25.0f) return;
    p->CastSpell(p,105002,true);
}

class BalloonVehicle : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        uint64 owner=0,voice=0,head=0;
        uint32 setupTime=0,check=0,elapsed=0,leg=0,line=0,seatedTime=0,visual=0;
        bool prepared=false,boarded=false,started=false,ending=false,abort=false,emerged=false;
        std::vector<uint64> actors;
        bool CanBeSeenBy(Player const* p) const OVERRIDE
        {
            TempSummon* s=me->ToTempSummon();return s && s->GetSummonerGUID()==p->GetGUID();
        }
        void AttackStart(Unit*) OVERRIDE { }
        void EnterEvadeMode() OVERRIDE { }
        uint64 GetGUID(int32 type=0) const OVERRIDE { return type==1 ? head : voice; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* p=summoner ? summoner->ToPlayer() : nullptr;
            if (!p || !Eligible(p) || Ride(p)) { abort=true;return; }
            owner=p->GetGUID();rides[owner]=me->GetGUID();
            me->SetReactState(REACT_PASSIVE);me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->SetCanFly(true);me->SetDisableGravity(true);me->setActive(true);
            me->NearTeleportTo(Launch.GetPositionX(),Launch.GetPositionY(),Launch.GetPositionZ(),Launch.GetOrientation());
            p->UpdateObjectVisibility();
        }
        Creature* Spawn(Player* p,uint32 entry,Position const& pos)
        {
            Creature* c=p->SummonCreature(entry,pos,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,300000);
            if (c) { actors.push_back(c->GetGUID());c->SetReactState(REACT_PASSIVE); }
            return c;
        }
        Creature* Passenger(int8 seat) const
        {
            Unit* u=me->GetVehicleKit() ? me->GetVehicleKit()->GetPassenger(seat) : nullptr;return u ? u->ToCreature() : nullptr;
        }
        void GetPassengerEnterPosition(Unit*,int8 seat,Position& pos) OVERRIDE
        {
            // Model attachment offsets and yaw in the original 18019 transport splines.
            if (seat==BalloonPlayerSeat) pos.Relocate(0.9945f,1.377f,0.1451f);
            else if (seat==BalloonAysaSeat) pos.Relocate(-1.0055f,1.377f,0.1451f);
            else if (seat==BalloonJiSeat) pos.Relocate(-0.3055f,0.577f,0.1451f);
        }
        void FacePassenger(Unit* passenger,float angle)
        {
            Movement::MoveSplineInit init(passenger);
            init.DisableTransportPathTransformations();
            Position const& pos=passenger->m_movementInfo.transport.pos;
            init.MoveTo(pos.GetPositionX(),pos.GetPositionY(),pos.GetPositionZ(),false,true);
            init.SetFacing(angle);init.Launch();
        }
        bool CrewReady() const
        {
            return Passenger(BalloonAysaSeat) && Passenger(BalloonAysaSeat)->GetEntry()==56661 &&
                Passenger(BalloonJiSeat) && Passenger(BalloonJiSeat)->GetEntry()==56660 && Passenger(3) && Passenger(4);
        }
        void Prepare(Player* p)
        {
            prepared=true;
            Creature* aysa=nullptr;
            for (TempSummon* s : p->GetSummons()) if (s && s->GetEntry()==56661 && s->IsInWorld() && s->IsAlive()) { aysa=s;actors.push_back(s->GetGUID());break; }
            if (!aysa) aysa=Spawn(p,56661,Launch);
            Creature* ji=Spawn(p,56660,Launch);Creature* air=Spawn(p,65476,Launch);Creature* fire=Spawn(p,65477,Launch);
            Creature* dafeng=Spawn(p,65102,Launch);Creature* huo=Spawn(p,65107,Launch);
            Position voicePos={865.222f,4986.84f,243.328f,0.0f};
            Creature* v=Spawn(p,56676,voicePos);if (v) { voice=v->GetGUID();v->setActive(true); }
            Position turtle={868.356f,4631.19f,-114.549f,1.6057f};
            Creature* h=Spawn(p,57769,turtle);
            if (h)
            {
                head=h->GetGUID();h->setActive(true);h->SetCanFly(true);h->SetDisableGravity(true);
                // Native 18019 head: client infinite-AOI and untargetable flags.
                // This model's visible surface is far from its below-water origin.
                h->SetFlag(UNIT_FIELD_FLAGS2,0x44000000);
            }
            if (!aysa || !ji || !air || !fire || !dafeng || !huo || !v || !h || !air->GetVehicleKit() || !fire->GetVehicleKit()) { abort=true;return; }
            aysa->EnterVehicle(me,BalloonAysaSeat);ji->EnterVehicle(me,BalloonJiSeat);
            air->EnterVehicle(me,3);fire->EnterVehicle(me,4);dafeng->EnterVehicle(air,0);huo->EnterVehicle(fire,0);
            p->EnterVehicle(me,BalloonPlayerSeat);
        }
        void PassengerBoarded(Unit* passenger,int8 seat,bool apply) OVERRIDE
        {
            if (!passenger || passenger->GetGUID()!=owner || seat!=BalloonPlayerSeat || ending) return;
            if (!apply) { abort=true;return; }
            Player* p=passenger->ToPlayer();if (!p || !Eligible(p)) { abort=true;return; }
            boarded=true;seatedTime=0;p->KilledMonsterCredit(BalloonBoardCredit);
        }
        void Cleanup(bool success)
        {
            if (ending) return;ending=true;me->StopMoving();me->setActive(false);
            if (Player* p=ObjectAccessor::GetPlayer(*me,owner))
            {
                if (p->GetVehicleBase()==me)
                {
                    p->ExitVehicle();
                    // Apply after the exit has restored gravity and removed the seat root.
                    // Retail uses the real parachute, not only a reduced-fall-damage aura.
                    if (p->IsAlive()) p->CastSpell(p,45472,true);
                    p->SetFallInformation(0,p->GetPositionZ());
                }
                p->RemoveAurasDueToSpell(105002);p->RemoveAurasDueToSpell(114888);p->RemoveAurasDueToSpell(114885);
                if (!success && p->IsAlive() && p->GetMapId()==860)
                {
                    Position const& pos=Launch;
                    p->NearTeleportTo(pos.GetPositionX(),pos.GetPositionY(),pos.GetPositionZ(),pos.GetOrientation());
                    p->SetFallInformation(0,pos.GetPositionZ());
                }
            }
            auto i=rides.find(owner);if (i!=rides.end() && i->second==me->GetGUID()) rides.erase(i);
            for (auto i=actors.rbegin();i!=actors.rend();++i)
                if (Creature* c=ObjectAccessor::GetCreature(*me,*i)) { c->setActive(false);c->DespawnOrUnsummon(); }
            if (Player* p=ObjectAccessor::GetPlayer(*me,owner)) p->UpdateObjectVisibility();
            me->DespawnOrUnsummon(1000);
        }
        void FlyLeg(uint32 index,Player* p)
        {
            BalloonLeg const& route=BalloonLegs[index];Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
            for (uint32 i=route.offset;i<route.offset+route.count;++i) init.Path().push_back(G3D::Vector3(BalloonRoute[i].x,BalloonRoute[i].y,BalloonRoute[i].z));
            init.SetFly();init.SetSmooth();init.SetUncompressed();init.OmitInitialPointInPacket();init.SetWalk(false);init.SetDuration(route.duration);
            if (init.Launch()<=0) { abort=true;return; }
            if (BalloonCanDiscover(Eligible(p),p->IsAlive(),p->GetVehicleBase()==me,index)) p->KilledMonsterCredit(BalloonPainCredit);
            SF_LOG_INFO("scripts","Balloon scene: flight segment %u started (%u ms).",index,route.duration);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (ending) return;
            Player* p=ObjectAccessor::GetPlayer(*me,owner);
            if (abort || !p || !p->IsAlive() || !Eligible(p) || p->GetMap()!=me->GetMap()) { Cleanup(false);return; }
            bool aboard=p->GetVehicleBase()==me && me->GetVehicleKit() && me->GetVehicleKit()->GetPassenger(BalloonPlayerSeat)==p;
            if (!started)
            {
                setupTime+=diff;
                if (!prepared && setupTime>=500) Prepare(p);
                if (boarded && aboard) seatedTime+=diff;
                if (BalloonCanStart(Eligible(p),p->IsAlive(),aboard,CrewReady()) && seatedTime>=1500)
                {
                    FacePassenger(p,float(M_PI/2));
                    FacePassenger(Passenger(BalloonAysaSeat),float(M_PI/2));
                    FacePassenger(Passenger(BalloonJiSeat),float(M_PI/2));
                    started=true;elapsed=0;leg=0;FlyLeg(0,p);
                    SF_LOG_INFO("scripts","Balloon scene: owner in cinematic seat 0; Aysa in seat 1; Ji in seat 2.");
                }
                else if (setupTime>=12000) Cleanup(false);
                return;
            }
            if (!aboard) { Cleanup(false);return; }
            elapsed+=diff;
            if (leg<3 && elapsed>=BalloonLegs[leg+1].at) { ++leg;FlyLeg(leg,p); }
            if (!emerged && elapsed>=44569)
            {
                emerged=true;p->CastSpell(p,114888,true);
            }
            // Client spell visuals drive this giant model's actual poses. Generic
            // creature emotes put the head in a different pose from the retail scene.
            static uint32 const visualTimes[]={57081,70684,84334,98000,119684,141384};
            static uint32 const visualSpells[]={114898,106759,118571,118571,118572,118571};
            while (visual<6 && elapsed>=visualTimes[visual]) p->CastSpell(p,visualSpells[visual++],true);
            while (line<sizeof(BalloonLines)/sizeof(BalloonLine) && elapsed>=BalloonLines[line].at)
            {
                BalloonLine const& speech=BalloonLines[line++];
                Creature* speaker=speech.entry==56660 ? Passenger(BalloonJiSeat) : speech.entry==56661 ? Passenger(BalloonAysaSeat) : ObjectAccessor::GetCreature(*me,voice);
                if (!speaker) { abort=true;break; }
                Speak(speaker,p,speech.text,speech.sound,speech.yell);
            }
            if (leg==3 && elapsed>=BalloonFinishTime && me->movespline->Finalized() && line==sizeof(BalloonLines)/sizeof(BalloonLine)) Cleanup(true);
        }
    };
public:
    BalloonVehicle() : CreatureScript("npc_balloon_scene_vehicle") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
};

class BalloonActor : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        uint32 timer=3000;
        bool CanBeSeenBy(Player const* p) const OVERRIDE
        {
            if (TempSummon* s=me->ToTempSummon()) return s->GetSummonerGUID()==p->GetGUID();
            return !Ride(p);
        }
        void IsSummonedBy(Unit*) OVERRIDE { me->SetReactState(REACT_PASSIVE);me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle(); }
        void EnterEvadeMode() OVERRIDE { me->CombatStop(true); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon()) return;
            if (timer>diff) { timer-=diff;return; } timer=1000;
            Player* p=SummonerPlayer(me);if (!p || !Eligible(p) || !Ride(p)) { me->setActive(false);me->DespawnOrUnsummon(); }
        }
    };
public:
    BalloonActor() : CreatureScript("npc_balloon_scene_actor") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
};

class Platform : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        bool CanBeSeenBy(Player const* p) const OVERRIDE { return !Ride(p); }
        void OnSpellClick(Unit* clicker,bool& result) OVERRIDE
        {
            Player* p=clicker ? clicker->ToPlayer() : nullptr;result=p && Eligible(p) && p->IsAlive() && me->IsWithinDistInMap(p,8.0f);
            if (result) StartFor(p);
        }
    };
public:
    Platform() : CreatureScript("npc_balloon_scene_platform") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
};

class Giver : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        bool CanBeSeenBy(Player const* p) const OVERRIDE { return !Ride(p); }
    };
public:
    Giver() : CreatureScript("npc_balloon_scene_giver") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
    bool OnQuestAccept(Player* p,Creature* c,Quest const* q) OVERRIDE
    {
        if (q->GetQuestId()==BalloonQuest) { Speak(c,p,"Hop in.",0);StartFor(p); }
        return true;
    }
};

class SummonResponse : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Suppress(SpellEffIndex i) { PreventHitDefaultEffect(i); }
        void ForcePlayer(SpellEffIndex i) { PreventHitDefaultEffect(i);StartFor(GetHitPlayer()); }
        void Register() OVERRIDE
        {
            OnEffectLaunch+=SpellEffectFn(Script::Suppress,EFFECT_0,SpellEffects(160));
            OnEffectLaunchTarget+=SpellEffectFn(Script::ForcePlayer,EFFECT_0,SpellEffects(160));
        }
    };
public:
    SummonResponse() : SpellScriptLoader("spell_balloon_owner_summon") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class ShenVisual : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Select(WorldObject*& target,bool head)
        {
            Player* p=GetCaster()->ToPlayer();Creature* ride=p ? Ride(p) : nullptr;
            target=ride ? ObjectAccessor::GetCreature(*ride,ride->AI()->GetGUID(head ? 1 : 0)) : nullptr;
        }
        void First(WorldObject*& target) { Select(target,GetSpellInfo()->Id==114888); }
        void Second(WorldObject*& target) { Select(target,true); }
        void Register() OVERRIDE
        {
            OnObjectTargetSelect+=SpellObjectTargetSelectFn(Script::First,EFFECT_0,TARGET_UNIT_NEARBY_ENTRY);
            if (m_scriptSpellId!=114888 && m_scriptSpellId!=106759)
                OnObjectTargetSelect+=SpellObjectTargetSelectFn(Script::Second,EFFECT_1,TARGET_UNIT_NEARBY_ENTRY);
        }
    };
public:
    ShenVisual() : SpellScriptLoader("spell_balloon_shen_visual") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class BalloonPlayers : public PlayerScript
{
    std::unordered_map<uint64,uint32> timers;
public:
    BalloonPlayers() : PlayerScript("player_balloon_scene_recovery") { }
    void OnLogout(Player* p) OVERRIDE { timers.erase(p->GetGUID()); }
    void OnUpdate(Player* p,uint32 diff) OVERRIDE
    {
        if (p->GetMapId()!=860) return;
        uint32& timer=timers[p->GetGUID()];if (timer>diff) { timer-=diff;return; } timer=1000;
        if (!Ride(p) && p->HasAura(105002)) p->RemoveAurasDueToSpell(105002);
    }
};
}

void AddSC_shen_zin_su_balloon()
{
    new BalloonVehicle();new BalloonActor();new Platform();new Giver();new SummonResponse();new ShenVisual();new BalloonPlayers();
}
}
}

// Braziers
namespace WanderingIsleWest
{
namespace Braziers
{
// Retail uses separate, active-state objects for the lit braziers. Keep their
// visibility personal; lighting a shared object must not light another player's.
class go_challenger_brazier_visibility : public GameObjectScript
{
public:
    go_challenger_brazier_visibility() : GameObjectScript("go_challenger_brazier_visibility") { }

    bool OnGossipHello(Player*, GameObject* object) OVERRIDE
    {
        // The lit button is a visual replacement. Do not let a click toggle
        // its shared state or affect another player's flame.
        return object->GetEntry() == 209372 || object->GetEntry() == 209373 ||
            object->GetEntry() == 209374;
    }

    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        uint32 visibilityTimer = 500;

        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            // The existing duel-phase copies belong to the following quest.
            if (GameObjectData const* data = go->GetGOData())
                if (data->phaseid || data->phaseGroup)
                    return true;

            // Later scenes already have their own lit copies in these phases.
            if (player->GetPhases().count(631) || player->GetPhases().count(632))
                return false;

            QuestStatus status = player->GetQuestStatus(29664);
            uint8 mask = WanderingIsle::ChallengerFlameMask(
                status == QUEST_STATUS_INCOMPLETE, status == QUEST_STATUS_COMPLETE,
                player->GetQuestRewardStatus(29664), player->GetQuestObjectiveCounter(255752),
                player->GetQuestObjectiveCounter(255753), player->GetQuestObjectiveCounter(255754));
            uint8 color = 0;
            bool lit = false;
            switch (go->GetEntry())
            {
                case 209374: lit = true; color = 1; break;
                case 209373: lit = true; color = 2; break;
                case 209372: lit = true; color = 4; break;
                case 209801: color = 1; break;
                case 209802: color = 2; break;
                case 209803: color = 4; break;
                default: return true;
            }
            return bool(mask & color) == lit;
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (visibilityTimer > diff)
            {
                visibilityTimer -= diff;
                return;
            }
            visibilityTimer = 500;
            // Objective credit, abandonment and turn-in can change visibility
            // without movement. No spell casts or extra credit are needed.
            go->UpdateObjectVisibility();
        }
    };

    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

void AddSC_challenger_fires()
{
    new go_challenger_brazier_visibility();
}
}
}

// Staves
namespace WanderingIsleWest
{
namespace Staves
{
const Position masterShangXiWoodsPos1 = { 871.0573f, 4460.548f, 241.33667f };
const Position masterShangXiWoodsPos2 = { 868.00696f, 4464.8384f, 241.60161f };
const Position masterShangXiWoodsPos3 = { 869.67883f, 4467.752f, 241.66815f };
const Position masterShangXiWoodsPos4 = { 872.2448f, 4467.272f, 241.60721f };
const Position masterShangXiWoodsPos5 = { 872.7934f, 4465.126f, 241.33447f };
const Position masterShangXiWoodsPos6 = { 874.205f, 4464.75f, 241.35117f };
class npc_master_shang_xi_wood_of_staves : public CreatureScript
{
    enum masterShangXiWoodsEvents
    {
        EVENT_MASTER_SHANG_XI_WOODS_TALK1 = 1,
        EVENT_MASTER_SHANG_XI_WOODS_TALK2 = 2,
        EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS1 = 3,
        EVENT_MASTER_SHANG_XI_WOODS_TALK3 = 4,
        EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS2 = 5,
        EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS3 = 6,
        EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS4 = 7,
        EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS5 = 8,
        EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS6 = 9,
        EVENT_MASTER_SHANG_XI_WOODS_TALK4 = 10,
        EVENT_MASTER_SHANG_XI_WOODS_TALK5 = 11,
        EVENT_MASTER_SHANG_XI_WOODS_TALK6 = 12,
        EVENT_MASTER_SHANG_XI_WOODS_CREDIT = 13,
        EVENT_MASTER_SHANG_XI_WOODS_RESET = 14,
        EVENT_MASTER_SHANG_XI_WOODS_SET_FACING1 = 15,
        EVENT_MASTER_SHANG_XI_WOODS_KNEEL = 16,
    };
public:
    npc_master_shang_xi_wood_of_staves() : CreatureScript("npc_master_shang_xi_wood_of_staves") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 29790) // Passing Wisdom
        {
            creature->SetWalk(true);
            creature->GetMotionMaster()->MovePoint(0, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
            return true;
        }
        return false;
    }

    struct npc_master_shang_xi_wood_of_stavesAI : public CreatureAI
    {
        EventMap events;
        npc_master_shang_xi_wood_of_stavesAI(Creature* creature) : CreatureAI(creature) { }

        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE)
                return;

            switch (id)
            {
            case 0:
            {
                events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_TALK1, 1000);
                break;
            }
            default:
                break;
            }
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            events.Update(diff);
            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MASTER_SHANG_XI_WOODS_TALK1:
                    {
                        me->MonsterSay("For 3,000 years, we have passed the knowledge of our people down. Elder to youth. Master to student.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_TALK2, 10000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_TALK2:
                    {
                        me->MonsterSay("Every elder reaches the day where he must pass on and plant his stave with the staves of his ancestors. Today is the day when my staff joins these woods.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS1, 6000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS1:
                    {
                        me->GetMotionMaster()->MovePoint(1, masterShangXiWoodsPos1);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_SET_FACING1, 2000);
                        break;
                    }

                    case EVENT_MASTER_SHANG_XI_WOODS_SET_FACING1:
                    {
                        me->SetFacingTo(-M_PI * 1.75);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_TALK3, 8000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_TALK3:
                    {
                        std::list<Player*> playerList;
                        GetPlayerListInGrid(playerList, me, 15.0f);

                        for (auto&& player : playerList)
                        {
                            me->MonsterSay("$p, our people have lived the wholes of their lives on this great turtle, Shen-zin Su, but not in hundreds of years has anyone spoken to him.", Language::LANG_UNIVERSAL, player);
                        }
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS2, 4000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS2:
                    {
                        me->GetMotionMaster()->MovePoint(2, masterShangXiWoodsPos2);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS3, 1000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS3:
                    {
                        me->GetMotionMaster()->MovePoint(3, masterShangXiWoodsPos3);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS4, 1000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS4:
                    {
                        me->GetMotionMaster()->MovePoint(4, masterShangXiWoodsPos4);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS5, 1000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS5:
                    {
                        me->GetMotionMaster()->MovePoint(5, masterShangXiWoodsPos5);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_TALK4, 1000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_TALK4:
                    {
                        if (Creature* staff = me->SummonCreature(57874, 873.09375f, 4462.259765625f, 241.41162109375f, 3.804818391799926757f, TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 70000))
                            me->SetFacingToObject(staff);
                        me->MonsterSay("Now Shen-zin Su is ill, and we are all in danger. With the help of the elements, you will break the silence. You will speak to him.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS6, 5000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_MOVE_POS6:
                    {
                        me->GetMotionMaster()->MovePoint(6, masterShangXiWoodsPos6);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_TALK5, 2000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_TALK5:
                    {
                        me->SetFacingTo(M_PI * 1.25);
                        me->MonsterSay("Aysa and Ji have retrieved the spirits and brought them here. You are to go with them, speak to the great Shen-zin Su, and do what must be done to save our people.", Language::LANG_UNIVERSAL, me);

                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_TALK6, 5000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_TALK6:
                    {
                        me->MonsterSay("You've come far, my young student. I see within you a great hero. I leave the fate of this land to you.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_KNEEL, 5000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_KNEEL:
                    {
                        me->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_CREDIT, 2000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_CREDIT:
                    {
                        std::list<Player*> playerList;
                        GetPlayerListInGrid(playerList, me, 15.0f);

                        for (auto&& player : playerList)
                        {
                            player->KilledMonsterCredit(56688);
                        }
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_WOODS_RESET, 60000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_WOODS_RESET:
                    {
                        me->GetMotionMaster()->MovePoint(7, me->GetHomePosition());
                        break;
                    }
                    default:
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_master_shang_xi_wood_of_stavesAI(creature);
    }
};

class npc_guardian_of_the_elders : public CreatureScript
{
public:
    npc_guardian_of_the_elders() : CreatureScript("npc_guardian_of_the_elders") { }

    struct npc_guardian_of_the_eldersAI : public CreatureAI
    {
        npc_guardian_of_the_eldersAI(Creature* creature) : CreatureAI(creature) { }

        void JustDied(Unit* killer) OVERRIDE
        {
            if (GameObject* door = me->FindNearestGameObject(209922, 40.0f))
            {
                door->UseDoorOrButton(60000);

                if (Creature* masterShangXi = me->FindNearestCreature(56159, 40.0f, true))
                {
                    masterShangXi->SetWalk(false);
                    masterShangXi->GetMotionMaster()->MovePoint(10, masterShangXi->GetPositionX(), masterShangXi->GetPositionY(), masterShangXi->GetPositionZ());
                }
            }
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_guardian_of_the_eldersAI(creature);
    }
};

const Position masterShangXiWorthyPos1 = { 776.52606f, 4178.652f, 206.94368f };
const Position masterShangXiWorthyPos2 = { 792.8524f, 4185.137f, 208.41711f };
const Position masterShangXiWorthyPos3 = { 827.27637f, 4205.244f, 199.61674f };
const Position masterShangXiWorthyPos4 = { 839.7535f, 4215.7915f, 197.77382f };
const Position masterShangXiWorthyPos5 = { 845.00696f, 4267.5884f, 196.7384f };
const Position masterShangXiWorthyPos6 = { 843.81946f, 4301.1743f, 210.9836f };
const Position masterShangXiWorthyPos7 = { 843.26215f, 4339.1035f, 223.98082f };
const Position masterShangXiWorthyPos8 = { 828.6528f, 4353.315f, 223.98082f };
const Position masterShangXiWorthyPos9 = { 830.25867f, 4368.5503f, 223.94623f };
const Position masterShangXiWorthyPos10 = { 845.59398f, 4372.6298f, 224.06399f };
const Position masterShangXiWorthyPos11 = { 844.69406f, 4401.2700f, 237.26740f };
const Position masterShangXiWorthyEndPos = { 874.10767f, 4459.6313f, 241.18892f };
bool HasBattleMaster(Player const* player) { return WanderingIsleWest::Skies::HasBattleMaster(player); }
class npc_master_shang_xi_worthy_questgiver : public CreatureScript
{
public:
    npc_master_shang_xi_worthy_questgiver() : CreatureScript("npc_master_shang_xi_worthy_questgiver") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 29787) // Worthy of Passing
        {
            if (Creature* masterShangXi = creature->SummonCreature(56159, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), creature->GetOrientation(), TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
            {
                masterShangXi->GetMotionMaster()->MovePoint(0,  masterShangXi->GetPositionX(), masterShangXi->GetPositionY(), masterShangXi->GetPositionZ());
            }

            return true;
        }
        return false;
    }

    struct npc_master_shang_xi_worthy_questgiverAI : public CreatureAI
    {
        npc_master_shang_xi_worthy_questgiverAI(Creature* creature) : CreatureAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return me->GetDistance(723.163f,4163.8f,196.4f)>120.0f || !HasBattleMaster(player);
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_master_shang_xi_worthy_questgiverAI(creature);
    }
};
class npc_master_shang_xi_worthy_of_passing : public CreatureScript
{
public:
    npc_master_shang_xi_worthy_of_passing() : CreatureScript("npc_master_shang_xi_worthy_of_passing") { }

    enum masterShangXiWorthyEvents
    {
        EVENT_WORTHY_TALK1 = 1,
        EVENT_WORTHY_MOVE_POS1 = 2,
        EVENT_WORTHY_MOVE_POS2 = 3,
        EVENT_WORTHY_MOVE_POS3 = 4,
        EVENT_WORTHY_MOVE_POS4 = 5,
        EVENT_WORTHY_MOVE_POS5 = 6,
        EVENT_WORTHY_TALK2     = 7,
        EVENT_WORTHY_MOVE_POS6 = 8,
        EVENT_WORTHY_TALK3     = 9,
        EVENT_WORTHY_MOVE_POS7 = 10,
        EVENT_WORTHY_TALK4     = 11,
        EVENT_WORTHY_MOVE_POS8 = 12,
        EVENT_WORTHY_MOVE_POS9 = 13,
        EVENT_WORTHY_MOVE_POS10 = 14,
        EVENT_WORTHY_MOVE_POS11 = 15,
    };

    struct npc_master_shang_xi_worthy_of_passingAI : public CreatureAI
    {
        npc_master_shang_xi_worthy_of_passingAI(Creature* creature) : CreatureAI(creature) { }
        EventMap events;
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE)
                return;

            switch (id)
            {
                case 0:
                {
                    events.ScheduleEvent(EVENT_WORTHY_TALK1, 5000);
                    break;
                }
                case 10:
                {
                    events.ScheduleEvent(EVENT_WORTHY_MOVE_POS9, 1000);
                    break;
                }
                default:
                    break;
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            events.Update(diff);
            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_WORTHY_TALK1:
                    {
                        me->MonsterSay("Come child. We have one final journey to take together before your training is complete.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS1, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS1:
                    {
                        me->GetMotionMaster()->MovePoint(1, masterShangXiWorthyPos1);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS2, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS2:
                    {
                        me->GetMotionMaster()->MovePoint(2, masterShangXiWorthyPos2);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS3, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS3:
                    {
                        me->GetMotionMaster()->MovePoint(3, masterShangXiWorthyPos3);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS4, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS4:
                    {
                        me->GetMotionMaster()->MovePoint(4, masterShangXiWorthyPos4);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS5, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS5:
                    {
                        me->GetMotionMaster()->MovePoint(5, masterShangXiWorthyPos5);
                        events.ScheduleEvent(EVENT_WORTHY_TALK2, 5000);
                        break;
                    }
                    case EVENT_WORTHY_TALK2:
                    {
                        me->SetWalk(true);
                        me->MonsterSay("Beyond the Elders' Path lies the Wood of Staves, a sacred place that only the worthy may enter.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS6, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS6:
                    {
                        me->GetMotionMaster()->MovePoint(6, masterShangXiWorthyPos6);
                        events.ScheduleEvent(EVENT_WORTHY_TALK3, 15000);
                        break;
                    }
                    case EVENT_WORTHY_TALK3:
                    {
                        me->MonsterSay("Of the many ways to prove your worth, I require the simplest of you now. I must know that you will fight for our people. I must know that you can keep them safe.", Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS7, 10000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS7:
                    {
                        me->GetMotionMaster()->MovePoint(7, masterShangXiWorthyPos7);
                        events.ScheduleEvent(EVENT_WORTHY_TALK4, 20000);
                        break;
                    }
                    case EVENT_WORTHY_TALK4:
                    {
                        me->MonsterSay("Defeat the Guardian of the Elders, and we may pass.", Language::LANG_UNIVERSAL, me);
                        me->GetMotionMaster()->MovePoint(8, masterShangXiWorthyPos8);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS8, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS8:
                    {
                        me->GetMotionMaster()->MovePoint(9, masterShangXiWorthyPos9);
                        break;
                    }

                    case EVENT_WORTHY_MOVE_POS9:
                    {
                        me->MonsterSay("You've become strong indeed, child. This is good. You will need that strength soon.", Language::LANG_UNIVERSAL, me);
                        me->GetMotionMaster()->MovePoint(11, masterShangXiWorthyPos10);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS10, 3000);
                        break;
                    }

                    case EVENT_WORTHY_MOVE_POS10:
                    {
                        me->GetMotionMaster()->MovePoint(12, masterShangXiWorthyPos11);
                        events.ScheduleEvent(EVENT_WORTHY_MOVE_POS11, 5000);
                        break;
                    }
                    case EVENT_WORTHY_MOVE_POS11:
                    {
                        me->GetMotionMaster()->MovePoint(13, masterShangXiWorthyEndPos);
                        me->DespawnOrUnsummon(10000);
                        break;
                    }
                    default:
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_master_shang_xi_worthy_of_passingAI(creature);
    }
};


void AddSC_wandering_isle_staves() { new npc_master_shang_xi_wood_of_staves(); new npc_guardian_of_the_elders(); new npc_master_shang_xi_worthy_questgiver(); new npc_master_shang_xi_worthy_of_passing(); }
}
}

// Huo
namespace WanderingIsleWest
{
namespace Huo
{
enum HuoSpiritOfFire
{
    QUEST_HUO_THE_SPIRIT_OF_FIRE = 29422,
    QUEST_THE_PASSION_OF_SHEN_ZIN_SU = 29423,
    NPC_HUO_UNLIT = 54787,
    SPELL_BLESSING_OF_HUO = 102630,
    SPELL_SUMMON_HUO = 128700
};

class npc_huo : public CreatureScript
{
public:
    npc_huo() : CreatureScript("npc_huo") { }

    bool OnQuestAccept(Player* player, Creature* /*creature*/, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() != QUEST_THE_PASSION_OF_SHEN_ZIN_SU)
            return true;

        player->CastSpell(player, SPELL_BLESSING_OF_HUO);
        player->CastSpell(player, SPELL_SUMMON_HUO);
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_huoAI(creature);
    }
    struct npc_huoAI : public ScriptedAI
    {
        npc_huoAI(Creature* creature) : ScriptedAI(creature) { }
    };
};

// 102522 - Huo's Offerings
class spell_item_huo_offering : public SpellScriptLoader
{
public:
    spell_item_huo_offering() : SpellScriptLoader("spell_item_huo_offering") { }

    class spell_item_huo_offering_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_item_huo_offering_SpellScript);

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            Player* player = GetCaster()->ToPlayer();
            Unit* target = GetHitUnit();

            if (!player || player->GetQuestStatus(QUEST_HUO_THE_SPIRIT_OF_FIRE) != QUEST_STATUS_INCOMPLETE ||
                !target || target->GetEntry() != NPC_HUO_UNLIT)
                return;

            player->KilledMonsterCredit(NPC_HUO_UNLIT, target->GetGUID());
        }

        void Register() OVERRIDE
        {
            OnEffectHitTarget += SpellEffectFn(spell_item_huo_offering_SpellScript::HandleDummy, EFFECT_1, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const OVERRIDE
    {
        return new spell_item_huo_offering_SpellScript();
    }
};


void AddSC_wandering_isle_huo() { new npc_huo(); new spell_item_huo_offering(); }
}
}
