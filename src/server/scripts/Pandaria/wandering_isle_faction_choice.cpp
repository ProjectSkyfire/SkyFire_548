/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "PandarenFactionChoice.h"
#include "QuestDef.h"
#include "ObjectAccessor.h"
#include "MapManager.h"
#include "Chat.h"
#include "GossipDef.h"
#include <map>
#include <set>

namespace
{
struct Protection
{
    uint32 ownedFlags;
    bool ownedRoot;
};
std::map<uint64, Protection> protections;

void ReleaseProtection(Player* player)
{
    auto it = protections.find(player->GetGUID());
    if (it == protections.end())
        return;
    player->RemoveFlag(UNIT_FIELD_FLAGS, it->second.ownedFlags);
    if (it->second.ownedRoot)
        player->SetControlled(false, UNIT_STATE_ROOT);
    protections.erase(it);
}

bool Transfer(Player* player)
{
    PandarenFate::Destination const* destination=PandarenFate::ForRace(player->getRace());
    if (!destination || player->GetMapId()!=860 ||
        player->GetQuestStatus(PandarenFate::Quest)!=QUEST_STATUS_COMPLETE) return false;
    WorldLocation location(destination->map,destination->x,destination->y,destination->z,destination->o);
    uint32 zone=0,area=0;
    sMapMgr->GetZoneAndAreaId(zone,area,location.GetMapId(),location.GetPositionX(),location.GetPositionY(),location.GetPositionZ());
    if (!player->TeleportTo(location)) return false;
    player->SetHomebind(location,area);
    player->SaveToDB();
    return true;
}

class FactionMaster : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        struct State
        {
            uint32 elapsed=0;
            unsigned line=0;
            bool departure=false,readyToTravel=false;
            PandarenFate::Departure clock;
        };
        std::map<uint64,State> states;
        uint32 GetData(uint32 id) const OVERRIDE { return id==PandarenFate::ControllerReady ? 1 : 0; }
        void SetGUID(uint64 guid,int32 action) OVERRIDE
        {
            if (action==PandarenFate::BeginIntro) states.emplace(guid,State());
            if (action==PandarenFate::BeginDeparture)
            {
                State& state=states[guid];state=State();state.departure=true;
                if (Player* player=ObjectAccessor::FindPlayer(guid))
                {
                    uint32 flags=UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_PACIFIED;
                    protections.emplace(guid, Protection{flags & ~player->GetUInt32Value(UNIT_FIELD_FLAGS),
                        !player->HasUnitState(UNIT_STATE_ROOT)});
                    player->SetFlag(UNIT_FIELD_FLAGS,flags);
                    player->SetControlled(true,UNIT_STATE_ROOT);
                }
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            for (auto it=states.begin();it!=states.end();)
            {
                Player* player=ObjectAccessor::FindPlayer(it->first);
                if (!player || !player->IsInWorld()) { it=states.erase(it);continue; }
                State& state=it->second;
                if (state.departure)
                {
                    if (player->GetMapId()!=860 || !player->IsAlive())
                    {
                        ReleaseProtection(player);
                        it=states.erase(it);
                        continue;
                    }
                    PandarenFate::DepartureEvent event=state.clock.Advance(diff);
                    if (event==PandarenFate::DepartureEvent::Movie) player->SendMovieStart(116);
                    if (event==PandarenFate::DepartureEvent::Travel) state.readyToTravel=true;
                    if (state.readyToTravel)
                    {
                        ReleaseProtection(player);
                        if (Transfer(player)) { it=states.erase(it);continue; }
                    }
                }
                else if (player->getRace()!=RACE_PANDAREN_NEUTRAL || player->GetMapId()!=860 ||
                    player->GetQuestStatus(PandarenFate::Quest)!=QUEST_STATUS_INCOMPLETE)
                { it=states.erase(it);continue; }
                else if (me->IsWithinDistInMap(player,40))
                {
                    // Original build-18019 lead-in, starting with quest acceptance.
                    static uint32 const times[]={0,9641,20904,28142,35365,45802};
                    static uint32 const actors[]={56013,56013,57721,56013,57720,56013};
                    static char const* const lines[]={
                        "You've all accomplished a great thing in saving Shen-zin Su. You do us all proud.",
                        "It seems your journeys are not done. These new allies of ours come from a broken world that could use our help.",
                        "Master Shang Xi, I would like to accompany the Alliance back to their home.",
                        "What of you, Ji? Will you join the Horde in their journey back?",
                        "Yes... perhaps that is for the best. I like what I've seen of them, and it sounds as though their world could use my help.",
                        "And you, my young student? Where will you go?"};
                    while (state.line<6 && state.elapsed>=times[state.line])
                    {
                        Creature* actor=actors[state.line]==56013 ? me : me->FindNearestCreature(actors[state.line],35,true);
                        if (actor)
                        {
                            WorldPacket packet;
                            ChatHandler::BuildChatPacket(packet,ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,actor,player,lines[state.line]);
                            player->SendDirectMessage(&packet);
                        }
                        ++state.line;
                    }
                    state.elapsed+=diff;
                }
                ++it;
            }
        }
    };
public:
    FactionMaster() : CreatureScript("npc_wandering_isle_faction_master") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnQuestAccept(Player* player,Creature* creature,Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==PandarenFate::Quest) creature->AI()->SetGUID(player->GetGUID(),PandarenFate::BeginIntro);
        return false;
    }
    bool OnGossipHello(Player* player,Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(13726);
        if (creature->IsQuestGiver()) player->PrepareQuestMenu(creature->GetGUID());
        if (PandarenFate::Eligible(player->IsAlive(),player->GetMapId(),player->getRace(),
            player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_INCOMPLETE,0))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I'm ready to decide.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->PlayerTalkClass->SendGossipMenu(19723,creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player,Creature* creature,uint32 sender,uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 &&
            PandarenFate::Eligible(player->IsAlive(),player->GetMapId(),player->getRace(),
                player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_INCOMPLETE,0) &&
            player->IsWithinDistInMap(creature,15) && player->IsWithinLOSInMap(creature) && player->CanSeeOrDetect(creature))
            player->ShowNeutralPlayerFactionSelectUI();
        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }
};

class FactionGuide : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            unsigned race=me->GetEntry()==60566 ? RACE_PANDAREN_ALLIANCE : RACE_PANDAREN_HORDE;
            return player->getRace()==race && (player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_COMPLETE ||
                player->GetQuestRewardStatus(PandarenFate::Quest));
        }
    };
public:
    FactionGuide() : CreatureScript("npc_wandering_isle_faction_guide") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class FactionRecovery : public PlayerScript
{
    std::set<uint64> pending;
public:
    FactionRecovery() : PlayerScript("player_wandering_isle_faction_recovery") { }
    void OnLogin(Player* player,bool) OVERRIDE { pending.insert(player->GetGUID()); }
    void OnLogout(Player* player) OVERRIDE
    {
        ReleaseProtection(player);
        pending.erase(player->GetGUID());
    }
    void OnMapChanged(Player* player) OVERRIDE
    {
        if (player->GetMapId()!=860) ReleaseProtection(player);
    }
    void OnUpdate(Player* player,uint32) OVERRIDE
    {
        if (!pending.count(player->GetGUID()) || !player->IsInWorld()) return;
        if (player->GetMapId()==860 && player->IsAlive())
        {
            if (PandarenFate::ForRace(player->getRace()) && player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_COMPLETE)
            { if (!Transfer(player)) return; }
            else if (player->getRace()==RACE_PANDAREN_NEUTRAL && player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_INCOMPLETE)
            {
                Creature* master=player->FindNearestCreature(56013,30,true);
                if (!master) return;
                master->AI()->SetGUID(player->GetGUID(),PandarenFate::BeginIntro);
            }
        }
        pending.erase(player->GetGUID());
    }
};
}
void AddSC_wandering_isle_faction_choice()
{
    new FactionMaster();new FactionGuide();new FactionRecovery();
}
