/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "QuestDef.h"
#include "ObjectAccessor.h"
#include "MotionMaster.h"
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

void AddSC_deeprun_tram()
{
    new npc_deeprun_rat();
    new npc_deeprun_monty();
    new spell_deeprun_monty_bashes_rats();
}
