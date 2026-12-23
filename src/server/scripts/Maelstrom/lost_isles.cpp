/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Chat.h"
#include "WorldPacket.h"
#include "Opcodes.h"
#include <map>
#include <set>

namespace LostIsles
{
    uint32 const Zone = 4720, Phase = 170, Arrival = 14239, Pods = 14001, LegacyPods = 14474;
    uint32 const Doc = 36608, Gizmo = 36600, Survivor = 34748, Gallywix = 35649;
    uint32 const NearDeath = 69010, Flippers = 68258, FlippersVisual = 68256;
    std::map<uint64, uint64> Doctors;
    std::map<uint64, std::set<uint64>> OpenedPods;

    bool InZone(Player const* player)
    {
        return player && player->IsInWorld() && player->getRace() == RACE_GOBLIN &&
            player->GetMapId() == 648 && player->GetZoneId() == Zone;
    }
    bool OnLog(Player const* player, uint32 quest)
    {
        QuestStatus status = player->GetQuestStatus(quest);
        return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
    }
    bool PodsRewarded(Player const* player)
    {
        return player->GetQuestRewardStatus(Pods) || player->GetQuestRewardStatus(LegacyPods);
    }
    uint32 ActivePods(Player const* player)
    {
        if (!InZone(player) || !player->IsAlive() || PodsRewarded(player)) return 0;
        if (player->GetQuestStatus(Pods) == QUEST_STATUS_INCOMPLETE) return Pods;
        if (player->GetQuestStatus(LegacyPods) == QUEST_STATUS_INCOMPLETE) return LegacyPods;
        return 0;
    }
    uint32 Rescued(Player const* player, uint32 questId)
    {
        if (Quest const* quest = sObjectMgr->GetQuestTemplate(questId))
            for (QuestObjective const* objective : quest->m_questObjectives)
                if (objective->Type == QUEST_OBJECTIVE_TYPE_NPC && objective->ObjectId == Survivor)
                    return player->GetQuestObjectiveCounter(objective->Id);
        return 0;
    }
    uint64 Owner(Creature const* creature)
    {
        if (TempSummon const* summon = creature->ToTempSummon()) return summon->GetSummonerGUID();
        return 0;
    }
    void SayTo(Creature* actor, Player* player, std::string const& text)
    {
        // Personal scene actors must not broadcast another player's dialogue.
        WorldPacket packet;
        ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL, actor, player, text);
        player->SendDirectMessage(&packet);
    }
    void Release(Player* player)
    {
        if (player->HasAura(NearDeath))
        {
            player->RemoveAurasDueToSpell(NearDeath);
            player->SetStandState(UNIT_STAND_STATE_STAND);
        }
    }
    void OpenPod(Player* player, GameObject* pod)
    {
        // Retail sends the pod's destruction animation before removing it.
        // This lets its client model play the break-open effect and sound.
        // Send only to the rescuer: the pod remains usable by other players.
        ObjectGuid guid = pod->GetGUID();
        WorldPacket data(SMSG_GAMEOBJECT_DESPAWN_ANIM, 8);
        data.WriteGuidMask(guid, 0, 2, 4, 1, 7, 3, 6, 5);
        data.WriteGuidBytes(guid, 0, 2, 4, 5, 7, 3, 1, 6);
        player->SendDirectMessage(&data);
    }
    void SwimHelp(Player* player)
    {
        bool enabled = InZone(player) && player->IsAlive() && player->GetQuestRewardStatus(Arrival) && !PodsRewarded(player);
        for (uint32 aura : {Flippers, FlippersVisual})
        {
            if (enabled && !player->HasAura(aura)) player->CastSpell(player, aura, true);
            if (!enabled && player->HasAura(aura)) player->RemoveAurasDueToSpell(aura);
        }
    }
    bool NeedsDoc(Player const* player)
    {
        return InZone(player) && player->IsAlive() && player->GetQuestRewardStatus(14126) &&
            !player->GetQuestRewardStatus(Arrival) && !PodsRewarded(player) &&
            !OnLog(player, Pods) && !OnLog(player, LegacyPods) &&
            player->GetExactDist2d(534.835022f, 3272.919922f) < 120.0f;
    }
    void ClearDoc(Player* player)
    {
        auto it = Doctors.find(player->GetGUID());
        if (it != Doctors.end())
        {
            uint64 guid = it->second;
            Doctors.erase(it);
            if (Creature* doc = ObjectAccessor::GetCreature(*player, guid)) doc->DespawnOrUnsummon();
        }
        Release(player);
    }
}

class npc_lost_isles_arrival_doc : public CreatureScript
{
public:
    npc_lost_isles_arrival_doc() : CreatureScript("npc_lost_isles_arrival_doc") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 elapsed = 0, stage = 0;
        bool ready = false, rewarded = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void Offer(Player* player)
        {
            LostIsles::Release(player);
            ready = true;
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            if (Quest const* quest = sObjectMgr->GetQuestTemplate(LostIsles::Arrival))
            {
                if (player->CanCompleteQuest(LostIsles::Arrival)) player->CompleteQuest(LostIsles::Arrival);
                if (player->GetQuestStatus(LostIsles::Arrival) == QUEST_STATUS_COMPLETE)
                    player->PlayerTalkClass->SendQuestGiverOfferReward(quest, me->GetGUID(), true);
            }
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!LostIsles::NeedsDoc(player)) { me->DespawnOrUnsummon(1); return; }
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            bool recovering = LostIsles::OnLog(player, LostIsles::Arrival);
            Quest const* quest = sObjectMgr->GetQuestTemplate(LostIsles::Arrival);
            if (!quest || (!recovering && !player->CanAddQuest(quest, false))) { me->DespawnOrUnsummon(1); return; }
            if (!recovering) player->AddQuest(quest, me);
            if (!LostIsles::OnLog(player, LostIsles::Arrival)) { me->DespawnOrUnsummon(1); return; }
            if (recovering) Offer(player);
            else player->CastSpell(player, LostIsles::NearDeath, true);
            me->UpdateObjectVisibility();
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (action != 1 || rewarded) return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->GetQuestRewardStatus(LostIsles::Arrival)) return;
            rewarded = true;
            elapsed = 0;
            LostIsles::Release(player);
            LostIsles::SayTo(me, player, "You made the right choice. We all owe you a great deal, " + player->GetName() + ". Try not to get yourself killed out here.");
            if (Creature* gizmo = me->FindNearestCreature(LostIsles::Gizmo, 20.0f))
                LostIsles::SayTo(gizmo, player, "Yeah, there's tons of people still trapped in the escape pods, boss. Oh, wait. I guess you're not the boss anymore. Anyways, they're all probably going to drown if you don't get them out.");
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !LostIsles::InZone(player) || !player->IsAlive() ||
                (!rewarded && !LostIsles::OnLog(player, LostIsles::Arrival)))
            {
                if (player) LostIsles::Release(player);
                me->DespawnOrUnsummon();
                return;
            }
            elapsed += diff;
            if (rewarded)
            {
                if (elapsed >= 5500) me->DespawnOrUnsummon();
                return;
            }
            if (elapsed > 90000) { LostIsles::Release(player); me->DespawnOrUnsummon(); return; }
            if (ready) return;
            uint32 const times[] = {3000, 8600, 12200, 18300, 26800, 29500, 35600, 38400, 40000};
            if (stage >= sizeof(times) / sizeof(times[0]) || elapsed < times[stage]) return;
            std::string name = player->GetName();
            bool female = player->getGender() == GENDER_FEMALE;
            switch (stage++)
            {
                case 0: LostIsles::SayTo(me, player, "Gizmo, what are you doing just sitting there? Don't you recognize who that is laying next to you?!"); break;
                case 1: LostIsles::SayTo(me, player, "That's " + name + "! " + (female ? "She's" : "He's") + " the whole reason we're still breathing and not crispy fried critters back on Kezan."); break;
                case 2:
                    if (Creature* gizmo = me->FindNearestCreature(LostIsles::Gizmo, 20.0f))
                        LostIsles::SayTo(gizmo, player, "That's " + name + "?! Sorry, Doc, I thought " + (female ? "she" : "he") + " was dead!");
                    break;
                case 3: LostIsles::SayTo(me, player, std::string("Stay back, I'm going to resuscitate ") + (female ? "her" : "him") + "! I hope these wet jumper cables don't kill us all!"); break;
                case 4: me->CastSpell(player, 69022, true); break;
                case 5: LostIsles::SayTo(me, player, "Come on! Clear!"); break;
                case 6: me->CastSpell(player, 69022, true); break;
                case 7: LostIsles::SayTo(me, player, std::string("That's all I've got. It's up to ") + (female ? "her" : "him") + " now. You hear me, " + name + "? Come on, snap out of it! Don't go into the Light!"); break;
                case 8: Offer(player); break;
                default: break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_lost_isles_pod_survivor : public CreatureScript
{
public:
    npc_lost_isles_pod_survivor() : CreatureScript("npc_lost_isles_pod_survivor") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!LostIsles::ActivePods(player)) { me->DespawnOrUnsummon(1); return; }
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->UpdateObjectVisibility();
            if (me->GetEntry() == LostIsles::Gallywix)
                LostIsles::SayTo(me, player, "Hello there, " + player->GetName() + ". So nice of you to rescue me. No hard feelings, right?");
            else
                LostIsles::SayTo(me, player, "Blowing open my escape pod. I like your style, " + player->GetName() + "!");
            me->DespawnOrUnsummon(10000);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_lost_isles_escape_pod : public GameObjectScript
{
public:
    go_lost_isles_escape_pod() : GameObjectScript("go_lost_isles_escape_pod") { }
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (!LostIsles::OnLog(player, LostIsles::Pods) && !LostIsles::OnLog(player, LostIsles::LegacyPods)) return true;
            auto it = LostIsles::OpenedPods.find(player->GetGUID());
            return it == LostIsles::OpenedPods.end() || !it->second.count(go->GetGUID());
        }
    };
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
    bool OnGossipHello(Player* player, GameObject* pod) OVERRIDE
    {
        uint32 quest = LostIsles::ActivePods(player);
        if (!quest || player->GetVehicleBase() || player->IsInCombat() ||
            !pod->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !player->IsWithinLOSInMap(pod)) return true;
        auto& used = LostIsles::OpenedPods[player->GetGUID()];
        if (used.count(pod->GetGUID())) return true;
        uint32 count = LostIsles::Rescued(player, quest);
        if (count >= 6) return true;
        if (TempSummon* survivor = player->SummonCreature(count ? LostIsles::Survivor : LostIsles::Gallywix,
            *pod, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 10000))
        {
            if (survivor->IsAIEnabled && LostIsles::Owner(survivor) == player->GetGUID())
            {
                used.insert(pod->GetGUID());
                LostIsles::OpenPod(player, pod);
                player->KilledMonsterCredit(LostIsles::Survivor);
                pod->UpdateObjectVisibility();
            }
        }
        return true;
    }
};

class player_lost_isles_opening : public PlayerScript
{
public:
    player_lost_isles_opening() : PlayerScript("player_lost_isles_opening") { }
    std::map<uint64, uint32> checks;
    void Refresh(Player* player)
    {
        if (!LostIsles::InZone(player)) { LostIsles::ClearDoc(player); LostIsles::SwimHelp(player); return; }
        LostIsles::SwimHelp(player);
        if (!LostIsles::NeedsDoc(player))
        {
            if (!player->GetQuestRewardStatus(LostIsles::Arrival)) LostIsles::ClearDoc(player);
            return;
        }
        auto it = LostIsles::Doctors.find(player->GetGUID());
        if (it != LostIsles::Doctors.end() && ObjectAccessor::GetCreature(*player, it->second)) return;
        Quest const* quest = sObjectMgr->GetQuestTemplate(LostIsles::Arrival);
        if (!quest || (!LostIsles::OnLog(player, LostIsles::Arrival) && !player->CanAddQuest(quest, false))) return;
        Position position;
        player->GetNearPosition(position, 3.0f, 0.0f);
        if (TempSummon* doc = player->SummonCreature(LostIsles::Doc, position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
            LostIsles::Doctors[player->GetGUID()] = doc->GetGUID();
    }
    void OnLogin(Player* player, bool) OVERRIDE { LostIsles::Release(player); Refresh(player); }
    void OnLogout(Player* player) OVERRIDE
    {
        LostIsles::ClearDoc(player);
        LostIsles::OpenedPods.erase(player->GetGUID());
        checks.erase(player->GetGUID());
    }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { Refresh(player); }
    void OnMapChanged(Player* player) OVERRIDE { Refresh(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->getRace() != RACE_GOBLIN) return;
        if (!LostIsles::InZone(player)) { checks.erase(player->GetGUID()); return; }
        uint32& timer = checks[player->GetGUID()];
        timer += diff;
        if (timer < 1000) return;
        timer = 0;
        Refresh(player);
    }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == LostIsles::Pods || quest->GetQuestId() == LostIsles::LegacyPods)
        {
            LostIsles::OpenedPods.erase(player->GetGUID());
            LostIsles::SwimHelp(player);
            player->UpdateObjectVisibility();
        }
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == LostIsles::Arrival)
        {
            LostIsles::Release(player);
            auto it = LostIsles::Doctors.find(player->GetGUID());
            if (it != LostIsles::Doctors.end())
                if (Creature* doc = ObjectAccessor::GetCreature(*player, it->second))
                    if (doc->IsAIEnabled) doc->AI()->DoAction(1);
            LostIsles::SwimHelp(player);
            player->UpdateObjectVisibility();
        }
        if (quest->GetQuestId() == LostIsles::Pods || quest->GetQuestId() == LostIsles::LegacyPods)
        {
            LostIsles::OpenedPods.erase(player->GetGUID());
            LostIsles::SwimHelp(player);
            player->RemoveAurasDueToSpell(67433);
            player->UpdateObjectVisibility();
        }
    }
};

void AddSC_lost_isles()
{
    new npc_lost_isles_arrival_doc();
    new npc_lost_isles_pod_survivor();
    new go_lost_isles_escape_pod();
    new player_lost_isles_opening();
}
