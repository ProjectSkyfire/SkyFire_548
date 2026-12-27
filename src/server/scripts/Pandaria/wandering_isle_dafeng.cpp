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
#include "GameObject.h"
#include "Chat.h"
#include "Timer.h"
#include "DafengWindRules.h"
#include <unordered_map>
#include <cmath>

namespace
{
uint32 ChamberTime()
{
    static uint32 const epoch=getMSTime();
    return getMSTime()-epoch;
}
bool Seeking(Player const* player) { return player->GetQuestStatus(29785)==QUEST_STATUS_INCOMPLETE; }
Player* GuideOwner(Creature* actor)
{
    TempSummon* summon=actor->ToTempSummon();
    return summon ? ObjectAccessor::GetPlayer(*actor,summon->GetSummonerGUID()) : nullptr;
}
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
            Player* player=GuideOwner(me);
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
