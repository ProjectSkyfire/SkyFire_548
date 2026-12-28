/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

// Dialogue, movement legs and spell cadence use the original 18019 capture.
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "WorldSession.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "QuestDef.h"
#include "Chat.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "PeiWuRoutes.h"
#include "PeiWuEventRules.h"
#include "PeiWuSailorState.h"
#include "PeiWuHealerState.h"
#include <set>
#include <unordered_map>

namespace
{
bool HasQuest(Player const* player, uint32 quest)
{
    return player && player->IsAlive() && player->GetMapId() == 860 &&
        !player->GetQuestRewardStatus(quest) && player->GetQuestStatus(quest) != QUEST_STATUS_NONE;
}
Creature* Own(Player const* player, uint32 entry)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->IsInWorld() && actor->IsAlive() && actor->GetEntry() == entry) return actor;
    return nullptr;
}
void Say(Creature* actor, Player* player, char const* text)
{
    if (!actor || !player) return;
    std::string message=text;
    for (char const* token:{"$n","$p"})
        for (std::size_t at=message.find(token);at!=std::string::npos;at=message.find(token))
            message.replace(at,2,player->GetName());
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL, actor, player, message);
    player->SendDirectMessage(&packet);
}
void Launch(Creature* actor, PeiWu::Leg const& leg)
{
    Movement::PointsArray points;
    points.emplace_back(actor->GetPositionX(), actor->GetPositionY(), actor->GetPositionZ());
    for (std::size_t i = 0; i < leg.count; ++i)
        points.emplace_back(leg.points[i].GetPositionX(), leg.points[i].GetPositionY(), leg.points[i].GetPositionZ());
    float distance = 0;
    for (std::size_t i = 1; i < points.size(); ++i) distance += (points[i] - points[i-1]).length();
    Movement::MoveSplineInit init(actor);
    init.MovebyPath(points);
    init.SetWalk(false);
    init.SetVelocity(distance * 1000.0f / leg.duration);
    init.Launch();
}

struct PrivateAI : ScriptedAI
{
    explicit PrivateAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner = 0;
    void IsSummonedBy(Unit* unit) OVERRIDE
    {
        if (Player* player = unit->ToPlayer()) owner = player->GetGUID();
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
    Player* Owner(uint32 quest) const
    {
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        return HasQuest(player, quest) && me->IsWithinDistInMap(player, 180.0f) ? player : nullptr;
    }
};

struct ForestJiAI : PrivateAI
{
    explicit ForestJiAI(Creature* creature) : PrivateAI(creature) { }
    unsigned leg=0;
    uint32 delay=3120;
    bool moving=false,finished=false;
    void IsSummonedBy(Unit* unit) OVERRIDE
    {
        PrivateAI::IsSummonedBy(unit); me->SetReactState(REACT_PASSIVE);
        me->SetWalk(false); me->DespawnOrUnsummon(600000);
        if (Player* player=Owner(30589))
            Say(me,player,"Let's go find this engineer.  Maybe getting this thorn removed won't be as hard as we thought.");
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        Player* player=Owner(30589);
        if (!player) { me->DespawnOrUnsummon(); return; }
        if (finished) return;
        if (delay>diff) { delay-=diff; return; } delay=0;
        if (moving)
        {
            if (!me->movespline->Finalized()) return;
            moving=false; ++leg;
        }
        if (leg==sizeof(PeiWu::ForestJi)/sizeof(PeiWu::Leg))
        { finished=true; me->DespawnOrUnsummon(5000); return; }
        if (me->GetDistance(player)>40.0f) return;
        Launch(me,PeiWu::ForestJi[leg]); moving=true;
    }
};

struct HealingAI : ScriptedAI
{
    explicit HealingAI(Creature* creature) : ScriptedAI(creature),summons(creature) { }
    SummonList summons;
    std::set<uint64> healers,attackers;
    PeiWu::HealingProgress progress;
    uint32 check=1000,attack=5000,warning=30000;
    bool running=false;
    uint32 GetData(uint32 id) const OVERRIDE { return id==1 && running ? 1 : 0; }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        return !player->GetQuestRewardStatus(29800) &&
            (player->GetQuestStatus(29799)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(29799));
    }
    void Reset() OVERRIDE
    {
        std::set<uint64> oldHealers=healers;
        healers.clear();
        for (uint64 guid:oldHealers)
            if (Creature* healer=ObjectAccessor::GetCreature(*me,guid))
                if (healer->IsSummon()) healer->DespawnOrUnsummon();
        summons.DespawnAll(); healers.clear(); attackers.clear(); progress.Reset();
        running=false; check=1000; attack=5000; warning=30000; me->SetReactState(REACT_PASSIVE);
        // Ji is the defense controller and the subsequent New Allies giver.
        // Share the defense phase with his actors and remain visible when healed.
        me->ClearPhases(false);
        me->SetPhased(544,false,true); me->SetPhased(545,true,true);
    }
    void SetGUID(uint64 guid,int32 type) OVERRIDE
    {
        if (type==1) healers.insert(guid);
    }
    void JustSummoned(Creature* actor) OVERRIDE
    {
        summons.Summon(actor);
        if (actor->GetEntry()==60858) attackers.insert(actor->GetGUID());
        else healers.insert(actor->GetGUID());
    }
    void SummonedCreatureDespawn(Creature* actor) OVERRIDE
    {
        healers.erase(actor->GetGUID()); attackers.erase(actor->GetGUID()); summons.Despawn(actor);
    }
    void SummonedCreatureDies(Creature* actor,Unit*) OVERRIDE
    {
        healers.erase(actor->GetGUID()); attackers.erase(actor->GetGUID()); actor->DespawnOrUnsummon(2000);
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (check>diff) { check-=diff; return; } check=1000;
        me->UpdateObjectVisibility();
        std::list<Player*> players; GetPlayerListInGrid(players,me,100);
        players.remove_if([this](Player* p) { return !HasQuest(p,29799) ||
            p->GetQuestStatus(29799)!=QUEST_STATUS_INCOMPLETE || !p->CanSeeOrDetect(me); });
        if (players.empty())
        {
            if (running) Reset();
            return;
        }
        if (!running)
        {
            running=true;
            // Use the captured defenders already at the wound before adding
            // any missing initial helpers; do not duplicate their world spawns.
            std::list<Creature*> initial;
            for (uint32 entry:{60878u,60834u}) GetCreatureListWithEntryInGrid(initial,me,entry,45.0f);
            for (Creature* healer:initial)
                if (healer->IsAlive() && healer->GetHealth() && !healer->IsSummon())
                { healers.insert(healer->GetGUID()); healer->AI()->DoAction(1); }
            for (unsigned i=uint32(healers.size());i<2;++i)
                if (Creature* healer=me->SummonCreature(i ? 60834 : 60878,243.0f+10*i,3951.0f,
                    me->GetPositionZ(),1.37f,TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN,2000))
                    healer->AI()->DoAction(1);
        }
        unsigned channeling=0;
        for (auto it=healers.begin();it!=healers.end();)
        {
            Creature* healer=ObjectAccessor::GetCreature(*me,*it);
            if (!healer || !healer->IsAlive()) { it=healers.erase(it); continue; }
            if (!healer->IsInCombat() && healer->IsWithinDistInMap(me,35) &&
                healer->GetUInt32Value(UNIT_FIELD_CHANNEL_SPELL)==(healer->GetEntry()==60878 ? 117784u : 117932u) &&
                (healer->HasAura(117784) || healer->HasAura(117932))) ++channeling;
            ++it;
        }
        bool complete=progress.Advance(1000,channeling);
        for (Player* player:players)
        {
            if (!player->HasAura(117783)) player->CastSpell(player,117783,true);
            player->SetPower(POWER_ALTERNATE_POWER,progress.Power());
            if (complete) { player->RemoveAurasDueToSpell(117783); player->KilledMonsterCredit(56011); }
        }
        if (complete) { Reset(); return; }
        if (warning>1000) warning-=1000;
        else
        {
            warning=100000;
            for (Player* player:players) Say(me,player,"There are healers under some of the wreckage!  Get them free.");
        }
        if (attack>1000) { attack-=1000; return; } attack=7500;
        for (auto it=attackers.begin();it!=attackers.end();)
        {
            Creature* enemy=ObjectAccessor::GetCreature(*me,*it);
            if (!enemy || !enemy->IsAlive()) it=attackers.erase(it); else ++it;
        }
        if (healers.empty() || attackers.size()>=5) return;
        auto it=healers.begin(); std::advance(it,urand(0,uint32(healers.size()-1)));
        if (Creature* target=ObjectAccessor::GetCreature(*me,*it))
        {
            float x=urand(0,1) ? 215.0f : 290.0f;
            float z=x==215.0f ? 71.4f : 86.7f;
            if (Creature* enemy=me->SummonCreature(60858,x,3951.0f,z,0,
                TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN,2000)) enemy->AI()->AttackStart(target);
        }
    }
};

struct HealerAI : ScriptedAI
{
    explicit HealerAI(Creature* creature) : ScriptedAI(creature) { }
    bool rescued=false,arrived=false;
    uint32 check=500;
    uint32 HealSpell() const { return me->GetEntry()==60878 ? 117784 : 117932; }
    void Reset() OVERRIDE
    {
        // Start the wound-only channel after recruitment and arrival.
        me->RemoveAurasDueToSpell(117784); me->RemoveAurasDueToSpell(117932);
        me->SetReactState(REACT_PASSIVE);
    }
    void DoAction(int32 action) OVERRIDE
    {
        if (action!=1 || rescued) return;
        rescued=true; me->SetReactState(REACT_PASSIVE); me->SetWalk(false);
        me->ClearPhases(false); me->SetPhased(544,true,true);
        me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_STUNNED);
        me->ClearUnitState(UNIT_STATE_STUNNED);
        float x=frand(233,265),y=frand(3949,3962),z=66.0f;
        me->UpdateGroundPositionZ(x,y,z);
        me->GetMotionMaster()->MovePoint(1,x,y,z);
    }
    void MovementInform(uint32 type,uint32 id) OVERRIDE
    {
        if (type==POINT_MOTION_TYPE && id==1) { arrived=true; me->SetFacingTo(1.37f); }
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (check>diff) { check-=diff; return; } check=500;
        bool safe=PeiWu::ResumeWoundHealing(*me);
        if (!rescued)
        {
            if (me->GetHealth() && safe)
                if (Creature* controller=me->FindNearestCreature(57739,90,true))
                    if (controller->AI()->GetData(1))
                    { controller->AI()->SetGUID(me->GetGUID(),1); DoAction(1); }
            return;
        }
        if (!safe)
        {
            me->InterruptNonMeleeSpells(false,HealSpell());
            me->RemoveAurasDueToSpell(HealSpell());
            return;
        }
        if (arrived && !me->IsNonMeleeSpellCasted(false)) me->CastSpell(me,HealSpell(),false);
    }
};

// These native channels include a self-stun. The general stun handler calls
// CastStop(), cancelling the channel that applied it. Keep the healers rooted
// without interrupting their own spell; hostile control effects stay normal.
class HealingChannel : public SpellScriptLoader
{
public:
    HealingChannel() : SpellScriptLoader("spell_pei_wu_healing_channel") { }
    class ChannelAura : public AuraScript
    {
        PrepareAuraScript(ChannelAura);
        bool Load() OVERRIDE
        {
            return GetCasterGUID()==GetUnitOwner()->GetGUID() &&
                ((GetId()==117784 && GetUnitOwner()->GetEntry()==60878) ||
                 (GetId()==117932 && GetUnitOwner()->GetEntry()==60834));
        }
        void Apply(AuraEffect const*,AuraEffectHandleModes)
        {
            PreventDefaultAction();
            GetTarget()->SetControlled(true,UNIT_STATE_ROOT);
        }
        void Remove(AuraEffect const*,AuraEffectHandleModes)
        {
            PreventDefaultAction();
            GetTarget()->SetControlled(false,UNIT_STATE_ROOT);
        }
        void Register() OVERRIDE
        {
            OnEffectApply += AuraEffectApplyFn(ChannelAura::Apply,EFFECT_1,SPELL_AURA_MOD_STUN,AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(ChannelAura::Remove,EFFECT_1,SPELL_AURA_MOD_STUN,AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new ChannelAura(); }
};

class HealingBlackout : public SpellScriptLoader
{
public:
    HealingBlackout() : SpellScriptLoader("spell_pei_wu_healing_blackout") { }
    class BlackoutAura : public AuraScript
    {
        PrepareAuraScript(BlackoutAura);
        void Finish(AuraEffect const*,AuraEffectHandleModes)
        {
            Player* player=GetTarget()->ToPlayer();
            if (GetTargetApplication()->GetRemoveMode()==AURA_REMOVE_BY_EXPIRE &&
                player && player->IsAlive() && player->GetMapId()==860 &&
                player->GetQuestRewardStatus(29799))
                player->CastSpell(player,117790,true);
        }
        void Register() OVERRIDE
        {
            AfterEffectRemove += AuraEffectRemoveFn(BlackoutAura::Finish,EFFECT_0,SPELL_AURA_DUMMY,AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new BlackoutAura(); }
};

class HealingScene : public SpellScriptLoader
{
public:
    HealingScene() : SpellScriptLoader("spell_pei_wu_healing_scene") { }
    class SceneAura : public AuraScript
    {
        PrepareAuraScript(SceneAura);
        bool Load() OVERRIDE { return GetUnitOwner()->GetTypeId()==TypeID::TYPEID_PLAYER; }
        void Begin(AuraEffect const*,AuraEffectHandleModes)
        {
            Player* player=GetTarget()->ToPlayer();
            player->SetControlled(true,UNIT_STATE_ROOT);
            ObjectGuid transport=player->GetTransGUID();
            // Use the existing HandlePlayScene packet layout. The original
            // 18019 packet 340952 supplies scene 102, flags 9 and package 26.
            // Keep its anchor so accepting from another side of Ji cannot
            // move the cinematic camera into the surrounding terrain.
            WorldPacket data(SMSG_PLAY_SCENE,48);
            data << float(3930.604f) << float(65.82765f) << float(249.254f);
            data.WriteBit(false); // playback flags present
            data.WriteBit(false); // instance present
            data.WriteBit(false); // orientation present
            data.WriteBit(false); // scene present
            data.WriteBit(false); // package present
            data.WriteBit(true);
            data.WriteGuidMask(transport,3,2,6,4,7,1,5,0);
            data.FlushBits();
            data.WriteGuidBytes(transport,6,3,5,4,1,2,0,7);
            data << uint32(9) << float(0.5686916f) << uint32(102) << uint32(1) << uint32(26);
            player->GetSession()->SendPacket(&data);
        }
        void Finish(AuraEffect const*,AuraEffectHandleModes)
        {
            GetTarget()->SetControlled(false,UNIT_STATE_ROOT);
        }
        void Register() OVERRIDE
        {
            AfterEffectApply += AuraEffectApplyFn(SceneAura::Begin,EFFECT_1,SPELL_AURA_DUMMY,AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(SceneAura::Finish,EFFECT_1,SPELL_AURA_DUMMY,AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new SceneAura(); }
};

struct TrappedHealerAI : ScriptedAI
{
    explicit TrappedHealerAI(Creature* creature) : ScriptedAI(creature) { }
    bool claimed=false;
    void Reset() OVERRIDE { claimed=false; me->SetFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK); }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return HasQuest(player,29799); }
    bool CanSpellClick(Player const* player) const OVERRIDE
    {
        return !claimed && HasQuest(player,29799) && player->GetQuestStatus(29799)==QUEST_STATUS_INCOMPLETE;
    }
    void OnSpellClick(Unit* clicker,bool& result) OVERRIDE
    {
        result=false; Player* player=clicker->ToPlayer();
        if (!CanSpellClick(player) ||
            !me->IsWithinDistInMap(player,6) || !me->IsWithinLOSInMap(player) || !PeiWu::ResumeWoundHealing(*me)) return;
        Creature* controller=me->FindNearestCreature(57739,140,true);
        if (!controller) return;
        uint32 entry=PeiWu::WoundHealerFor(me->GetEntry());
        Creature* healer=me->SummonCreature(entry,*me,TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN,2000);
        if (!healer) return;
        claimed=true; me->RemoveFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
        Say(healer,player,"Thank you for the help. I'll go help with the wound.");
        controller->AI()->SetGUID(healer->GetGUID(),1); healer->AI()->DoAction(1);
        me->DespawnOrUnsummon(1); result=true;
    }
};

struct FleshripperAI : ScriptedAI
{
    explicit FleshripperAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 rip=5000;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        if (summoner && summoner->GetEntry()==57739)
        { me->ClearPhases(false); me->SetPhased(544,true,true); }
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim()) return;
        if (rip>diff) rip-=diff;
        else { rip=8000; me->CastSpell(me->GetVictim(),128533,false); }
        DoMeleeAttackIfReady();
    }
};

struct SailorAI : ScriptedAI
{
    explicit SailorAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 carrier=0;
    uint32 check=500;
    bool rescued=false;
    PeiWu::BoardingWait boarding;
    void Reset() OVERRIDE
    {
        carrier=0; rescued=false; check=500; boarding.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->CastSpell(me,130966,true);
        PeiWu::SetInjuredSailorState(*me);
    }
    bool CanSpellClick(Player const* player) const OVERRIDE
    {
        return !carrier && !rescued && HasQuest(player,29794) &&
            player->GetQuestStatus(29794)==QUEST_STATUS_INCOMPLETE;
    }
    void OnSpellClick(Unit* clicker,bool& result) OVERRIDE
    {
        result=false; Player* player=clicker->ToPlayer();
        if (!CanSpellClick(player) ||
            player->GetVehicle() || player->GetVehicleKit() || !me->IsWithinDistInMap(player,5) ||
            !me->IsWithinLOSInMap(player)) return;
        player->CastSpell(player,129340,true);
        if (!player->GetVehicleKit()) return;
        carrier=player->GetGUID();
        boarding.Begin();
        PeiWu::ClearInjuredSailorState(*me); me->EnterVehicle(player,0);
        // EnterVehicle schedules VehicleJoinEvent; the passenger attaches on
        // a later unit update, not before this interaction returns.
        result=true;
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!carrier || rescued) return;
        Player* player=ObjectAccessor::GetPlayer(*me,carrier);
        if (boarding.Pending())
        {
            if (!HasQuest(player,29794) || !player->HasAura(129340) || !player->GetVehicleKit())
            {
                me->ExitVehicle(); if (player) player->RemoveAurasDueToSpell(129340);
                Reset(); return;
            }
            PeiWu::BoardingResult state=boarding.Advance(diff,me->GetVehicleBase()==player);
            if (state==PeiWu::BoardingResult::Waiting) return;
            if (state==PeiWu::BoardingResult::TimedOut)
            {
                player->RemoveAurasDueToSpell(129340); Reset(); return;
            }
        }
        if (check>diff) { check-=diff; return; } check=500;
        if (!HasQuest(player,29794) || !player->HasAura(129340) || me->GetVehicleBase()!=player)
        {
            me->ExitVehicle(); if (player) player->RemoveAurasDueToSpell(129340);
            me->DespawnOrUnsummon(1); return;
        }
        if (player->GetExactDist2d(240.71f,3843.14f)>12 ||
            std::fabs(player->GetPositionZ()-73.5f)>6) return;
        rescued=true; me->ExitVehicle(); player->RemoveAurasDueToSpell(129340);
        player->KilledMonsterCredit(55999); me->SetStandState(UNIT_STAND_STATE_STAND);
        Say(me,player,"Thank you for the timely rescue, hero.");
        me->GetMotionMaster()->MovePoint(1,241.5f,3838.0f,73.5f);
        me->DespawnOrUnsummon(8000); carrier=0;
    }
};

struct CampJiAI : ScriptedAI
{
    explicit CampJiAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 poll=1000;
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        if (me->GetEntry()==56418)
            // This Ji both offers and receives the healing quest. Keep him
            // through its active and complete states; the healed-phase Ji
            // takes over only after the player has received the reward.
            return (player->GetQuestStatus(30767)==QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(30767)) &&
                !player->GetQuestRewardStatus(29799);
        bool engineer=player->GetQuestStatus(30589)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(30589);
        if (me->GetHomePosition().GetPositionY()<3800)
            return !engineer && !Own(player,59988) && !Own(player,60900);
        return engineer && !player->GetQuestRewardStatus(29796);
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (poll>diff) { poll-=diff; return; } poll=1000;
        me->UpdateObjectVisibility();
    }
};

class Actor : public CreatureScript
{
public:
    Actor() : CreatureScript("npc_pei_wu_story") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        switch (creature->GetEntry())
        {
            case 55999:return new SailorAI(creature);
            case 55942:case 56418:return new CampJiAI(creature);
            case 57739:return new HealingAI(creature);
            case 60878:case 60834:return new HealerAI(creature);
            case 60770:case 60877:return new TrappedHealerAI(creature);
            case 60858:return new FleshripperAI(creature);
            case 60900:return new ForestJiAI(creature);
        }
        return new ScriptedAI(creature);
    }
};

class Supplies : public GameObjectScript
{
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool CanInteractWith(Player const* player) const OVERRIDE
        {
            uint32 item=go->GetEntry()==209792 ? 74955 : go->GetEntry()==209793 ? 74958 : 80806;
            return player && player->IsAlive() && player->HasQuestForItem(item);
        }
    };
public:
    Supplies() : GameObjectScript("go_pei_wu_supplies") { }
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
    bool OnGossipHello(Player* player,GameObject* object) OVERRIDE
    {
        return !object->AI()->CanInteractWith(player);
    }
};

class Population : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        uint32 poll=1000;
        void MoveInLineOfSight(Unit*) OVERRIDE { }
        void AttackStart(Unit*) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            bool healed=player->GetQuestRewardStatus(29799);
            bool wound=healed || player->GetQuestStatus(30767)==QUEST_STATUS_COMPLETE ||
                player->GetQuestRewardStatus(30767) || player->GetQuestStatus(29799)!=QUEST_STATUS_NONE;
            return PeiWu::PopulationVisible(5,wound,healed);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (poll>diff) { poll-=diff; return; } poll=1000;
            me->UpdateObjectVisibility();
        }
    };
public:
    Population() : CreatureScript("npc_pei_wu_population") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class Story : public PlayerScript
{
    struct State { uint32 poll=0,introTime=0; unsigned introBeat=0; bool jiFinished=false,intro=false; };
    std::unordered_map<uint64,State> states;
    void SyncPhases(Player* player)
    {
        bool healed=player->GetQuestRewardStatus(29799);
        bool exploded=healed || player->GetQuestStatus(30767)==QUEST_STATUS_COMPLETE ||
            player->GetQuestRewardStatus(30767) || player->GetQuestStatus(29799)!=QUEST_STATUS_NONE;
        bool wreck=exploded || player->GetQuestStatus(30589)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(30589);
        bool island=player->GetMapId()==860;
        bool changed=player->SetPhased(543,false,island && wreck && !exploded);
        changed|=player->SetPhased(544,false,island && exploded && !healed);
        changed|=player->SetPhased(545,false,island && healed);
        if (changed)
        {
            player->GetSession()->SendSetPhaseShift(player->GetPhases(),player->GetTerrainSwaps(),player->GetWorldMapSwaps());
            player->UpdateObjectVisibility();
        }
        if (player->HasAura(117783) && (!HasQuest(player,29799) ||
            player->GetExactDist2d(249.59f,3943.41f)>110.0f)) player->RemoveAurasDueToSpell(117783);
        if (player->HasAura(129340) && !HasQuest(player,29794)) player->RemoveAurasDueToSpell(129340);
    }
public:
    Story() : PlayerScript("player_pei_wu_story") { }
    void OnLogin(Player* player,bool) OVERRIDE { SyncPhases(player); }
    void OnMapChanged(Player* player) OVERRIDE { SyncPhases(player); }
    void OnQuestAdd(Player* player,Quest const*) OVERRIDE { SyncPhases(player); }
    void OnQuestReward(Player* player,Quest const*,Object*) OVERRIDE { SyncPhases(player); }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnUpdate(Player* player,uint32 diff) OVERRIDE
    {
        if (player->GetMapId()!=860) return;
        State& state=states[player->GetGUID()];
        if (state.poll>diff) { state.poll-=diff; return; } state.poll=1000;
        SyncPhases(player);
        if (!state.intro && player->IsAlive() && player->GetExactDist2d(410.0f,3617.0f)<30 &&
            (player->GetQuestStatus(29792)==QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29792)) &&
            !player->GetQuestRewardStatus(30589)) state.intro=true;
        if (state.intro && state.introBeat<7 && player->GetExactDist2d(410.0f,3617.0f)<60)
        {
            static uint32 const times[]={0,4025,13682,25335,34976,42620,51855};
            static uint32 const entries[]={60042,55943,60042,59986,59988,60042,59988};
            static char const* const lines[]={
                "Wei, are these friends of yours?",
                "Never met them before in my life. Pandaren don't really come in any bad flavors though.",
                "Korga Strongmane, once prisoner of the Alliance, now free and woefully unarmed tauren. Good to meet you, pandaren.",
                "The Alliance? If the crashed ship is theirs, we need to contact them. Jojo, would you come with me?",
                "We need to dislodge that ship, Korga.  If we help your crewmates, can you help us?",
                "Gladly, my new friend. Our engineer is still in the wilds though - we'll need to rescue him first.",
                "Well, we've got a master person-finder here, eh $p?  We're on it."};
            while (state.introBeat<7 && state.introTime>=times[state.introBeat])
            {
                uint32 entry=entries[state.introBeat];
                Creature* actor=Own(player,entry);
                if (!actor) actor=player->FindNearestCreature(entry==59988 ? 55942 : entry==59986 ? 55941 : entry,80,true);
                Say(actor,player,lines[state.introBeat++]);
            }
            state.introTime+=1000;
        }
        if (!HasQuest(player,30589)) state.jiFinished=false;
        if (HasQuest(player,30589) && !state.jiFinished && player->GetExactDist2d(424.71f,3635.59f)<30 && !Own(player,60900))
        {
            player->SummonCreature(60900,424.71f,3635.59f,92.70f,2.49843f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN,600000);
            state.jiFinished=true;
        }
    }
};
}
void AddSC_pei_wu_forest()
{
    new Actor();
    new Supplies();
    new Population();
    new Story();
    new HealingChannel();
    new HealingBlackout();
    new HealingScene();
}
