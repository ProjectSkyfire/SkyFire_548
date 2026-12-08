/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellScript.h"

namespace
{
    struct Collection { uint32 Spell, Creature, Quest, Item; };
    Collection const Collections[] = {
        {62837,33348,13626,45042}, {62839,33347,13626,45043}, {70441,37738,24570,49875}
    };
    Collection const* FindCollection(uint32 spell)
    {
        for (Collection const& entry : Collections)
            if (entry.Spell == spell) return &entry;
        return nullptr;
    }
}

class npc_quest_loot_collection : public CreatureScript
{
public:
    npc_quest_loot_collection() : CreatureScript("npc_quest_loot_collection") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool collected = false;
        void Reset() override { collected = false; me->SetReactState(REACT_PASSIVE); }
        uint32 GetData(uint32) const override { return collected ? 1 : 0; }
        void SetData(uint32, uint32) override { collected = true; }
        void UpdateAI(uint32) override { }
    };
    CreatureAI* GetAI(Creature* creature) const override { return new AI(creature); }
};

class spell_quest_loot_collection : public SpellScriptLoader
{
public:
    spell_quest_loot_collection() : SpellScriptLoader("spell_quest_loot_collection") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            Unit* target = GetExplTargetUnit();
            Collection const* job = FindCollection(GetSpellInfo()->Id);
            if (!player || !player->IsAlive() || !job || !target || target->GetEntry() != job->Creature ||
                !target->IsWithinDistInMap(player, 5.0f) || !player->IsWithinLOSInMap(target) ||
                player->GetQuestStatus(job->Quest) != QUEST_STATUS_INCOMPLETE || !player->HasQuestForItem(job->Item))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (job->Creature == 37738 && target->ToCreature()->AI()->GetData(1))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            ItemPosCountVec destination;
            if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, destination, job->Item, 1) != EQUIP_ERR_OK)
                return SpellCastResult::SPELL_FAILED_TOO_MANY_OF_ITEM;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Collect(SpellEffIndex)
        {
            Player* player = GetCaster()->ToPlayer();
            Creature* target = GetHitCreature();
            Collection const* job = FindCollection(GetSpellInfo()->Id);
            if (!player || !target || !job || target->GetEntry() != job->Creature ||
                player->GetQuestStatus(job->Quest) != QUEST_STATUS_INCOMPLETE || !player->HasQuestForItem(job->Item)) return;
            bool snake = target->GetEntry() == 37738;
            if (snake && target->AI()->GetData(1)) return;
            if (!player->AddItem(job->Item, 1)) return;
            if (snake)
            {
                target->AI()->SetData(1, 1);
                target->SetRespawnDelay(30);
                target->DespawnOrUnsummon(1);
            }
        }
        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHitTarget += SpellEffectFn(Script::Collect, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const override { return new Script(); }
};

void AddSC_quest_loot_interactions()
{
    new npc_quest_loot_collection();
    new spell_quest_loot_collection();
}
