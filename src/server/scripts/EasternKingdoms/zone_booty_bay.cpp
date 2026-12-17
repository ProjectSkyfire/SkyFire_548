/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "BootyBayQuestPolicy.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SmartAI.h"
#include "Player.h"
#include "Creature.h"
#include "GameObject.h"
#include "ObjectAccessor.h"
#include "MotionMaster.h"
#include "QuestDef.h"
#include "SpellScript.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include <cmath>
#include <map>
#include <mutex>

// Quest behavior references:
// https://www.wowhead.com/mop-classic/quest=26595/kill-collect
// https://www.wowhead.com/mop-classic/quest=26630/looks-like-a-tauren-pirate-to-me
// https://www.wowhead.com/mop-classic/quest=26697/the-final-voyage-of-the-brashtide
// https://www.wowhead.com/mop-classic/quest=26703/bloodsails-end
namespace BootyBay
{
    uint32 constexpr Phase = 239;
    uint32 constexpr Bomb = 81885;
    uint32 constexpr Rider = 43777;
    uint32 constexpr Firallon = 9004200;
    uint32 constexpr BombCrate = 9004200;
    uint32 constexpr Rope = 9004201;
    Position const Landing = { -14449.6f, 514.08f, 26.60f, 3.6f };
    Position const Seahorn = { -14458.1f, 488.63f, 15.21f, 3.8f };
    Position const Ship = { -15025.4f, 265.67f, 8.01f, 3.6f };
    Position const RaiderPositions[] =
    {
        {-14442.7f,454.55f,3.82f,0.0f}, {-14441.9f,481.14f,15.28f,0.0f},
        {-14437.5f,462.81f,3.98f,0.0f}, {-14451.8f,454.59f,4.13f,0.0f},
        {-14460.2f,451.20f,4.14f,0.0f}, {-14465.1f,474.93f,15.04f,0.0f},
        {-14427.2f,456.51f,15.43f,0.0f}, {-14426.8f,523.79f,5.08f,0.0f},
        {-14439.9f,453.55f,3.70f,0.0f}, {-14461.0f,502.94f,15.21f,0.0f}
    };
    // Reconstructed circuits and encounter placements use the existing harbor
    // and Bloodsail ship geometry. They are not claimed to be sniffed waypoints.
    Position const Boats[] =
    {
        {-14235.0f,565.0f,0.6f,3.0f}, {-14255.0f,610.0f,0.6f,3.0f},
        {-14300.0f,640.0f,0.6f,3.0f}, {-14355.0f,640.0f,0.6f,3.0f},
        {-14400.0f,610.0f,0.6f,3.0f}, {-14420.0f,565.0f,0.6f,3.0f}
    };

    bool Active(Player const* player, uint32 quest)
    {
        QuestStatus status = player->GetQuestStatus(quest);
        return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
    }

    bool Battle(Player const* player)
    {
        return BootyBayQuestPolicy::BattleActive(player->GetQuestRewardStatus(26678), player->GetQuestRewardStatus(26703));
    }

    bool CanTalk(Player* player, WorldObject* npc)
    {
        return player->IsAlive() && player->IsInMap(npc) && player->IsWithinDistInMap(npc, 10.0f);
    }

    uint64 Owner(Creature const* actor)
    {
        // A summoner is not a pet owner: hostile encounters must remain hostile
        // to their creator even while visibility and loot are player-specific.
        if (TempSummon const* summon=actor->ToTempSummon())
            return summon->GetSummonerGUID();
        return actor->GetOwnerGUID();
    }

    Creature* Owned(Player* player, uint32 entry, float range = 250.0f, bool aliveOnly = true)
    {
        std::list<Creature*> list;
        GetCreatureListWithEntryInGrid(list, player, entry, range);
        for (Creature* actor : list)
            if ((!aliveOnly || actor->IsAlive()) && BootyBay::Owner(actor) == player->GetGUID())
                return actor;
        return nullptr;
    }

    Creature* Spawn(Player* player, uint32 entry, Position const& where, uint32 lifetime = 300000)
    {
        return player->SummonCreature(entry, where, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, lifetime);
    }

    uint32 MenuText(Creature* npc, Player* player, uint32 menu)
    {
        return player->GetGossipTextId(menu, npc);
    }

    void QuestMenu(Player* player, Creature* npc)
    {
        player->PlayerTalkClass->ClearMenus();
        player->PrepareGossipMenu(npc, npc->GetCreatureTemplate()->GossipMenuId, true);
    }
}

// Shared encounter AI also handles the challenged debtors and Negolash.
// Ownership is enforced on damage and credit, not only on client visibility.
class npc_booty_bay_encounter : public CreatureScript
{
public:
    npc_booty_bay_encounter() : CreatureScript("npc_booty_bay_encounter") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        uint32 quest = 0;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return !BootyBay::Owner(me) || BootyBayQuestPolicy::OwnsEncounter(BootyBay::Owner(me), player->GetGUID());
        }
        void Reset() OVERRIDE
        {
            if (!me->ToTempSummon())
            {
                me->setFaction(35);
                me->SetReactState(REACT_PASSIVE);
                return;
            }
        }
        void EnterEvadeMode() OVERRIDE
        {
            if (me->ToTempSummon() && BootyBay::Owner(me)) me->DespawnOrUnsummon(100);
            else ScriptedAI::EnterEvadeMode();
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner->ToPlayer();
            if (!player) { me->DespawnOrUnsummon(); return; }
            me->SetLootRecipient(player);
            switch (me->GetEntry())
            {
                case 43376: case 43377: quest = 26595; break;
                case 1494: quest = 26602; break;
                case 43716: quest = 26699; break;
                case 43717: case 43790: quest = 26697; break;
                case 43726: quest = 26700; break;
                case BootyBay::Firallon: quest = 26703; break;
                default: me->DespawnOrUnsummon(); return;
            }
            me->setFaction(14);
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetReactState(REACT_DEFENSIVE);
            if (quest >= 26697)
            {
                me->ClearPhases();
                me->SetPhased(BootyBay::Phase, false, true);
            }
            if (me->GetEntry() == 43717 || me->GetEntry() == 43790)
            {
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetControlled(true, UNIT_STATE_ROOT);
            }
            else if (quest == 26595 || quest == 26602 || quest == 26703)
                AttackStart(player);
            me->UpdateObjectVisibility();
        }
        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            if (BootyBay::Owner(me) && who->GetGUID() == BootyBay::Owner(me) && me->IsWithinDistInMap(who, 12.0f)
                && me->GetEntry() != 43717 && me->GetEntry() != 43790)
                AttackStart(who);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!BootyBay::Owner(me) || !player || player->GetGUID() != BootyBay::Owner(me))
                damage = 0;
        }
        void JustDied(Unit* killer) OVERRIDE
        {
            Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (player && player->GetGUID() == BootyBay::Owner(me) && me->GetEntry() == BootyBay::Firallon
                && player->GetQuestStatus(26703) == QUEST_STATUS_INCOMPLETE)
            {
                player->KilledMonsterCredit(43794, me->GetGUID());
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!BootyBay::Owner(me))
                return;
            if (check <= diff)
            {
                check = 1000;
                Player* player = ObjectAccessor::GetPlayer(*me, BootyBay::Owner(me));
                if (!player || !player->IsAlive() || !player->IsInMap(me) || player->GetDistance(me) > 350.0f
                    || player->GetQuestStatus(quest) != QUEST_STATUS_INCOMPLETE)
                {
                    me->DespawnOrUnsummon(quest == 26595 ? 60000 : 1000);
                    return;
                }
            }
            else check -= diff;
            if (UpdateVictim()) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* npc) OVERRIDE
    {
        if (npc->ToTempSummon()) return true;
        if (player->GetQuestStatus(26595) == QUEST_STATUS_INCOMPLETE)
        {
            uint32 item = npc->GetEntry() == 43376 ? 59034 : 59035;
            if (!player->HasItemCount(item, 1, true))
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "MacKinley sent me to collect what you owe.", GOSSIP_SENDER_MAIN, 1001);
        }
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(npc), npc->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* npc, uint32 sender, uint32 action) OVERRIDE
    {
        player->CLOSE_GOSSIP_MENU();
        if (sender != GOSSIP_SENDER_MAIN || action != 1001 || !BootyBay::CanTalk(player, npc) || npc->ToTempSummon()
            || player->IsInCombat() || player->GetQuestStatus(26595) != QUEST_STATUS_INCOMPLETE)
            return true;
        uint32 item = npc->GetEntry() == 43376 ? 59034 : 59035;
        if (!player->HasItemCount(item, 1, true) && !BootyBay::Owned(player, npc->GetEntry(), 100.0f))
            BootyBay::Spawn(player, npc->GetEntry(), *npc);
        return true;
    }
};

class go_booty_bay_lifeboat : public GameObjectScript
{
public:
    go_booty_bay_lifeboat() : GameObjectScript("go_booty_bay_lifeboat") { }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE
    {
        if (BootyBay::CanTalk(player, object) && player->GetQuestStatus(26602) == QUEST_STATUS_INCOMPLETE
            && player->HasItemCount(59054, 1) && !BootyBay::Owned(player, 1494, 150.0f))
        {
            // Keep the source crate until quest reward, so a failed attempt can
            // be retried without inventing a replacement-item vendor.
            Position const position = {-14621.90f,148.13f,0.72f,0.99f};
            BootyBay::Spawn(player, 1494, position);
        }
        return true;
    }
};

class npc_booty_bay_story : public CreatureScript
{
public:
    npc_booty_bay_story() : CreatureScript("npc_booty_bay_story") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry()==43505)
                return !BootyBay::Owner(me) ? !player->HasItemCount(59147,1,true) : player->GetGUID()==BootyBay::Owner(me);
            if (BootyBay::Owner(me))
                return player->GetGUID() == BootyBay::Owner(me) && BootyBay::Battle(player);
            return me->GetEntry() != 2487 || !BootyBay::Battle(player);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            me->SetOwnerGUID(summoner->GetGUID());
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            if (me->GetEntry()!=43505)
            {
                me->ClearPhases();
                me->SetPhased(BootyBay::Phase, true, true);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!BootyBay::Owner(me))
            {
                if (UpdateVictim()) DoMeleeAttackIfReady();
                return;
            }
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, BootyBay::Owner(me));
            if (!player || !player->IsInMap(me) || !BootyBay::Battle(player) || player->GetDistance(me) > 400.0f)
                me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* npc) const OVERRIDE { return new AI(npc); }
    bool OnGossipHello(Player* player, Creature* npc) OVERRIDE
    {
        if (npc->GetEntry()==43505) player->PlayerTalkClass->ClearMenus();
        else BootyBay::QuestMenu(player, npc);
        if (npc->GetEntry() == 43505 && BootyBay::Active(player,26630) && !player->HasItemCount(59147,1,true))
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Bossy, Booty Bay needs your help.", GOSSIP_SENDER_MAIN, 1001);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Moo.", GOSSIP_SENDER_MAIN, 1001);
        }
        if (npc->GetEntry() == 2663 && BootyBay::Active(player,26630) && !player->HasItemCount(59148,1,true))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I need an extra-large pirate hat. Seahorn's orders.", GOSSIP_SENDER_MAIN, 1004);
        if (npc->GetEntry() == 2487 && BootyBay::Active(player,26630) && player->HasItemCount(59147,1) && player->HasItemCount(59148,1))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Here are the head and the hat, Fleet Master.", GOSSIP_SENDER_MAIN, 1005);
        player->SendPreparedGossip(npc);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* npc, uint32 sender, uint32 action) OVERRIDE
    {
        if (action < 1000) return false; // Preserve ordinary vendor/quest choices.
        player->PlayerTalkClass->ClearMenus();
        if (sender != GOSSIP_SENDER_MAIN || !BootyBay::CanTalk(player,npc) || !BootyBay::Active(player,26630))
            return true;
        if (npc->GetEntry()==43505 && action==1001)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Do the deed.>", GOSSIP_SENDER_MAIN, 1002);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "<Chicken out.>", GOSSIP_SENDER_MAIN, 1003);
            player->SEND_GOSSIP_MENU(BootyBay::MenuText(npc,player,11742),npc->GetGUID());
            return true;
        }
        if (npc->GetEntry()==43505 && action==1002 && !player->HasItemCount(59147,1,true))
        {
            // Do not kill the shared world cow for every player on the realm.
            if (player->AddItem(59147,1))
            {
                if (Creature* cow=BootyBay::Spawn(player,43505,*npc,20000))
                    cow->setDeathState(DeathState::JUST_DIED);
                npc->UpdateObjectVisibility();
            }
        }
        if (npc->GetEntry()==2663 && action==1004 && !player->HasItemCount(59148,1,true))
            player->AddItem(59148,1);
        if (npc->GetEntry()==2487 && action==1005 && player->HasItemCount(59147,1) && player->HasItemCount(59148,1))
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "You're the boss.", GOSSIP_SENDER_MAIN, 1006);
            player->SEND_GOSSIP_MENU(BootyBay::MenuText(npc,player,11745),npc->GetGUID());
            return true;
        }
        if (npc->GetEntry()==2487 && action==1006 && player->CanCompleteQuest(26630)) player->CompleteQuest(26630);
        player->CLOSE_GOSSIP_MENU();
        return true;
    }
};

class npc_booty_bay_andorhal : public CreatureScript
{
public:
    npc_booty_bay_andorhal() : CreatureScript("npc_booty_bay_andorhal") { }
    bool Eligible(Player* p, Creature* npc)
    {
        bool alliance = npc->GetEntry()==49635;
        return p->GetTeam()==(alliance ? ALLIANCE : HORDE) && BootyBay::Active(p,alliance ? 28749 : 28750);
    }
    bool OnGossipHello(Player* player, Creature* npc) OVERRIDE
    {
        BootyBay::QuestMenu(player,npc);
        if (Eligible(player,npc)) player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I am ready to travel to Andorhal.", GOSSIP_SENDER_MAIN, 1001);
        player->SendPreparedGossip(npc);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* npc, uint32 sender, uint32 action) OVERRIDE
    {
        player->CLOSE_GOSSIP_MENU();
        if (sender==GOSSIP_SENDER_MAIN && action==1001 && Eligible(player,npc) && BootyBay::CanTalk(player,npc)
            && !player->IsInCombat() && !player->GetVehicleBase())
        {
            // Destination points are supplied by the pending migration.
            player->CastSpell(player,npc->GetEntry()==49635 ? 92580 : 92581,true);
        }
        return true;
    }
};

// Keep the ordinary pirate's existing SmartAI outside the assault. The private
// finale actor replaces him only for the player currently in the battle story.
class npc_booty_bay_firallon : public CreatureScript
{
public:
    npc_booty_bay_firallon() : CreatureScript("npc_booty_bay_firallon") { }
    struct AI : SmartAI
    {
        explicit AI(Creature* creature) : SmartAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !BootyBay::Battle(player); }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_booty_bay_wind_rider : public CreatureScript
{
public:
    npc_booty_bay_wind_rider() : CreatureScript("npc_booty_bay_wind_rider") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        uint64 owner = 0;
        uint32 quest = 0, elapsed = 0, timer = 1000, point = 0;
        bool boarded = false, finished = false, exitPending = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return player->GetGUID()==owner; }
        void OnCharmed(bool) OVERRIDE { }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player=summoner->ToPlayer();
            if (!player) { me->DespawnOrUnsummon();return; }
            owner=player->GetGUID();me->SetOwnerGUID(owner);
            quest=player->GetQuestStatus(26703)==QUEST_STATUS_INCOMPLETE ? 26703 : 26697;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetCanFly(true);me->SetDisableGravity(true);me->SetWalk(false);
            me->SetSpeed(MOVE_FLIGHT,2.0f);
            me->ClearPhases();me->SetPhased(BootyBay::Phase,false,true);
        }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        void PassengerBoarded(Unit* passenger,int8,bool apply) OVERRIDE
        {
            if (passenger->GetGUID()!=owner || finished) return;
            if (apply) { boarded=true;timer=1000; }
            else exitPending=true;
        }
        void GetPassengerExitPosition(Unit* passenger,int8,Position& position) OVERRIDE
        {
            if (passenger->GetGUID()==owner) position=BootyBay::Landing;
        }
        void Finish(bool ship)
        {
            if (finished) return;
            finished=true;
            if (Player* player=ObjectAccessor::GetPlayer(*me,owner))
            {
                Position const& destination=ship ? BootyBay::Ship : BootyBay::Landing;
                if (player->GetVehicleBase()==me) player->ExitVehicle(&destination);
                player->SetClientControl(player,1);
                if (player->IsAlive() && player->IsInMap(me))
                    player->NearTeleportTo(destination.GetPositionX(),destination.GetPositionY(),destination.GetPositionZ(),destination.GetOrientation());
                if (ship && player->GetQuestStatus(26703)==QUEST_STATUS_INCOMPLETE && !BootyBay::Owned(player,BootyBay::Firallon,120.0f))
                    BootyBay::Spawn(player,BootyBay::Firallon,BootyBay::Ship);
            }
            summons.DespawnAll();me->DespawnOrUnsummon(100);
        }
        void SpawnBombingTargets(Player* player)
        {
            for (Position const& boat : BootyBay::Boats)
            {
                if (Creature* target=BootyBay::Spawn(player,43790,boat,360000)) summons.Summon(target);
                for (uint32 i=0;i<15;++i)
                {
                    Position p=boat;p.m_positionX+=(int(i%5)-2)*1.2f;p.m_positionY+=(int(i/5)-1)*1.2f;p.m_positionZ+=1.3f;
                    if (Creature* crew=BootyBay::Spawn(player,43717,p,360000)) summons.Summon(crew);
                }
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished) return;
            elapsed+=diff;
            Player* player=ObjectAccessor::GetPlayer(*me,owner);
            if (!player || !player->IsAlive() || !BootyBay::Battle(player) || elapsed>300000 || exitPending
                || (!boarded && elapsed>5000) || (boarded && player->GetVehicleBase()!=me)
                || (player->GetQuestStatus(quest)!=QUEST_STATUS_INCOMPLETE && player->GetQuestStatus(quest)!=QUEST_STATUS_COMPLETE))
            { Finish(false);return; }
            if (!boarded) return;
            if (timer>diff) { timer-=diff;return; }
            timer=1000;
            if (quest==26697 && player->GetQuestStatus(quest)==QUEST_STATUS_COMPLETE) { Finish(false);return; }
            if (!point)
            {
                if (quest==26697) SpawnBombingTargets(player);
                Position p=BootyBay::Landing;p.m_positionZ+=25.0f;
                me->GetMotionMaster()->MovePoint(1,p,false);point=1;timer=4000;return;
            }
            if (quest==26703)
            {
                if (point==1)
                {
                    Position p=BootyBay::Ship;p.m_positionZ+=25.0f;
                    me->GetMotionMaster()->MovePoint(2,p,false);point=2;timer=45000;return;
                }
                if (me->GetDistance(BootyBay::Ship)<30.0f) Finish(true);
                return;
            }
            Position p=BootyBay::Boats[(point-1)%6];p.m_positionZ=30.0f;
            me->GetMotionMaster()->MovePoint(point++,p,false);timer=6500;
        }
    };
    CreatureAI* GetAI(Creature* npc) const OVERRIDE { return new AI(npc); }
};

class npc_booty_bay_kebok : public CreatureScript
{
public:
    npc_booty_bay_kebok() : CreatureScript("npc_booty_bay_kebok") { }
    bool Allowed(Player* p,bool finale)
    {
        bool prerequisites=finale ? BootyBayQuestPolicy::CanFinishCampaign(p->GetQuestRewardStatus(26697),p->GetQuestRewardStatus(26699),p->GetQuestRewardStatus(26700)) : p->GetQuestRewardStatus(26695);
        return BootyBayQuestPolicy::CanBoard(BootyBay::Battle(p),p->IsAlive(),p->IsInCombat(),p->GetVehicleBase()!=nullptr,
            p->GetQuestStatus(finale ? 26703 : 26697)==QUEST_STATUS_INCOMPLETE,prerequisites);
    }
    bool OnGossipHello(Player* p,Creature* npc) OVERRIDE
    {
        if (Allowed(p,false)) p->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Take me over the Brashtide attack boats.",GOSSIP_SENDER_MAIN,1001);
        if (Allowed(p,true)) p->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Take me to Fleet Master Firallon's ship.",GOSSIP_SENDER_MAIN,1002);
        p->SEND_GOSSIP_MENU(p->GetGossipTextId(npc),npc->GetGUID());return true;
    }
    bool OnGossipSelect(Player* p,Creature* npc,uint32 sender,uint32 action) OVERRIDE
    {
        p->CLOSE_GOSSIP_MENU();
        if (sender!=GOSSIP_SENDER_MAIN || (action!=1001 && action!=1002) || !BootyBay::CanTalk(p,npc) || !Allowed(p,action==1002)
            || BootyBay::Owned(p,BootyBay::Rider,100.0f)) return true;
        Position position=*p;position.m_positionZ+=1.0f;
        if (Creature* rider=BootyBay::Spawn(p,BootyBay::Rider,position,330000))
        {
            if (rider->GetVehicleKit()) p->EnterVehicle(rider,0);
            else rider->DespawnOrUnsummon();
        }
        return true;
    }
};

class spell_booty_bay_handbomb : public SpellScriptLoader
{
public:
    spell_booty_bay_handbomb() : SpellScriptLoader("spell_booty_bay_handbomb") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Explode()
        {
            Unit* caster=GetCaster();
            Player* player=caster->GetCharmerOrOwnerPlayerOrPlayerItself();
            WorldLocation const* destination=GetExplTargetDest();
            if (!player || !destination || player->GetQuestStatus(26697)!=QUEST_STATUS_INCOMPLETE || !BootyBay::Battle(player)
                || !player->GetVehicleBase() || player->GetVehicleBase()->GetEntry()!=BootyBay::Rider
                || player->GetDistance2d(destination->GetPositionX(),destination->GetPositionY())>70.0f) return;
            for (uint32 entry : {43717u,43790u})
            {
                std::list<Creature*> targets;GetCreatureListWithEntryInGrid(targets,caster,entry,100.0f);
                for (Creature* target : targets)
                    if (target->IsAlive() && BootyBay::Owner(target)==player->GetGUID()
                        && target->GetDistance2d(destination->GetPositionX(),destination->GetPositionY())<=12.0f)
                        player->Kill(target);
            }
        }
        void Register() OVERRIDE { AfterCast+=SpellCastFn(Script::Explode); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class go_booty_bay_battle_supplies : public GameObjectScript
{
public:
    go_booty_bay_battle_supplies() : GameObjectScript("go_booty_bay_battle_supplies") { }
    bool OnGossipHello(Player* player,GameObject* object) OVERRIDE
    {
        if (!BootyBay::CanTalk(player,object) || !BootyBay::Battle(player)) return true;
        if (object->GetEntry()==BootyBay::BombCrate)
        {
            if (player->GetQuestStatus(26695)==QUEST_STATUS_INCOMPLETE && !player->HasItemCount(59524,1,true)) player->AddItem(59524,1);
        }
        else if (object->GetEntry()==BootyBay::Rope && !player->IsInCombat() && !player->GetVehicleBase()
            && (BootyBay::Active(player,26700) || player->GetDistance(BootyBay::Ship)<100.0f))
        {
            Position const& destination=player->GetDistance(BootyBay::Ship)<100.0f ? BootyBay::Landing : BootyBay::Ship;
            player->NearTeleportTo(destination.GetPositionX(),destination.GetPositionY(),destination.GetPositionZ(),destination.GetOrientation());
        }
        return true;
    }
};

class player_booty_bay_battle : public PlayerScript
{
public:
    player_booty_bay_battle() : PlayerScript("player_booty_bay_battle") { }
    struct State { uint32 timer=0;bool defaultPhaseAdded=false;bool battle=false; };
    std::map<uint64,State> states;
    std::mutex mutex;
    void SyncActors(Player* p,uint32 entry,uint32 required,uint32 objective,Position const* positions,uint32 count)
    {
        std::list<Creature*> actors;GetCreatureListWithEntryInGrid(actors,p,entry,180.0f);
        uint32 alive=0;for (Creature* actor:actors) if (actor->IsAlive() && BootyBay::Owner(actor)==p->GetGUID()) ++alive;
        uint32 missing=BootyBayQuestPolicy::MissingActors(required,p->GetQuestObjectiveCounter(objective),alive);
        for (uint32 i=0;i<missing;++i) BootyBay::Spawn(p,entry,positions[(i+alive)%count]);
    }
    void OnUpdate(Player* p,uint32 diff) OVERRIDE
    {
        bool inRegion=p->GetMapId()==0 && p->GetPositionX()<-13700.0f && p->GetPositionX()>-15250.0f;
        bool battle=inRegion && BootyBay::Battle(p);
        State state;
        {
            std::lock_guard<std::mutex> lock(mutex);
            auto it=states.find(p->GetGUID());
            if (!battle && it==states.end()) return;
            State& current=states[p->GetGUID()];
            if (current.timer>diff) { current.timer-=diff;return; }
            current.timer=3000;
            if (battle && !current.battle) current.defaultPhaseAdded=!p->HasPhaseList(169);
            current.battle=battle;state=current;
            if (!battle) states.erase(p->GetGUID());
        }
        if (!battle)
        {
            p->SetPhased(BootyBay::Phase,false,false);
            if (state.defaultPhaseAdded) p->SetPhased(169,false,false);
            p->UpdateObjectVisibility();return;
        }
        p->SetPhased(169,false,true);p->SetPhased(BootyBay::Phase,false,true);
        if (!p->IsAlive()) return;
        if (p->GetDistance(BootyBay::Seahorn)<160.0f && !BootyBay::Owned(p,2487,250.0f)) BootyBay::Spawn(p,2487,BootyBay::Seahorn);
        if (p->GetQuestStatus(26699)==QUEST_STATUS_INCOMPLETE && p->GetDistance(BootyBay::Seahorn)<140.0f)
            SyncActors(p,43716,10,267294,BootyBay::RaiderPositions,10);
        if (p->GetQuestStatus(26700)==QUEST_STATUS_INCOMPLETE && p->GetDistance(BootyBay::Ship)<150.0f)
        {
            Position positions[8];
            for (uint32 i=0;i<8;++i) { positions[i]=BootyBay::Ship;positions[i].m_positionX+=(int(i%4)-1)*2.0f;positions[i].m_positionY+=(int(i/4)-1)*3.0f; }
            SyncActors(p,43726,8,266761,positions,8);
        }
        if (p->GetQuestStatus(26703)==QUEST_STATUS_INCOMPLETE && p->GetDistance(BootyBay::Ship)<100.0f
            && BootyBayQuestPolicy::CanFinishCampaign(p->GetQuestRewardStatus(26697),p->GetQuestRewardStatus(26699),p->GetQuestRewardStatus(26700))
            && !BootyBay::Owned(p,BootyBay::Firallon,180.0f))
            BootyBay::Spawn(p,BootyBay::Firallon,BootyBay::Ship);
        // The final kill has native credit, not a timer-based auto-complete.
        if (p->GetQuestStatus(26703)==QUEST_STATUS_COMPLETE && p->GetDistance(BootyBay::Ship)<120.0f && !p->IsInCombat())
        {
            p->CastSpell(p,81912,true);
            p->NearTeleportTo(BootyBay::Landing.GetPositionX(),BootyBay::Landing.GetPositionY(),BootyBay::Landing.GetPositionZ(),BootyBay::Landing.GetOrientation());
        }
        p->UpdateObjectVisibility();
    }
    void OnLogout(Player* p) OVERRIDE
    {
        std::lock_guard<std::mutex> lock(mutex);
        auto it=states.find(p->GetGUID());if (it==states.end()) return;
        p->SetPhased(BootyBay::Phase,false,false);
        if (it->second.defaultPhaseAdded) p->SetPhased(169,false,false);
        states.erase(it);
    }
};

void AddSC_booty_bay()
{
    new npc_booty_bay_encounter();
    new go_booty_bay_lifeboat();
    new npc_booty_bay_story();
    new npc_booty_bay_andorhal();
    new npc_booty_bay_firallon();
    new npc_booty_bay_wind_rider();
    new npc_booty_bay_kebok();
    new spell_booty_bay_handbomb();
    new go_booty_bay_battle_supplies();
    new player_booty_bay_battle();
}
