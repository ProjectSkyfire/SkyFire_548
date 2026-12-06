/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "darkmoon_faire.h"
#include "GameEventMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include <algorithm>

namespace
{
    struct ProfessionJob { uint32 Spell; uint32 Quest; uint32 Target; };
    ProfessionJob const Jobs[] = {{101847,29508,54510}, {102053,29509,54551},
        {101838,29511,54504}, {101883,29512,54518}};

    ProfessionJob const* GetJob(uint32 spell)
    {
        for (ProfessionJob const& job : Jobs)
            if (job.Spell == spell) return &job;
        return nullptr;
    }
}

class npc_darkmoon_profession_patient : public CreatureScript
{
public:
    npc_darkmoon_profession_patient() : CreatureScript("npc_darkmoon_profession_patient") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), _used(false) { }
        void Reset() override
        {
            _used = false;
            if (me->GetEntry() == 54518)
            {
                me->SetHealth(std::max<uint32>(1, me->GetMaxHealth() / 2));
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
            }
            else
            {
                me->SetFlag(UNIT_FIELD_FLAGS2, UNIT_FLAG2_FEIGN_DEATH);
                me->SetFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
            }
        }
        uint32 GetData(uint32 /*id*/) const override { return _used ? 1 : 0; }
        void SetData(uint32 /*id*/, uint32 /*value*/) override
        {
            _used = true;
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->RemoveFlag(UNIT_FIELD_FLAGS2, UNIT_FLAG2_FEIGN_DEATH);
            me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
            me->SetRespawnDelay(30);
            me->DespawnOrUnsummon(3000);
        }
        void UpdateAI(uint32 /*diff*/) override { }
        bool _used;
    };
    CreatureAI* GetAI(Creature* creature) const override { return new AI(creature); }
};

class spell_darkmoon_profession_job : public SpellScriptLoader
{
public:
    spell_darkmoon_profession_job(char const* name, bool nearby) : SpellScriptLoader(name), _nearby(nearby) { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
    public:
        explicit Script(bool nearby) : _nearby(nearby) { }
    private:
        bool _nearby;
        Creature* Target()
        {
            ProfessionJob const* job = GetJob(GetSpellInfo()->Id);
            if (!job) return nullptr;
            if (job->Spell == 101847 || job->Spell == 102053)
                return GetCaster()->FindNearestCreature(job->Target, 5.0f, true);
            Unit* target = GetExplTargetUnit();
            return target && target->GetEntry() == job->Target ? target->ToCreature() : nullptr;
        }
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            ProfessionJob const* job = GetJob(GetSpellInfo()->Id);
            if (!player || !job || player->GetMapId() != DarkmoonFaire::IslandMapId ||
                !sGameEventMgr->IsActiveEvent(DarkmoonFaire::GameEventId) ||
                player->GetQuestStatus(job->Quest) != QUEST_STATUS_INCOMPLETE)
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            Creature* target = Target();
            if (!target || !target->IsAlive() || !player->IsWithinLOSInMap(target))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if ((job->Spell == 101838 || job->Spell == 101883) && target->AI()->GetData(1))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (job->Spell == 102053)
            {
                ItemPosCountVec destination;
                if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, destination, 72058, 1) != EQUIP_ERR_OK)
                    return SpellCastResult::SPELL_FAILED_TOO_MANY_OF_ITEM;
            }
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Select(WorldObject*& target) { target = Target(); }
        void Hit()
        {
            Player* player = GetCaster()->ToPlayer();
            Creature* target = GetHitCreature();
            ProfessionJob const* job = GetJob(GetSpellInfo()->Id);
            if (!player || !target || !job || target->GetEntry() != job->Target ||
                player->GetQuestStatus(job->Quest) != QUEST_STATUS_INCOMPLETE)
                return;
            if (job->Spell == 102053)
            {
                // The cookpot casts the existing create-item spell on the player.
                target->CastSpell(player, 102363, true);
                return;
            }
            if (job->Spell == 101838 || job->Spell == 101883)
            {
                if (target->AI()->GetData(1)) return;
                target->AI()->SetData(1, 1);
            }
            player->KilledMonsterCredit(job->Target, target->GetGUID());
            if (job->Spell == 101847)
                target->HandleEmoteCommand(EMOTE_ONESHOT_MOUNT_SPECIAL);
        }
        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            if (_nearby)
                OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::Select, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
            AfterHit += SpellHitFn(Script::Hit);
        }
    };
    SpellScript* GetSpellScript() const override { return new Script(_nearby); }
private:
    bool _nearby;
};

void AddSC_event_darkmoon_professions()
{
    new npc_darkmoon_profession_patient();
    new spell_darkmoon_profession_job("spell_darkmoon_profession_job", false);
    new spell_darkmoon_profession_job("spell_darkmoon_profession_nearby_job", true);
}
