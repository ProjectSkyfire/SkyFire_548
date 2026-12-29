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

enum ObsidiusTexts
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_TRANSFORMATION          = 2,
    SAY_DEATH                   = 3,
    SAY_ANNOUNCE_TRANSFORMATION = 4
};

enum ObsidiusSpells
{
    SPELL_STONE_BLOW            = 76185,
    SPELL_THUNDERCLAP           = 76186,
    SPELL_TWILIGHT_CORRUPTION   = 76188,
    SPELL_TRANSFORMATION        = 76196
};

enum ObsidiusEvents
{
    EVENT_STONE_BLOW = 1,
    EVENT_TWILIGHT_CORRUPTION,
    EVENT_THUNDERCLAP
};

enum ObsidiusMisc
{
    SPELL_VISUAL_SPOTTED            = 14893,
    FIRST_TRANSFORMATION_PCT        = 69,
    SECOND_TRANSFORMATION_PCT       = 34,
    SHADOWS_NORMAL                  = 2,
    SHADOWS_HEROIC                  = 3
};

Position const ShadowOfObsidiusPositions[SHADOWS_HEROIC] =
{
    { 331.6267f, 563.5573f, 66.08982f, 3.141593f },
    { 332.2361f, 544.75f,   66.08982f, 3.141593f },
    { 324.6545f, 554.1979f, 66.10867f, 3.141593f }  // heroic only
};

struct boss_ascendant_lord_obsidius : public BossAI
{
    boss_ascendant_lord_obsidius(Creature* creature) : BossAI(creature, DATA_ASCENDANT_LORD_OBSIDIUS), _transformationCount(0) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _transformationCount = 0;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoUpdateWorldState(WORLD_STATE_ASCENDANT_DESCENDING, 0);

        if (!me->IsAlive())
            return;

        for (uint8 i = 0; i < (IsHeroic() ? SHADOWS_HEROIC : SHADOWS_NORMAL); ++i)
            me->SummonCreature(NPC_SHADOW_OF_OBSIDIUS, ShadowOfObsidiusPositions[i], TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(SAY_AGGRO);

        events.ScheduleEvent(EVENT_STONE_BLOW, 8000);
        events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, 12000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_THUNDERCLAP, 15600);

        for (uint64 guid : summons)
            if (Creature* shadow = Unit::GetCreature(*me, guid))
                if (shadow->IsAIEnabled)
                    shadow->AI()->DoZoneInCombat();
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_CORRUPTION);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_CORRUPTION);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        BossAI::EnterEvadeMode();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (damage >= me->GetHealth())
            return;

        if ((_transformationCount == 0 && me->HealthBelowPctDamaged(FIRST_TRANSFORMATION_PCT, damage))
            || (_transformationCount == 1 && me->HealthBelowPctDamaged(SECOND_TRANSFORMATION_PCT, damage)))
        {
            ++_transformationCount;
            Talk(SAY_TRANSFORMATION);
            Talk(SAY_ANNOUNCE_TRANSFORMATION);
            DoCast(me, SPELL_TRANSFORMATION, true);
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
            switch (eventId)
            {
                case EVENT_STONE_BLOW:
                    DoCastVictim(SPELL_STONE_BLOW);
                    events.ScheduleEvent(EVENT_STONE_BLOW, 12000);
                    break;
                case EVENT_TWILIGHT_CORRUPTION:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -int32(SPELL_TWILIGHT_CORRUPTION)))
                        DoCast(target, SPELL_TWILIGHT_CORRUPTION);
                    events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, 12000);
                    break;
                case EVENT_THUNDERCLAP:
                    DoCast(me, SPELL_THUNDERCLAP);
                    events.ScheduleEvent(EVENT_THUNDERCLAP, 23000);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint8 _transformationCount;
};

// The shadows turn on whoever hurts them
class spell_obsidius_twitchy : public AuraScript
{
    PrepareAuraScript(spell_obsidius_twitchy);

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        if (DamageInfo* damage = eventInfo.GetDamageInfo())
        {
            if (Unit* attacker = damage->GetAttacker())
            {
                target->SendPlaySpellVisualKit(SPELL_VISUAL_SPOTTED, 0, 0);
                target->getThreatManager().resetAllAggro();
                target->AddThreat(attacker, 100000000.0f);
            }
        }
    }

    void Register() OVERRIDE
    {
        OnEffectProc += AuraEffectProcFn(spell_obsidius_twitchy::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 76196 casts the spells that its effects name (the base points) on the shadow
class spell_obsidius_transformation : public SpellScript
{
    PrepareSpellScript(spell_obsidius_transformation);

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(GetSpellInfo()->Effects[i].BasePoints))
                caster->CastSpell(target, spell->Id, true);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_obsidius_transformation::HandleEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// Obsidius and the shadow trade places when the spell wears off
class spell_obsidius_transformation_not_selectable : public AuraScript
{
    PrepareAuraScript(spell_obsidius_transformation_not_selectable);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || caster == target)
            return;

        Position casterPosition;
        Position targetPosition;
        caster->GetPosition(&casterPosition);
        target->GetPosition(&targetPosition);
        caster->NearTeleportTo(targetPosition.GetPositionX(), targetPosition.GetPositionY(), targetPosition.GetPositionZ(), targetPosition.GetOrientation());
        target->NearTeleportTo(casterPosition.GetPositionX(), casterPosition.GetPositionY(), casterPosition.GetPositionZ(), casterPosition.GetOrientation());
    }

    void Register() OVERRIDE
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_obsidius_transformation_not_selectable::AfterRemove, EFFECT_0, SPELL_AURA_MOD_UNATTACKABLE, AURA_EFFECT_HANDLE_REAL);
    }
};

// The scale spell has Obsidius cast the spell of its third effect once and ends
class spell_obsidius_transformation_scale : public AuraScript
{
    PrepareAuraScript(spell_obsidius_transformation_scale);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(GetSpellInfo()->Effects[aurEff->GetEffIndex()].BasePoints))
            GetTarget()->CastSpell(GetTarget(), spell->Id, true);

        aurEff->GetBase()->Remove();
    }

    void Register() OVERRIDE
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_obsidius_transformation_scale::HandlePeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// The shadow takes every blow without hurt
class spell_obsidius_shadow_of_obsidius : public AuraScript
{
    PrepareAuraScript(spell_obsidius_shadow_of_obsidius);

    void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        amount = -1;
    }

    void Absorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        absorbAmount = dmgInfo.GetDamage();
    }

    void Register() OVERRIDE
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_obsidius_shadow_of_obsidius::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_obsidius_shadow_of_obsidius::Absorb, EFFECT_0);
    }
};

// Whoever reaches the highest stack of the veil gives the achievement away: it is only met while nobody does
class spell_obsidius_crepuscular_veil : public SpellScript
{
    PrepareSpellScript(spell_obsidius_crepuscular_veil);

    void HandleAchievement()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        Aura* aura = target->GetAura(GetSpellInfo()->Id);
        if (!aura || aura->GetStackAmount() < GetSpellInfo()->StackAmount)
            return;

        if (InstanceScript* instance = target->GetInstanceScript())
            instance->DoUpdateWorldState(WORLD_STATE_ASCENDANT_DESCENDING, 1);
    }

    void Register() OVERRIDE
    {
        AfterHit += SpellHitFn(spell_obsidius_crepuscular_veil::HandleAchievement);
    }
};

void AddSC_boss_ascendant_lord_obsidius()
{
    RegisterCreatureAI(boss_ascendant_lord_obsidius);
    RegisterAuraScript(spell_obsidius_twitchy);
    RegisterSpellScript(spell_obsidius_transformation);
    RegisterAuraScript(spell_obsidius_transformation_not_selectable);
    RegisterAuraScript(spell_obsidius_transformation_scale);
    RegisterAuraScript(spell_obsidius_shadow_of_obsidius);
    RegisterSpellScript(spell_obsidius_crepuscular_veil);
}
