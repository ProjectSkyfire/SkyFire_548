/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

// Dialogue, movement legs and spell cadence use the original 18019 capture.
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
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
            case 55942:return new CampJiAI(creature);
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
}
