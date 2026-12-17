/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "GurubashiArenaPolicy.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "GameObjectAI.h"
#include "GameEventMgr.h"
#include "MapManager.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "World.h"
#include <ctime>

// https://www.wowhead.com/mop-classic/npc=14508/short-john-mithril
// https://www.wowhead.com/mop-classic/object=179697/arena-treasure-chest
// https://www.wowhead.com/mop-classic/quest=26451/gurubashi-challenge-free-for-all-arena-combat
// https://www.wowhead.com/mop-classic/quest=26452/gurubashi-challenge
namespace GurubashiArena
{
    uint16 constexpr TreasureEvent = 16;
    uint32 constexpr Chest = 179697;
    uint32 constexpr OpenedWorldState = 20052;
    uint32 constexpr RingArea = 2177;
    uint32 constexpr ChallengeCredit = 43120;
    uint32 constexpr Challengers[] = { 43110, 43117, 43118 };
    Position const JohnHome = { -13184.5f, 332.671f, 40.33f, 4.41568f };
    // Reconstructed placement on the arena floor; navigation follows the ramps.
    // This is not a claim of a captured retail waypoint sequence.
    Position const Treasure = { -13211.9f, 278.6f, 21.86f, 0.0f };

    GurubashiArenaPolicy::TreasureWindow Window()
    {
        auto const& events = sGameEventMgr->GetEventMap();
        if (events.size() <= TreasureEvent)
            return {};
        auto const& event = events[TreasureEvent];
        return GurubashiArenaPolicy::Window(std::time(nullptr), event.start,
            event.occurence, event.length, sGameEventMgr->IsActiveEvent(TreasureEvent));
    }

    uint32 Quest(Player const* player)
    {
        return GurubashiArenaPolicy::ChallengeQuest(
            player->GetQuestStatus(26451) == QUEST_STATUS_INCOMPLETE,
            player->GetQuestStatus(26452) == QUEST_STATUS_INCOMPLETE,
            player->GetQuestRewardStatus(26451));
    }

    bool HasChallenger(Player* player)
    {
        for (uint32 entry : Challengers)
        {
            std::list<Creature*> actors;
            GetCreatureListWithEntryInGrid(actors, player, entry, 150.0f);
            for (Creature* actor : actors)
                if (TempSummon* summon = actor->ToTempSummon())
                    if (actor->IsAlive() && summon->GetSummonerGUID() == player->GetGUID())
                        return true;
        }
        return false;
    }
}

class go_gurubashi_arena_treasure : public GameObjectScript
{
public:
    go_gurubashi_arena_treasure() : GameObjectScript("go_gurubashi_arena_treasure") { }

    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        uint64 cycle = 0;
        void SetData64(uint32 /*id*/, uint64 value) OVERRIDE { cycle = value; }
        void OnStateChanged(uint32 state, Unit* /*unit*/) OVERRIDE
        {
            if (state == uint32(LootState::GO_ACTIVATED) && cycle &&
                sWorld->getWorldState(GurubashiArena::OpenedWorldState) < cycle)
                // Opening is persisted before loot can be collected. A restart
                // must not roll a second reward for an already opened chest.
                sWorld->setWorldState(GurubashiArena::OpenedWorldState, cycle);
        }
        void OnGameEvent(bool start, uint16 event) OVERRIDE
        {
            if (!start && event == GurubashiArena::TreasureEvent && cycle)
                go->Delete();
        }
    };
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

class npc_gurubashi_short_john : public CreatureScript
{
public:
    npc_gurubashi_short_john() : CreatureScript("npc_gurubashi_short_john") { }

    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->setActive(true); }
        uint64 handled = 0;
        uint64 walkingCycle = 0;
        uint64 chestGuid = 0;
        uint32 check = 0;
        uint32 walkTimeout = 0;

        void Reset() OVERRIDE
        {
            // Preserve handled/chest state through an AI evade/reset.
            walkingCycle = 0;
            walkTimeout = 0;
            check = 0;
            me->SetWalk(true);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (walkTimeout)
            {
                if (walkTimeout <= diff)
                {
                    walkingCycle = 0;
                    walkTimeout = 0;
                    me->GetMotionMaster()->MoveTargetedHome();
                    check = 30000; // Retry later if navigation was interrupted.
                }
                else
                    walkTimeout -= diff;
            }
            if (check > diff) { check -= diff; return; }
            check = 1000;
            auto window = GurubashiArena::Window();
            if (!window.cycle)
            {
                if (chestGuid)
                    if (GameObject* chest = ObjectAccessor::GetGameObject(*me, chestGuid))
                        chest->Delete();
                chestGuid = 0;
                if (walkingCycle)
                {
                    walkingCycle = 0;
                    walkTimeout = 0;
                    me->GetMotionMaster()->MoveTargetedHome();
                }
                return;
            }
            if (walkingCycle || me->IsInCombat())
                return;
            if (GameObject* existing = me->FindNearestGameObject(GurubashiArena::Chest, 180.0f))
            {
                chestGuid = existing->GetGUID();
                handled = window.cycle;
                return;
            }
            if (!GurubashiArenaPolicy::ShouldPlace(window,
                sWorld->getWorldState(GurubashiArena::OpenedWorldState), handled, false))
                return;
            walkingCycle = window.cycle;
            walkTimeout = 180000;
            sWorld->SendZoneText(5287, "Short John Mithril: A treasure chest is coming to the Gurubashi Arena. Come claim it if you dare!");
            me->GetMotionMaster()->MovePoint(1, GurubashiArena::Treasure);
        }

        void MovementInform(uint32 type, uint32 point) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE || point != 1 || !walkingCycle)
                return;
            auto window = GurubashiArena::Window();
            if (window.cycle == walkingCycle && me->GetDistance(GurubashiArena::Treasure) < 3.0f &&
                GurubashiArenaPolicy::ShouldPlace(window,
                    sWorld->getWorldState(GurubashiArena::OpenedWorldState), handled,
                    me->FindNearestGameObject(GurubashiArena::Chest, 180.0f) != nullptr))
            {
                Position const& p = GurubashiArena::Treasure;
                if (GameObject* chest = me->SummonGameObject(GurubashiArena::Chest,
                    p.GetPositionX(), p.GetPositionY(), p.GetPositionZ(), p.GetOrientation(),
                    0.0f, 0.0f, 0.0f, 1.0f, window.remaining))
                {
                    chest->AI()->SetData64(0, window.cycle);
                    chestGuid = chest->GetGUID();
                    handled = window.cycle;
                    sWorld->SendZoneText(5287, "Short John Mithril: The chest is on the arena floor. Fight for the treasure!");
                }
            }
            walkingCycle = 0;
            walkTimeout = 0;
            me->GetMotionMaster()->MoveTargetedHome();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class world_gurubashi_arena : public WorldScript
{
public:
    world_gurubashi_arena() : WorldScript("world_gurubashi_arena") { }
    void OnGameEvent(bool start, uint16 event) OVERRIDE
    {
        if (start && event == GurubashiArena::TreasureEvent)
            // Start the sequence even when no player is loading John's grid.
            sMapMgr->CreateBaseMap(0)->LoadGrid(GurubashiArena::JohnHome.GetPositionX(),
                GurubashiArena::JohnHome.GetPositionY());
    }
};

class npc_gurubashi_arena_challenger : public CreatureScript
{
public:
    npc_gurubashi_arena_challenger() : CreatureScript("npc_gurubashi_arena_challenger") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 quest = 0;
        uint32 check = 1000;
        uint32 lifetime = 300000;

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner->ToPlayer();
            if (!player || !player->IsAlive() || player->GetAreaId() != GurubashiArena::RingArea ||
                !(quest = GurubashiArena::Quest(player)))
            {
                me->DespawnOrUnsummon();
                return;
            }
            owner = player->GetGUID();
            // A wild summon's summoner is deliberately not its faction owner.
            // Scale a local template copy; never change the shared DB template.
            CreatureTemplate scaled = *me->GetCreatureTemplate();
            scaled.minlevel = scaled.maxlevel = player->getLevel();
            me->SelectLevel(&scaled);
            CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(player->getLevel(), scaled.unit_class);
            me->SetModifierValue(UNIT_MOD_ARMOR, BASE_VALUE, float(stats->GenerateArmor(&scaled)));
            me->UpdateAllStats();
            me->setFaction(14);
            me->SetAttackTime(WeaponAttackType::BASE_ATTACK, 2000);
            me->SetLootRecipient(player);
            me->SetReactState(REACT_AGGRESSIVE);
            AttackStart(player);
        }

        void EnterEvadeMode() OVERRIDE { me->DespawnOrUnsummon(); }

        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (GurubashiArenaPolicy::CanCredit(player != nullptr, player && player->IsAlive(),
                player && player->GetAreaId() == GurubashiArena::RingArea,
                player && player->IsWithinDistInMap(me, 100.0f),
                player && quest && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE))
                // Synthetic quest credit must not be resolved back to this NPC entry.
                player->KilledMonsterCredit(GurubashiArena::ChallengeCredit);
            me->DespawnOrUnsummon(10000);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (lifetime <= diff) { me->DespawnOrUnsummon(); return; }
            lifetime -= diff;
            if (check <= diff)
            {
                check = 1000;
                Player* player = ObjectAccessor::GetPlayer(*me, owner);
                if (!player || !player->IsAlive() || player->GetAreaId() != GurubashiArena::RingArea ||
                    !player->IsWithinDistInMap(me, 120.0f) || !quest ||
                    player->GetQuestStatus(quest) != QUEST_STATUS_INCOMPLETE)
                {
                    me->DespawnOrUnsummon();
                    return;
                }
            }
            else
                check -= diff;
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_gurubashi_challenge : public SpellScriptLoader
{
public:
    spell_gurubashi_challenge() : SpellScriptLoader("spell_gurubashi_challenge") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            uint32 expected = GetSpellInfo()->Id == 80598 ? 26451 : 26452;
            if (!player || !player->IsAlive() || player->IsMounted() || player->GetVehicle() ||
                player->GetQuestStatus(expected) != QUEST_STATUS_INCOMPLETE ||
                (expected == 26452 && !player->GetQuestRewardStatus(26451)))
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (player->GetAreaId() != GurubashiArena::RingArea)
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            if (player->IsInCombat() || GurubashiArena::HasChallenger(player))
                return SpellCastResult::SPELL_FAILED_AFFECTING_COMBAT;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_gurubashi_arena()
{
    new world_gurubashi_arena();
    new npc_gurubashi_short_john();
    new go_gurubashi_arena_treasure();
    new npc_gurubashi_arena_challenger();
    new spell_gurubashi_challenge();
}
