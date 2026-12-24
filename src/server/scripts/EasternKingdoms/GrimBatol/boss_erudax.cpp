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
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "grim_batol.h"

enum ErudaxSpells
{
    // Erudax
    SPELL_BINDING_SHADOWS               = 79466,
    SPELL_ENFEEBLING_BLOW               = 75789,
    SPELL_SHADOW_GALE_TRIGGER           = 75656,
    SPELL_SHADOW_GALE                   = 75664,
    SPELL_SUMMON_FACELESS_CORRUPTOR     = 75704,
    SPELL_SHIELD_OF_NIGHTMARES          = 75809,

    // Shadow Gale Controller Stalker
    SPELL_SUMMON_SHADOW_GALE_STALKER    = 75655,

    // Shadow Gale Stalker
    SPELL_SHADOW_GALE_RUN_SPEED_TRIGGER = 75675,

    // Faceless Corruptor
    SPELL_TWILIGHT_CORRUPTION           = 75520,
    SPELL_TWILIGHT_CORRUPTION_DAMAGE    = 75566,
    SPELL_UMBRAL_MENDING                = 75763,
    SPELL_SIPHON_ESSENCE                = 75755
};

enum ErudaxTexts
{
    SAY_AGGRO                           = 0,
    SAY_ANNOUNCE_SHADOW_GALE            = 1,
    SAY_SHADOW_GALE                     = 2,
    SAY_FACELESS_CORRUPTORS             = 3,
    SAY_ANNOUNCE_GUARDIANS              = 4,
    SAY_ANNOUNCE_SHIELD_OF_NIGHTMARES   = 5,
    SAY_SLAY                            = 6,
    SAY_DEATH                           = 7
};

enum ErudaxEvents
{
    // Erudax
    EVENT_BINDING_SHADOWS = 1,
    EVENT_ENFEEBLING_BLOW,
    EVENT_SHADOW_GALE,
    EVENT_CAST_SHADOW_GALE,
    EVENT_SUMMON_FACELESS_CORRUPTOR,
    EVENT_SHIELD_OF_NIGHTMARES,

    // Faceless Corruptor
    EVENT_SEND_ENCOUNTER_FRAME,
    EVENT_TWILIGHT_CORRUPTION,
    EVENT_UMBRAL_MENDING,
    EVENT_ATTACK_PLAYER,
    EVENT_SIPHON_ESSENCE
};

enum ErudaxActions
{
    ACTION_FINISH_CORRUPTION    = 0,
    ACTION_DESPAWN              = 1
};

enum ErudaxMisc
{
    POINT_PATH_1                = 0,
    POINT_PATH_2,
    POINT_PATH_3,

    MODEL_ID_INVISIBLE          = 11686,
    FACELESS_CORPSE_DELAY       = 5,
    HATCHLING_CIRCLE_STEPS      = 12,
    HATCHLINGS_PER_EGG          = 2
};

// The corruptors walk from the portal over three points to the eggs
Position const FacelessCorruptorPositions1[3] =
{
    { -656.2604f, -833.0052f, 234.1771f, 0.0f },
    { -701.7274f, -833.2674f, 232.4126f, 0.0f },
    { -729.4792f, -865.7899f, 232.5132f, 0.0f }
};

Position const FacelessCorruptorPositions2[3] =
{
    { -660.3993f, -824.5052f, 233.6518f, 0.0f },
    { -699.3420f, -818.5434f, 232.4729f, 0.0f },
    { -728.7292f, -791.1129f, 232.4201f, 0.0f }
};

// The hatchlings circle above the platform
Position const HatchlingCircleCenter = { -736.0f, -827.0f, 254.0f, 0.0f };
float const HatchlingCircleRadius = 31.0f;

struct boss_erudax : public BossAI
{
    explicit boss_erudax(Creature* creature) : BossAI(creature, DATA_ERUDAX), _shadowGaleStalkerGUID(0) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _shadowGaleStalkerGUID = 0;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* who) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_AGGRO, who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        instance->DoUpdateWorldState(WORLD_STATE_DONT_NEED_TO_BREAK_EGGS, 0);
        events.ScheduleEvent(EVENT_BINDING_SHADOWS, 10500);
        events.ScheduleEvent(EVENT_ENFEEBLING_BLOW, 19000);
        events.ScheduleEvent(EVENT_SHADOW_GALE, 26000);
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnFacelessCorruptors();
        summons.DespawnAll();
        instance->SetBossState(DATA_ERUDAX, FAIL);
        BossAI::EnterEvadeMode();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnFacelessCorruptors();
        _JustDied();
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        summons.RemoveNotExisting();
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_SHADOW_GALE_STALKER:
                _shadowGaleStalkerGUID = summon->GetGUID();
                // The stalker has to exist for the players' clients before it is cast on
                events.ScheduleEvent(EVENT_CAST_SHADOW_GALE, 1);
                break;
            case NPC_TWILIGHT_HATCHLING:
                summon->SetDisableGravity(true);
                summon->SetHover(true);
                summon->GetMotionMaster()->MoveCirclePath(HatchlingCircleCenter.GetPositionX(), HatchlingCircleCenter.GetPositionY(),
                    HatchlingCircleCenter.GetPositionZ(), HatchlingCircleRadius, true, HATCHLING_CIRCLE_STEPS, 14.0f);
                break;
            default:
                break;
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
                case EVENT_BINDING_SHADOWS:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                        DoCast(target, SPELL_BINDING_SHADOWS);
                    events.ScheduleEvent(EVENT_BINDING_SHADOWS, 23000);
                    break;
                case EVENT_ENFEEBLING_BLOW:
                    DoCastVictim(SPELL_ENFEEBLING_BLOW);
                    events.ScheduleEvent(EVENT_ENFEEBLING_BLOW, 28000);
                    break;
                case EVENT_SHADOW_GALE:
                    DoCast(me, SPELL_SHADOW_GALE_TRIGGER);
                    events.ScheduleEvent(EVENT_SUMMON_FACELESS_CORRUPTOR, 18000);
                    events.RescheduleEvent(EVENT_BINDING_SHADOWS, urand(20000, 22000));
                    events.RescheduleEvent(EVENT_ENFEEBLING_BLOW, 21000);
                    events.ScheduleEvent(EVENT_SHADOW_GALE, 55000);
                    break;
                case EVENT_CAST_SHADOW_GALE:
                    Talk(SAY_SHADOW_GALE);
                    Talk(SAY_ANNOUNCE_SHADOW_GALE);
                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, _shadowGaleStalkerGUID))
                    {
                        stalker->CastSpell(stalker, SPELL_SHADOW_GALE_RUN_SPEED_TRIGGER);
                        DoCast(stalker, SPELL_SHADOW_GALE);
                    }
                    break;
                case EVENT_SUMMON_FACELESS_CORRUPTOR:
                    Talk(SAY_FACELESS_CORRUPTORS);
                    Talk(SAY_ANNOUNCE_GUARDIANS);
                    DoCast(me, SPELL_SUMMON_FACELESS_CORRUPTOR);
                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_SHIELD_OF_NIGHTMARES, 19000);
                    break;
                case EVENT_SHIELD_OF_NIGHTMARES:
                    for (uint64 guid : summons)
                    {
                        Creature* corruptor = ObjectAccessor::GetCreature(*me, guid);
                        if (!corruptor || !corruptor->IsAlive())
                            continue;

                        if (corruptor->GetEntry() != NPC_FACELESS_CORRUPTOR_1 && corruptor->GetEntry() != NPC_FACELESS_CORRUPTOR_2)
                            continue;

                        Talk(SAY_ANNOUNCE_SHIELD_OF_NIGHTMARES, corruptor);
                        DoCast(me, SPELL_SHIELD_OF_NIGHTMARES);
                        break;
                    }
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
    void DespawnFacelessCorruptors()
    {
        EntryCheckPredicate pred1(NPC_FACELESS_CORRUPTOR_1);
        EntryCheckPredicate pred2(NPC_FACELESS_CORRUPTOR_2);
        summons.DoAction(ACTION_DESPAWN, pred1);
        summons.DoAction(ACTION_DESPAWN, pred2);
    }

    uint64 _shadowGaleStalkerGUID;
};

// The Faceless Corruptors walk to the eggs, corrupt the nearest one and then heal Erudax and drain the party
struct npc_erudax_faceless_corruptor : public ScriptedAI
{
    explicit npc_erudax_faceless_corruptor(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCorpseDelay(FACELESS_CORPSE_DELAY);
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        SetInterruptible(false);
        Position const* path = me->GetEntry() == NPC_FACELESS_CORRUPTOR_1 ? FacelessCorruptorPositions1 : FacelessCorruptorPositions2;
        me->GetMotionMaster()->MovePoint(POINT_PATH_1, path[POINT_PATH_1], true);
        _events.ScheduleEvent(EVENT_SEND_ENCOUNTER_FRAME, 7500);
    }

    void EnterEvadeMode() OVERRIDE
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 type, uint32 point) OVERRIDE
    {
        if (type != POINT_MOTION_TYPE)
            return;

        Position const* path = me->GetEntry() == NPC_FACELESS_CORRUPTOR_1 ? FacelessCorruptorPositions1 : FacelessCorruptorPositions2;
        switch (point)
        {
            case POINT_PATH_1:
                me->GetMotionMaster()->MovePoint(POINT_PATH_2, path[POINT_PATH_2]);
                break;
            case POINT_PATH_2:
                me->GetMotionMaster()->MovePoint(POINT_PATH_3, path[POINT_PATH_3]);
                break;
            case POINT_PATH_3:
                _events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, 1000);
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) OVERRIDE
    {
        switch (action)
        {
            case ACTION_FINISH_CORRUPTION:
                _events.ScheduleEvent(EVENT_UMBRAL_MENDING, 400);
                break;
            case ACTION_DESPAWN:
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        UpdateVictim();

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SEND_ENCOUNTER_FRAME:
                    _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                    break;
                case EVENT_TWILIGHT_CORRUPTION:
                    // The achievement fails as soon as a corruptor reaches an egg
                    _instance->DoUpdateWorldState(WORLD_STATE_DONT_NEED_TO_BREAK_EGGS, 1);
                    DoCast(me, SPELL_TWILIGHT_CORRUPTION);
                    break;
                case EVENT_UMBRAL_MENDING:
                    SetInterruptible(true);
                    DoCast(me, SPELL_UMBRAL_MENDING);
                    _events.ScheduleEvent(EVENT_ATTACK_PLAYER, 3000);
                    _events.ScheduleEvent(EVENT_SIPHON_ESSENCE, 55000);
                    break;
                case EVENT_ATTACK_PLAYER:
                    SetInterruptible(false);
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Player* player = me->FindNearestPlayer(100.0f))
                        AttackStart(player);
                    break;
                case EVENT_SIPHON_ESSENCE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                        DoCast(target, SPELL_SIPHON_ESSENCE);
                    _events.ScheduleEvent(EVENT_SIPHON_ESSENCE, 11000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void SetInterruptible(bool interruptible)
    {
        me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, !interruptible);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, !interruptible);
    }

    EventMap _events;
    InstanceScript* _instance;
};

// The Shadow Gale Controller Stalker summons the stalker that the storm is centered on
class spell_erudax_shadow_gale_trigger : public SpellScript
{
    PrepareSpellScript(spell_erudax_shadow_gale_trigger);

    bool Validate(SpellInfo const* /*spellInfo*/) OVERRIDE
    {
        return sSpellMgr->GetSpellInfo(SPELL_SUMMON_SHADOW_GALE_STALKER) != NULL;
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        GetHitUnit()->CastSpell(GetHitUnit(), SPELL_SUMMON_SHADOW_GALE_STALKER, true);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_erudax_shadow_gale_trigger::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// Whoever stands within five yards of the stalker is safe from the storm
class spell_erudax_shadow_gale : public SpellScript
{
    PrepareSpellScript(spell_erudax_shadow_gale);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (Unit* stalker = ObjectAccessor::GetUnit(*caster, caster->GetUInt64Value(UNIT_FIELD_CHANNEL_OBJECT)))
            targets.remove_if([stalker](WorldObject const* target) { return target->GetExactDist2d(stalker) <= 5.0f; });
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_shadow_gale::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_shadow_gale::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_erudax_shadow_gale_aura : public SpellScript
{
    PrepareSpellScript(spell_erudax_shadow_gale_aura);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target) { return target->GetExactDist2d(caster) <= 5.0f; });
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_shadow_gale_aura::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// A corruptor takes the egg that is nearest to it
class spell_erudax_twilight_corruption : public SpellScript
{
    PrepareSpellScript(spell_erudax_twilight_corruption);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.size() < 2)
            return;

        Unit* caster = GetCaster();
        targets.sort(Skyfire::ObjectDistanceOrderPred(caster, true));
        targets.resize(1);
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_erudax_twilight_corruption::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// The egg takes a part of its health every second and hatches when it dies
class spell_erudax_twilight_corruption_aura : public AuraScript
{
    PrepareAuraScript(spell_erudax_twilight_corruption_aura);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* target = GetOwner()->ToUnit();
        if (!target)
            return;

        SpellInfo const* spell = sSpellMgr->GetSpellForDifficultyFromSpell(sSpellMgr->GetSpellInfo(SPELL_TWILIGHT_CORRUPTION_DAMAGE), target);
        if (!spell)
            return;

        int32 damage = CalculatePct(target->GetMaxHealth(), spell->Effects[EFFECT_0].BasePoints);
        target->CastCustomSpell(target, spell->Id, &damage, NULL, NULL, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AuraRemoveMode::AURA_REMOVE_BY_DEATH)
            return;

        if (Unit* caster = GetCaster())
            if (Creature* creature = caster->ToCreature())
                if (creature->IsAIEnabled)
                    creature->AI()->DoAction(ACTION_FINISH_CORRUPTION);

        if (Unit* owner = GetOwner()->ToUnit())
        {
            owner->SummonCreature(NPC_HATCHED_TWILIGHT_EGG, owner->GetPositionX(), owner->GetPositionY(), owner->GetPositionZ(), owner->GetOrientation(), TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
            for (uint8 i = 0; i < HATCHLINGS_PER_EGG; ++i)
                owner->SummonCreature(NPC_TWILIGHT_HATCHLING, owner->GetPositionX(), owner->GetPositionY(), owner->GetPositionZ(), owner->GetOrientation(), TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
            owner->SetDisplayId(MODEL_ID_INVISIBLE);
        }
    }

    void Register() OVERRIDE
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_erudax_twilight_corruption_aura::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectRemove += AuraEffectRemoveFn(spell_erudax_twilight_corruption_aura::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_erudax()
{
    RegisterCreatureAI(boss_erudax);
    RegisterCreatureAI(npc_erudax_faceless_corruptor);
    RegisterSpellScript(spell_erudax_shadow_gale_trigger);
    RegisterSpellScript(spell_erudax_shadow_gale);
    RegisterSpellScript(spell_erudax_shadow_gale_aura);
    RegisterSpellScript(spell_erudax_twilight_corruption);
    RegisterAuraScript(spell_erudax_twilight_corruption_aura);
}
