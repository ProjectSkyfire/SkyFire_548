/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "blackrock_caverns.h"

enum KarshTexts
{
    SAY_AGGRO                                   = 0,
    SAY_SLAY                                    = 1,
    SAY_SUPERHEATED_QUICKSILVER_ARMOR           = 2,
    SAY_DEATH                                   = 3,
    SAY_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR  = 4
};

enum KarshSpells
{
    SPELL_QUICKSILVER_ARMOR                         = 75854,
    SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION        = 75842,
    SPELL_SUPERHEATED_QUICKSILVER_ARMOR_PROC_AURA   = 76015,
    SPELL_SUPERHEATED_QUICKSILVER_ARMOR             = 75846,
    SPELL_HEAT_WAVE                                 = 75851,
    SPELL_CLEAVE                                    = 15284,
    SPELL_BOUND_FLAMES                              = 93499,
    SPELL_LAVA_SPOUT                                = 76007,
    SPELL_TRANSFORM                                 = 93750
};

enum KarshEvents
{
    EVENT_CLEAVE = 1
};

enum KarshActions
{
    ACTION_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR = 0
};

enum KarshMisc
{
    DATA_TOO_HOT_TO_HANDLE          = 0,

    BOUND_FLAMES_CORPSE_DELAY       = 6,
    BOUND_FLAMES_ATTACK_DELAY       = 2000,
    TOO_HOT_TO_HANDLE_STACKS        = 15,
    FOUNTAIN_CHECK_RANGE            = 5
};

// The lava fountain where Karsh heats his armor
Position const LavaFountainPosition = { 237.2951f, 784.7761f, 95.99241f, 0.0f };

struct boss_karsh_steelbender : public BossAI
{
    boss_karsh_steelbender(Creature* creature) : BossAI(creature, DATA_KARSH_STEELBENDER) { }

    void Reset() OVERRIDE
    {
        _Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DoCast(me, SPELL_QUICKSILVER_ARMOR, true);
        DoCast(me, SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION, true);
        DoCast(me, SPELL_SUPERHEATED_QUICKSILVER_ARMOR_PROC_AURA, true);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_CLEAVE, urand(10000, 12000));
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        BossAI::EnterEvadeMode();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        summons.Summon(summon);  // not BossAI::JustSummoned, which would pull the helper into the fight at once

        if (summon->GetEntry() == NPC_BOUND_FLAMES)
        {
            summon->SetCorpseDelay(BOUND_FLAMES_CORPSE_DELAY);
            summon->SetReactState(REACT_PASSIVE);
            summon->m_Events.AddEvent(new BlackrockCavernsAttackStartEvent(summon), summon->m_Events.CalculateTime(BOUND_FLAMES_ATTACK_DELAY));
        }
    }

    void DoAction(int32 action) OVERRIDE
    {
        if (action == ACTION_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR)
        {
            Talk(SAY_SUPERHEATED_QUICKSILVER_ARMOR);
            Talk(SAY_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR);
        }
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_CLEAVE)
            {
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, urand(10000, 12000));
            }
        }

        DoMeleeAttackIfReady();
    }
};

// Standing in the lava fountain turns the armor from quicksilver to superheated
class spell_karsh_quicksilver_armor : public AuraScript
{
    PrepareAuraScript(spell_karsh_quicksilver_armor);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (target->GetExactDist2d(&LavaFountainPosition) > float(FOUNTAIN_CHECK_RANGE))
            return;

        if (!target->FindNearestCreature(NPC_INVISIBLE_STALKER, float(FOUNTAIN_CHECK_RANGE), true))
            return;

        target->RemoveAurasDueToSpell(SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION);
        target->CastSpell(target, SPELL_TRANSFORM, true);
        target->CastSpell(target, SPELL_SUPERHEATED_QUICKSILVER_ARMOR, false);
    }

    void Register() OVERRIDE
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_karsh_quicksilver_armor::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// Each cast of the armor ends with a heat wave that grows with the stacks
class spell_karsh_superheated_quicksilver_armor : public SpellScript
{
    PrepareSpellScript(spell_karsh_superheated_quicksilver_armor);

    void HandleHeatWave()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        if (Aura* superheatedArmor = target->GetAura(SPELL_SUPERHEATED_QUICKSILVER_ARMOR))
        {
            SpellInfo const* heatWave = sSpellMgr->GetSpellInfo(SPELL_HEAT_WAVE);
            if (!heatWave)
                return;

            int32 bp = heatWave->Effects[EFFECT_0].CalcValue() * superheatedArmor->GetStackAmount();
            target->CastCustomSpell(SPELL_HEAT_WAVE, SPELLVALUE_BASE_POINT0, bp, target, true);
        }
    }

    void Register() OVERRIDE
    {
        AfterHit += SpellHitFn(spell_karsh_superheated_quicksilver_armor::HandleHeatWave);
    }
};

class spell_karsh_superheated_quicksilver_armor_aura : public AuraScript
{
    PrepareAuraScript(spell_karsh_superheated_quicksilver_armor_aura);

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* creature = GetTarget()->ToCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_ANNOUNCE_SUPERHEATED_QUICKSILVER_ARMOR);
    }

    // Once the armor is gone it cools down, and the lava erupts (the flames of the fountain are bound on heroic)
    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveAurasDueToSpell(SPELL_TRANSFORM);
        target->CastSpell(target, SPELL_QUICKSILVER_ARMOR_DAMAGE_REDUCTION, false);
        target->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), SPELL_LAVA_SPOUT, true);

        if (target->GetMap()->IsHeroic())
            target->CastSpell(target, SPELL_BOUND_FLAMES, true);
    }

    void Register() OVERRIDE
    {
        AfterEffectApply += AuraEffectApplyFn(spell_karsh_superheated_quicksilver_armor_aura::AfterApply, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_karsh_superheated_quicksilver_armor_aura::AfterRemove, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

// Burning Metal hurts whoever hits Karsh the harder the more stacks his armor has
class spell_karsh_superheated_quicksilver_armor_proc : public AuraScript
{
    PrepareAuraScript(spell_karsh_superheated_quicksilver_armor_proc);

    bool CheckProc(ProcEventInfo& /*eventInfo*/)
    {
        return GetTarget()->HasAura(SPELL_SUPERHEATED_QUICKSILVER_ARMOR);
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        Aura* superheatedArmor = target->GetAura(SPELL_SUPERHEATED_QUICKSILVER_ARMOR);
        SpellInfo const* burningMetal = sSpellMgr->GetSpellInfo(GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell);
        if (!superheatedArmor || !burningMetal || !eventInfo.GetProcTarget())
            return;

        int32 bp = burningMetal->Effects[EFFECT_0].CalcValue() * superheatedArmor->GetStackAmount();
        target->CastCustomSpell(burningMetal->Id, SPELLVALUE_BASE_POINT0, bp, eventInfo.GetProcTarget(), true, NULL, aurEff);
    }

    void Register() OVERRIDE
    {
        DoCheckProc += AuraCheckProcFn(spell_karsh_superheated_quicksilver_armor_proc::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_karsh_superheated_quicksilver_armor_proc::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class achievement_too_hot_to_handle : public AchievementCriteriaScript
{
public:
    achievement_too_hot_to_handle() : AchievementCriteriaScript("achievement_too_hot_to_handle") { }

    bool OnCheck(Player* /*source*/, Unit* target) OVERRIDE
    {
        if (!target)
            return false;

        Aura const* aura = target->GetAura(SPELL_SUPERHEATED_QUICKSILVER_ARMOR);
        return aura && aura->GetStackAmount() >= TOO_HOT_TO_HANDLE_STACKS;
    }
};

void AddSC_boss_karsh_steelbender()
{
    RegisterCreatureAI(boss_karsh_steelbender);
    RegisterAuraScript(spell_karsh_quicksilver_armor);
    RegisterSpellAndAuraScriptPair(spell_karsh_superheated_quicksilver_armor, spell_karsh_superheated_quicksilver_armor_aura);
    RegisterAuraScript(spell_karsh_superheated_quicksilver_armor_proc);
    RegisterAchievementCriteriaScript(achievement_too_hot_to_handle);
}
