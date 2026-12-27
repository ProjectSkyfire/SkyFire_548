/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "AreaTrigger.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "Chat.h"
#include "FeFengQuestRules.h"
#include <unordered_map>
#include <cmath>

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
