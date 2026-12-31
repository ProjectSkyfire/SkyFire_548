/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "AccountMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "QuestDef.h"
#include "ObjectAccessor.h"
#include "MotionMaster.h"
#include "ScriptedGossip.h"
#include "WorldSession.h"
#include "TemporarySummon.h"
#include "ReputationMgr.h"
#include "DatabaseEnv.h"
#include "ConditionMgr.h"
#include "GameObject.h"
#include "MoveSplineInit.h"
#include <map>

namespace
{
enum RatRoundup
{
    QUEST_RAT_ROUNDUP = 6661,
    OBJECTIVE_RATS_CAPTURED = 258280,
    NPC_MONTY = 12997,
    NPC_DEEPRUN_RAT = 13016,
    NPC_ENTHRALLED_RAT = 13017,
    SPELL_MELODIOUS_RAPTURE = 21050,
    SPELL_FLUTE_VISUAL = 21051,
    SPELL_MONTY_BASHES_RATS = 21052,
    DATA_CAPTOR = 1,
    ACTION_COLLECT_RAT = 1
};
}

class npc_deeprun_rat : public CreatureScript
{
public:
    npc_deeprun_rat() : CreatureScript("npc_deeprun_rat") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }

        uint64 captor = 0;
        uint32 checkTimer = 1000;
        bool collected = false;

        void Reset() OVERRIDE
        {
            captor = 0;
            collected = false;
            checkTimer = 1000;
        }

        uint64 GetGUID(int32 id) const OVERRIDE { return id == DATA_CAPTOR ? captor : 0; }

        void SpellHit(Unit* caster, SpellInfo const* spell) OVERRIDE
        {
            if (spell->Id != SPELL_MELODIOUS_RAPTURE || captor || me->GetEntry() != NPC_DEEPRUN_RAT)
                return;

            Player* player = caster ? caster->ToPlayer() : nullptr;
            if (!player || !player->IsAlive() || !me->IsAlive() || me->GetMapId() != 369
                || player->GetQuestStatus(QUEST_RAT_ROUNDUP) != QUEST_STATUS_INCOMPLETE
                || player->GetQuestObjectiveCounter(OBJECTIVE_RATS_CAPTURED) >= 5)
                return;

            // The capture changes the existing rat's entry, retaining its GUID.
            if (!me->UpdateEntry(NPC_ENTHRALLED_RAT))
                return;
            captor = player->GetGUID();
            me->CombatStop(true);
            me->setFaction(35);
            me->SetReactState(REACT_PASSIVE);
            me->CastSpell(me, SPELL_FLUTE_VISUAL, true);
            me->GetMotionMaster()->MoveFollow(player, 1.0f, frand(0.0f, 6.283185f));
            player->KilledMonsterCredit(NPC_ENTHRALLED_RAT, me->GetGUID());
        }

        void DoAction(int32 action) OVERRIDE
        {
            if (action != ACTION_COLLECT_RAT || !captor || collected)
                return;
            collected = true;
            me->GetMotionMaster()->MoveIdle();
            me->DespawnOrUnsummon(500);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!captor || collected)
                return;
            if (checkTimer > diff) { checkTimer -= diff; return; }
            checkTimer = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, captor);
            QuestStatus status = player ? player->GetQuestStatus(QUEST_RAT_ROUNDUP) : QUEST_STATUS_NONE;
            if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 100.0f)
                || (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE))
            {
                // Normal respawn restores the original wild entry and movement.
                me->DespawnOrUnsummon();
                return;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_deeprun_monty : public CreatureScript
{
public:
    npc_deeprun_monty() : CreatureScript("npc_deeprun_monty") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        std::map<uint64, uint32> deliveries;

        void Reset() OVERRIDE { deliveries.clear(); }

        void SetGUID(uint64 guid, int32 id) OVERRIDE
        {
            if (id == DATA_CAPTOR)
                deliveries[guid] = 2300; // Captured delay between dialogue and collection.
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            for (auto itr = deliveries.begin(); itr != deliveries.end();)
            {
                if (itr->second > diff) { itr->second -= diff; ++itr; continue; }
                uint64 owner = itr->first;
                itr = deliveries.erase(itr);
                if (!ObjectAccessor::GetPlayer(*me, owner))
                    continue;
                me->CastSpell(me, SPELL_MONTY_BASHES_RATS, true, nullptr, nullptr, owner);
                std::list<Creature*> rats;
                GetCreatureListWithEntryInGrid(rats, me, NPC_ENTHRALLED_RAT, 60.0f);
                for (Creature* rat : rats)
                    if (rat->IsAIEnabled && rat->AI()->GetGUID(DATA_CAPTOR) == owner)
                        rat->AI()->DoAction(ACTION_COLLECT_RAT);
            }
        }
    };

    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*option*/) OVERRIDE
    {
        if (quest->GetQuestId() == QUEST_RAT_ROUNDUP)
        {
            creature->AI()->Talk(0, player);
            creature->AI()->SetGUID(player->GetGUID(), DATA_CAPTOR);
        }
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_deeprun_monty_bashes_rats : public SpellScriptLoader
{
public:
    spell_deeprun_monty_bashes_rats() : SpellScriptLoader("spell_deeprun_monty_bashes_rats") { }

    class Script : public SpellScript
    {
        PrepareSpellScript(Script);

        void Filter(std::list<WorldObject*>& targets)
        {
            Unit* owner = GetOriginalCaster();
            targets.remove_if([owner](WorldObject* object)
            {
                Creature* rat = object->ToCreature();
                return !owner || !owner->ToPlayer() || !rat || rat->GetEntry() != NPC_ENTHRALLED_RAT
                    || !rat->IsAIEnabled || rat->AI()->GetGUID(DATA_CAPTOR) != owner->GetGUID();
            });
        }

        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
        }
    };

    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

namespace Brawlpub
{
constexpr uint32 Faction = 1419;
constexpr uint32 QuestBestAround = 32380;
constexpr uint32 QuestCatchSpy = 32381;
constexpr uint32 QuestStirred = 32426;
constexpr uint32 BoomRoomPass = 92978;
constexpr uint32 Professor = 68531;
constexpr uint32 Connelly = 68552;
Position const ProfessorPosition = { -149.53f, 2546.14f, -29.42f, 0.3f };
Position const OutsideBoomRoom = { -74.4f, 2525.4f, -43.05f, 3.14f };

struct Drink
{
    uint32 item, patron, credit, objective;
    char const* clue;
};
Drink const Drinks[] =
{
    { 92975, 68537, 68527, 269739, "The first guest hides his eyes behind dark glasses." },
    { 92976, 68540, 68528, 269740, "Look for a guest wearing a rose in her hair." },
    { 92977, 68539, 68529, 269741, "The final guest wears a chef's hat. Mind her temper." }
};

bool Active(Player const* player, uint32 quest)
{
    QuestStatus status = player->GetQuestStatus(quest);
    return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
}

bool CanInteract(Player* player, Creature* creature)
{
    return player && player->IsAlive() && creature->IsAlive() && player->GetMapId() == 369
        && player->IsWithinDistInMap(creature, 8.0f) && player->IsWithinLOSInMap(creature);
}

bool Member(Player const* player)
{
    return player && (player->HasAchieved(7947) || player->HasAchieved(7948)
        || player->GetReputation(Faction) > 0);
}

bool Vip(Player const* player)
{
    return player && ((player->GetSession() && AccountMgr::IsAdminAccount(player->GetSession()->GetSecurity()))
        || player->GetReputation(Faction) >= 7000 || player->HasItemCount(BoomRoomPass, 1));
}

uint32 NextDrink(Player const* player)
{
    for (uint32 i = 0; i < 3; ++i)
        if (!player->GetQuestObjectiveCounter(Drinks[i].objective))
            return i;
    return 3;
}

void EnsureProfessor(Player* player)
{
    if (player->GetMapId() != 369 || !Active(player, QuestStirred))
        return;
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry() == Professor && summon->IsInWorld())
            return;
    player->SummonCreature(Professor, ProfessorPosition, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
}


enum GossipReplies
{
    GossipAgentIdentified = 60017,
    GossipProfessorIdentified = 60018,
    GossipFirstClue = 60019,
    GossipCardsHelp = 60022,
    GossipProfessorDirections = 60024
};

void BeginGossip(Player* player, Creature* creature)
{
    player->PlayerTalkClass->ClearMenus();
    player->PlayerTalkClass->GetGossipMenu().SetMenuId(player->GetDefaultGossipMenuForSource(creature));
    if (creature->IsQuestGiver())
        player->PrepareQuestMenu(creature->GetGUID());
}

void AddGossipOption(Player* player, Creature* creature, uint32 option, uint32 action)
{
    player->ADD_GOSSIP_ITEM_DB(player->GetDefaultGossipMenuForSource(creature), option, GOSSIP_SENDER_MAIN, action);
}

void SendGossip(Player* player, Creature* creature, uint32 menu = 0)
{
    if (!menu)
        menu = player->GetDefaultGossipMenuForSource(creature);
    player->PlayerTalkClass->GetGossipMenu().SetMenuId(menu);
    player->SEND_GOSSIP_MENU(player->GetGossipTextId(menu, creature), creature->GetGUID());
}

void TownsleyReply(Player* player, Creature* creature, uint32 menu)
{
    BeginGossip(player, creature);
    player->ADD_GOSSIP_ITEM_DB(menu, 0, GOSSIP_SENDER_MAIN, 1004);
    SendGossip(player, creature, menu);
}

bool IsTownsleyReply(uint32 menu)
{
    return menu == GossipAgentIdentified || menu == GossipProfessorDirections
        || (menu >= GossipFirstClue && menu < GossipFirstClue + 3);
}

class npc_brawlpub_townsley : public CreatureScript
{
public:
    npc_brawlpub_townsley() : CreatureScript("npc_brawlpub_townsley") { }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (!CanInteract(player, creature))
            return true;
        BeginGossip(player, creature);
        if (player->GetQuestStatus(QuestBestAround) == QUEST_STATUS_INCOMPLETE
            && !player->GetQuestObjectiveCounter(269736))
            AddGossipOption(player, creature, 0, 1000);
        if (player->GetQuestStatus(QuestCatchSpy) == QUEST_STATUS_INCOMPLETE)
        {
            uint32 stage = NextDrink(player);
            if (stage < 3)
                AddGossipOption(player, creature, player->HasItemCount(Drinks[stage].item, 1) ? 3 : 1,
                    player->HasItemCount(Drinks[stage].item, 1) ? 1003 : 1001);
        }
        if (Active(player, QuestStirred))
        {
            if (!player->HasItemCount(BoomRoomPass, 1))
                AddGossipOption(player, creature, 2, 1002);
            AddGossipOption(player, creature, 4, 1005);
        }
        SendGossip(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        uint32 menu = player->PlayerTalkClass->GetGossipMenu().GetMenuId();
        player->PlayerTalkClass->ClearMenus();
        if (sender != GOSSIP_SENDER_MAIN || !CanInteract(player, creature) || player->IsInCombat())
        {
            player->CLOSE_GOSSIP_MENU();
            return true;
        }
        if (action == 1004 && IsTownsleyReply(menu))
            return OnGossipHello(player, creature);
        if (menu != player->GetDefaultGossipMenuForSource(creature))
        {
            player->CLOSE_GOSSIP_MENU();
            return true;
        }
        if (action == 1000 && player->GetQuestStatus(QuestBestAround) == QUEST_STATUS_INCOMPLETE
            && !player->GetQuestObjectiveCounter(269736))
        {
            player->KilledMonsterCredit(68524);
            TownsleyReply(player, creature, GossipAgentIdentified);
            return true;
        }
        if ((action == 1001 || action == 1003) && player->GetQuestStatus(QuestCatchSpy) == QUEST_STATUS_INCOMPLETE)
        {
            uint32 stage = NextDrink(player);
            if (stage < 3)
            {
                bool hasDrink = player->HasItemCount(Drinks[stage].item, 1);
                if ((action == 1001 && (hasDrink || player->AddItem(Drinks[stage].item, 1)))
                    || (action == 1003 && hasDrink))
                {
                    TownsleyReply(player, creature, GossipFirstClue + stage);
                    return true;
                }
            }
        }
        if (action == 1002 && Active(player, QuestStirred))
        {
            if (player->HasItemCount(BoomRoomPass, 1) || player->AddItem(BoomRoomPass, 1))
            {
                EnsureProfessor(player);
                TownsleyReply(player, creature, GossipProfessorDirections);
                return true;
            }
        }
        if (action == 1005 && Active(player, QuestStirred))
        {
            TownsleyReply(player, creature, GossipProfessorDirections);
            return true;
        }
        return OnGossipHello(player, creature);
    }

    bool OnQuestAccept(Player* player, Creature* /*creature*/, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QuestStirred)
        {
            if (!player->HasItemCount(BoomRoomPass, 1))
                player->AddItem(BoomRoomPass, 1);
            EnsureProfessor(player);
        }
        return true;
    }
};

class npc_brawlpub_spy_patron : public CreatureScript
{
public:
    npc_brawlpub_spy_patron() : CreatureScript("npc_brawlpub_spy_patron") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner ? summoner->GetGUID() : 0;
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            me->setFaction(14);
            me->SetReactState(REACT_AGGRESSIVE);
            me->UpdateObjectVisibility();
            if (summoner)
                AttackStart(summoner);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !owner || owner == player->GetGUID(); }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (owner && (!attacker || !attacker->GetCharmerOrOwnerPlayerOrPlayerItself()
                || attacker->GetCharmerOrOwnerPlayerOrPlayerItself()->GetGUID() != owner))
                damage = 0;
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            if (owner && UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (!CanInteract(player, creature) || creature->IsSummon())
            return true;
        BeginGossip(player, creature);
        uint32 stage = NextDrink(player);
        if (player->GetQuestStatus(QuestCatchSpy) == QUEST_STATUS_INCOMPLETE && stage < 3
            && player->HasItemCount(Drinks[stage].item, 1))
            AddGossipOption(player, creature, stage, 1100 + stage);
        SendGossip(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        uint32 menu = player->PlayerTalkClass->GetGossipMenu().GetMenuId();
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (menu != player->GetDefaultGossipMenuForSource(creature) || sender != GOSSIP_SENDER_MAIN || action < 1100 || action >= 1103 || !CanInteract(player, creature)
            || creature->IsSummon() || player->GetQuestStatus(QuestCatchSpy) != QUEST_STATUS_INCOMPLETE)
            return true;
        uint32 stage = action - 1100;
        Drink const& drink = Drinks[stage];
        if (stage != NextDrink(player) || !player->HasItemCount(drink.item, 1)
            || player->GetQuestObjectiveCounter(drink.objective))
            return true;
        player->DestroyItemCount(drink.item, 1, true);
        if (creature->GetEntry() == drink.patron)
        {
            player->KilledMonsterCredit(drink.credit);
            creature->MonsterWhisper("That's my order. Thank you.", player);
        }
        else
        {
            creature->MonsterWhisper("That's not what I ordered!", player);
            player->SummonCreature(creature->GetEntry(), *creature, TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 20000);
        }
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_brawlpub_professor : public CreatureScript
{
public:
    npc_brawlpub_professor() : CreatureScript("npc_brawlpub_professor") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 1000, age = 0;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner ? summoner->GetGUID() : 0;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->UpdateObjectVisibility();
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            age += diff;
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || player->GetMapId() != 369 || (me->GetEntry() == Professor && !Active(player, QuestStirred)))
            { me->DespawnOrUnsummon(); return; }
            if (me->GetEntry() == Connelly && age >= 12000)
                me->DespawnOrUnsummon();
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (!CanInteract(player, creature) || !creature->AI()->CanBeSeenBy(player) || !Active(player, QuestStirred))
            return true;
        BeginGossip(player, creature);
        if (!player->GetQuestObjectiveCounter(269749))
        {
            AddGossipOption(player, creature, 0, 1300);
            SendGossip(player, creature);
        }
        else
            SendGossip(player, creature, GossipProfessorIdentified);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        uint32 menu = player->PlayerTalkClass->GetGossipMenu().GetMenuId();
        player->PlayerTalkClass->ClearMenus();
        if (menu != player->GetDefaultGossipMenuForSource(creature) || sender != GOSSIP_SENDER_MAIN || action != 1300
            || !CanInteract(player, creature) || !creature->AI()->CanBeSeenBy(player)
            || player->GetQuestStatus(QuestStirred) != QUEST_STATUS_INCOMPLETE
            || player->GetQuestObjectiveCounter(269749))
        {
            player->CLOSE_GOSSIP_MENU();
            return true;
        }
        player->KilledMonsterCredit(68530);
        BeginGossip(player, creature);
        SendGossip(player, creature, GossipProfessorIdentified);
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_brawlpub_card_trader : public CreatureScript
{
public:
    npc_brawlpub_card_trader() : CreatureScript("npc_brawlpub_card_trader") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (!CanInteract(player, creature))
            return true;
        BeginGossip(player, creature);
        if (Member(player))
            AddGossipOption(player, creature, 0, 1201);
        AddGossipOption(player, creature, 1, 1202);
        SendGossip(player, creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        uint32 menu = player->PlayerTalkClass->GetGossipMenu().GetMenuId();
        player->PlayerTalkClass->ClearMenus();
        if (sender != GOSSIP_SENDER_MAIN || !CanInteract(player, creature))
        {
            player->CLOSE_GOSSIP_MENU();
            return true;
        }
        if (action == 1203 && menu == GossipCardsHelp)
            return OnGossipHello(player, creature);
        if (menu == player->GetDefaultGossipMenuForSource(creature))
        {
            if (action == 1201 && Member(player))
            {
                player->CLOSE_GOSSIP_MENU();
                player->GetSession()->SendListInventory(creature->GetGUID());
                return true;
            }
            if (action == 1202)
            {
                BeginGossip(player, creature);
                player->ADD_GOSSIP_ITEM_DB(GossipCardsHelp, 0, GOSSIP_SENDER_MAIN, 1203);
                SendGossip(player, creature, GossipCardsHelp);
                return true;
            }
        }
        player->CLOSE_GOSSIP_MENU();
        return true;
    }
};

class player_brawlpub_story : public PlayerScript
{
public:
    player_brawlpub_story() : PlayerScript("player_brawlpub_story") { }
    std::map<uint64, uint32> checks;
    void OnMapChanged(Player* player) OVERRIDE { EnsureProfessor(player); }
    void OnLogin(Player* player, bool /*firstLogin*/) OVERRIDE
    {
        if (player->getLevel() >= 90 && !Member(player) && player->GetTeam() == ALLIANCE)
        {
            if (CharacterDatabase.PQuery("SELECT 1 FROM character_achievement a INNER JOIN characters c ON c.guid=a.guid WHERE c.account=%u AND a.achievement IN (7947,7948) LIMIT 1", player->GetSession()->GetAccountId()))
                if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(7947))
                    player->CompletedAchievement(achievement);
        }
        EnsureProfessor(player);
    }
    void OnLogout(Player* player) OVERRIDE { checks.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 369)
            return;
        uint32& timer = checks[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 2000;
        EnsureProfessor(player);
        if (!player->IsGameMaster() && !Vip(player) && player->IsAlive()
            && player->GetPositionY() > 2537 && player->GetPositionY() < 2560
            && player->GetPositionX() > -158 && player->GetPositionX() < -92
            && player->GetPositionZ() > -34 && player->GetPositionZ() < -20)
        {
            player->NearTeleportTo(OutsideBoomRoom.GetPositionX(), OutsideBoomRoom.GetPositionY(),
                OutsideBoomRoom.GetPositionZ(), OutsideBoomRoom.GetOrientation());
            player->GetSession()->SendNotification("The Boom Room requires an invitation or Brawler's Guild rank 8.");
        }
    }
};

class spell_brawlpub_invitation : public SpellScriptLoader
{
public:
    spell_brawlpub_invitation() : SpellScriptLoader("spell_brawlpub_invitation") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            return player && player->getLevel() >= 90 && (player->GetTeam() == ALLIANCE || player->GetTeam() == HORDE)
                ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_BAD_TARGETS;
        }
        void Invite(SpellEffIndex /*effect*/)
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player)
                return;
            if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(player->GetTeam() == ALLIANCE ? 7947 : 7948))
                player->CompletedAchievement(achievement);
            if (FactionEntry const* faction = sFactionStore.LookupEntry(player->GetTeam() == ALLIANCE ? Faction : 1374))
                player->GetReputationMgr().SetVisible(faction);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHitTarget += SpellEffectFn(Script::Invite, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class condition_brawlpub_vendor : public ConditionScript
{
public:
    condition_brawlpub_vendor() : ConditionScript("condition_brawlpub_vendor") { }
    bool OnConditionCheck(Condition* condition, ConditionSourceInfo& info) OVERRIDE
    {
        Player* player = info.mConditionTargets[0] ? info.mConditionTargets[0]->ToPlayer() : nullptr;
        if (!player || player->GetTeam() != ALLIANCE)
            return false;
        if (condition->SourceGroup == 70719)
            return Vip(player);
        if (!Member(player))
            return false;
        int32 reputation = player->GetReputation(Faction);
        if (condition->SourceGroup == 68363)
        {
            switch (condition->SourceEntry)
            {
                case 93025: case 95051: return reputation >= 3000;
                case 92948: case 93858: return reputation >= 7000;
                case 98405: return reputation >= 9000;
                default: return true;
            }
        }
        if (condition->SourceGroup == 70752)
        {
            static uint32 const cards[] = { 93823,93824,94160,94161,94162,94163,94164,94165,
                94166,94167,94168,94169,94170,94171,94172,94173,94174,94175,94176,94177,
                94183,94184,94185,94186,94178,94179,94180,94181 };
            for (uint32 i = 0; i < sizeof(cards) / sizeof(cards[0]); ++i)
                if (condition->SourceEntry == int32(cards[i]))
                    return reputation >= int32((i + 1) * 250);
            return reputation >= 7000;
        }
        return true;
    }
};

class npc_brawlpub_entrance : public CreatureScript
{
public:
    npc_brawlpub_entrance() : CreatureScript("npc_brawlpub_entrance") { }
    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void MoveInLineOfSight(Unit* unit) OVERRIDE
        {
            Player* player = unit ? unit->ToPlayer() : nullptr;
            if (player && player->GetQuestStatus(QuestBestAround) == QUEST_STATUS_INCOMPLETE
                && me->IsWithinDistInMap(player, 12.0f) && me->IsWithinLOSInMap(player))
                player->KilledMonsterCredit(68952);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_brawlpub_viewing_console : public GameObjectScript
{
public:
    go_brawlpub_viewing_console() : GameObjectScript("go_brawlpub_viewing_console") { }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE
    {
        if (player->IsAlive() && player->GetMapId() == 369 && player->IsWithinDistInMap(object, 5.0f))
            player->CastSpell(-115.10f, 2500.35f, -44.10f, 141130, false);
        return true;
    }
};


class npc_brawlpub_patron_gossip : public CreatureScript
{
public:
    npc_brawlpub_patron_gossip() : CreatureScript("npc_brawlpub_patron_gossip") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (!CanInteract(player, creature))
            return true;
        BeginGossip(player, creature);
        uint32 text = player->GetGossipTextId(creature);
        // Separate text IDs work with the client's cached NPC-text replies.
        switch (creature->GetEntry())
        {
            case 68796:
            {
                uint32 variant = urand(0, 2);
                if (variant)
                    text = 60024 + variant;
                break;
            }
            case 68797:
                if (urand(0, 1))
                    text = 60027;
                break;
            case 68799:
                if (urand(0, 1))
                    text = 60028;
                break;
            default:
                break;
        }
        player->SEND_GOSSIP_MENU(text, creature->GetGUID());
        return true;
    }
};

class npc_brawlpub_bizmo : public CreatureScript
{
public:
    npc_brawlpub_bizmo() : CreatureScript("npc_brawlpub_bizmo") { }
    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 start = 2000;
        bool flying = false;
        void Reset() OVERRIDE { start = 2000; flying = false; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (flying)
                return;
            if (start > diff) { start -= diff; return; }
            flying = true;
            me->SetDisableGravity(true);
            Movement::MoveSplineInit movement(me);
            // Captured cyclic Catmull-Rom spline: packet 25877, build 18019.
            movement.Path().push_back(G3D::Vector3(-140.61342f, 2487.0383f, -38.272133f));
            movement.Path().push_back(G3D::Vector3(-140.16939f, 2514.9565f, -38.272133f));
            movement.Path().push_back(G3D::Vector3(-104.81118f, 2514.6177f, -38.272133f));
            movement.Path().push_back(G3D::Vector3(-104.70634f, 2486.4688f, -38.272133f));
            movement.SetFly();
            movement.SetSmooth();
            movement.SetCyclic();
            movement.SetVelocity(20.0f);
            movement.Launch();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
}

void AddSC_deeprun_tram()
{
    new Brawlpub::npc_brawlpub_townsley();
    new Brawlpub::npc_brawlpub_spy_patron();
    new Brawlpub::npc_brawlpub_professor();
    new Brawlpub::npc_brawlpub_card_trader();
    new Brawlpub::player_brawlpub_story();
    new Brawlpub::spell_brawlpub_invitation();
    new Brawlpub::condition_brawlpub_vendor();
    new Brawlpub::npc_brawlpub_entrance();
    new Brawlpub::go_brawlpub_viewing_console();
    new Brawlpub::npc_brawlpub_patron_gossip();
    new Brawlpub::npc_brawlpub_bizmo();
    new npc_deeprun_rat();
    new npc_deeprun_monty();
    new spell_deeprun_monty_bashes_rats();
}
