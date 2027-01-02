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
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "grim_batol.h"

enum ThrongusSpells
{
    SPELL_MIGHTY_STOMP              = 74984,
    SPELL_PICK_WEAPON               = 75000,
    SPELL_PERSONAL_PHALANX          = 74908,
    SPELL_PHALANX_FIXATE_SUMMON     = 74914,
    SPELL_FIXATE_EFFECT             = 75071,
    SPELL_SHIELD_VISUAL             = 94588,
    SPELL_FLAMING_SHIELD            = 90819,
    SPELL_BURNING_DUAL_BLADES       = 74981,
    SPELL_DISORIENTING_ROAR         = 74976,
    SPELL_BURNING_FLAMES            = 90759,
    SPELL_ENCUMBERED                = 75007,
    SPELL_IMPALING_SLAM             = 75056,
    SPELL_RIDE_VEHICLE_HARDCODED    = 46598,

    // Cave In Stalker
    SPELL_CAVE_IN_VISUAL            = 74987
};

enum ThrongusEvents
{
    EVENT_MIGHTY_STOMP = 1,
    EVENT_PICK_WEAPON,
    EVENT_FIXATE_PLAYER,
    EVENT_FIXATE_FACE,
    EVENT_FLAMING_SHIELD,
    EVENT_DISORIENTING_ROAR,
    EVENT_IMPALING_SLAM
};

enum ThrongusActions
{
    ACTION_PICK_WEAPON = 1,
    ACTION_START_PHALANX,
    ACTION_END_PHALANX
};

enum ThrongusWeapons
{
    WEAPON_NONE             = -1,
    WEAPON_PERSONAL_PHALANX = 0,
    WEAPON_DUAL_BLADES      = 1,
    WEAPON_MACE             = 2,
    WEAPON_COUNT            = 3
};

enum ThrongusEquipment
{
    ITEM_FANG_OF_TWILIGHT   = 65094,
    ITEM_TWILIGHTS_HAMMER   = 65090,
    ITEM_WALL_OF_TERROR     = 40400
};

enum ThrongusTexts
{
    SAY_AGGRO                       = 0,
    SAY_PERSONAL_PHALANX            = 1,
    SAY_MACE                        = 2,
    SAY_DUAL_BLADES                 = 3,
    SAY_ANNOUNCE_PERSONAL_PHALANX   = 4,
    SAY_ANNOUNCE_MACE               = 5,
    SAY_ANNOUNCE_DUAL_BLADES        = 6,
    SAY_ANNOUNCE_IMPALE             = 7,
    SAY_SLAY                        = 8,
    SAY_DEATH                       = 9
};

enum ThrongusMisc
{
    MIGHTY_STOMP_START_MS       = 7000,
    MIGHTY_STOMP_REPEAT_MS      = 49000,
    PICK_WEAPON_START_MS        = 10000,
    PICK_WEAPON_REPEAT_MS       = 35500,
    FIXATE_START_MS             = 1000,
    FIXATE_REPEAT_MS            = 10000,
    FIXATE_FACE_DELAY_MS        = 400,
    FIXATE_STALKER_RANGE        = 500,
    MIGHTY_STOMP_RETRY_MS       = 2000,
    FLAMING_ARROW_ARCHERS       = 5,
    FLAMING_SHIELD_DELAY_MS     = 3000,
    DISORIENTING_ROAR_DELAY_MS  = 5000,
    DISORIENTING_ROAR_REPEAT_MS = 22000,
    IMPALING_SLAM_DELAY_MS      = 6000,
    IMPALING_SLAM_REPEAT_MS     = 15500
};

// Behind the shield he faces a random player every ten seconds, and the Twilight Archers shoot flaming arrows at random players
struct boss_forgemaster_throngus : public BossAI
{
    boss_forgemaster_throngus(Creature* creature) : BossAI(creature, DATA_FORGEMASTER_THRONGUS), _lastWeapon(WEAPON_NONE) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _lastWeapon = WEAPON_NONE;
        SetEquipmentSlots(true);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* who) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_AGGRO, who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        events.ScheduleEvent(EVENT_MIGHTY_STOMP, MIGHTY_STOMP_START_MS);
        events.ScheduleEvent(EVENT_PICK_WEAPON, PICK_WEAPON_START_MS);
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH, killer);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        BossAI::EnterEvadeMode();
    }

    void DoAction(int32 action) OVERRIDE
    {
        switch (action)
        {
            case ACTION_PICK_WEAPON:
                PickWeapon();
                break;
            case ACTION_START_PHALANX:
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                break;
            case ACTION_END_PHALANX:
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveAurasDueToSpell(SPELL_FLAMING_SHIELD);
                summons.DespawnEntry(NPC_FIXATE_STALKER);
                SetEquipmentSlots(true);
                break;
            default:
                break;
        }
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) OVERRIDE
    {
        if (apply)
            Talk(SAY_ANNOUNCE_IMPALE, passenger);
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        summons.Summon(summon);

        if (summon->GetEntry() == NPC_CAVE_IN_STALKER)
            summon->CastSpell(summon, SPELL_CAVE_IN_VISUAL, true);
        else if (summon->GetEntry() == NPC_FIXATE_STALKER)
            events.ScheduleEvent(EVENT_FIXATE_FACE, FIXATE_FACE_DELAY_MS);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) && !me->HasAura(SPELL_PERSONAL_PHALANX))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MIGHTY_STOMP:
                    // Never while the shield is up
                    if (me->HasAura(SPELL_PERSONAL_PHALANX))
                    {
                        events.ScheduleEvent(EVENT_MIGHTY_STOMP, MIGHTY_STOMP_RETRY_MS);
                        break;
                    }
                    DoCast(me, SPELL_MIGHTY_STOMP);
                    events.ScheduleEvent(EVENT_MIGHTY_STOMP, MIGHTY_STOMP_REPEAT_MS);
                    break;
                case EVENT_PICK_WEAPON:
                    DoCast(me, SPELL_PICK_WEAPON);
                    events.ScheduleEvent(EVENT_PICK_WEAPON, PICK_WEAPON_REPEAT_MS);
                    break;
                case EVENT_FIXATE_PLAYER:
                    if (me->HasAura(SPELL_PERSONAL_PHALANX))
                    {
                        summons.DespawnEntry(NPC_FIXATE_STALKER);
                        DoCast(me, SPELL_PHALANX_FIXATE_SUMMON, true);
                        events.ScheduleEvent(EVENT_FIXATE_PLAYER, FIXATE_REPEAT_MS);
                    }
                    break;
                case EVENT_FIXATE_FACE:
                    if (Creature* stalker = me->FindNearestCreature(NPC_FIXATE_STALKER, FIXATE_STALKER_RANGE, true))
                    {
                        me->SetFacingToObject(stalker);
                        DoCast(stalker, SPELL_FIXATE_EFFECT, true);
                    }
                    break;
                case EVENT_FLAMING_SHIELD:
                    DoCast(me, SPELL_FLAMING_SHIELD, true);
                    break;
                case EVENT_DISORIENTING_ROAR:
                    if (me->CanDualWield())
                    {
                        DoCast(me, SPELL_DISORIENTING_ROAR);
                        events.ScheduleEvent(EVENT_DISORIENTING_ROAR, DISORIENTING_ROAR_REPEAT_MS);
                    }
                    break;
                case EVENT_IMPALING_SLAM:
                    if (me->HasAura(SPELL_ENCUMBERED))
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me, true)))
                            DoCast(target, SPELL_IMPALING_SLAM);
                        events.ScheduleEvent(EVENT_IMPALING_SLAM, IMPALING_SLAM_REPEAT_MS);
                    }
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    // He never takes the weapon he had last
    void PickWeapon()
    {
        std::vector<int8> weapons;
        for (int8 weapon = 0; weapon < WEAPON_COUNT; ++weapon)
            if (weapon != _lastWeapon)
                weapons.push_back(weapon);

        int8 const weapon = weapons[urand(0, weapons.size() - 1)];
        _lastWeapon = weapon;
        switch (weapon)
        {
            case WEAPON_PERSONAL_PHALANX:
                SetEquipmentSlots(false, 0, ITEM_WALL_OF_TERROR);
                DoCast(me, SPELL_PERSONAL_PHALANX, true);
                DoCast(me, SPELL_SHIELD_VISUAL, true);
                Talk(SAY_PERSONAL_PHALANX);
                Talk(SAY_ANNOUNCE_PERSONAL_PHALANX);
                events.RescheduleEvent(EVENT_FIXATE_PLAYER, FIXATE_START_MS);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_FLAMING_SHIELD, FLAMING_SHIELD_DELAY_MS);
                break;
            case WEAPON_DUAL_BLADES:
                SetEquipmentSlots(false, ITEM_FANG_OF_TWILIGHT, ITEM_FANG_OF_TWILIGHT);
                me->SetCanDualWield(true);
                DoCast(me, SPELL_BURNING_DUAL_BLADES, true);
                Talk(SAY_DUAL_BLADES);
                Talk(SAY_ANNOUNCE_DUAL_BLADES);
                events.ScheduleEvent(EVENT_DISORIENTING_ROAR, DISORIENTING_ROAR_DELAY_MS);
                if (IsHeroic())
                    DoCast(me, SPELL_BURNING_FLAMES, true);
                break;
            case WEAPON_MACE:
                SetEquipmentSlots(false, ITEM_TWILIGHTS_HAMMER, 0);
                DoCast(me, SPELL_ENCUMBERED, true);
                Talk(SAY_MACE);
                Talk(SAY_ANNOUNCE_MACE);
                events.ScheduleEvent(EVENT_IMPALING_SLAM, IMPALING_SLAM_DELAY_MS);
                break;
            default:
                break;
        }
    }

    int8 _lastWeapon;
};

// Mighty Stomp brings the ceiling down on one player
class spell_throngus_mighty_stomp : public SpellScript
{
    PrepareSpellScript(spell_throngus_mighty_stomp);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Skyfire::Containers::RandomResizeList(targets, 1);
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_throngus_mighty_stomp::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// The shield turns to one random player
class spell_throngus_personal_phalanx_aoe : public SpellScript
{
    PrepareSpellScript(spell_throngus_personal_phalanx_aoe);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Skyfire::Containers::RandomResizeList(targets, 1);
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_throngus_personal_phalanx_aoe::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// Five of the Twilight Archers shoot each time the shield sends its pulse
class spell_throngus_flame_arrow_barrage : public SpellScript
{
    PrepareSpellScript(spell_throngus_flame_arrow_barrage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Skyfire::Containers::RandomResizeList(targets, FLAMING_ARROW_ARCHERS);
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_throngus_flame_arrow_barrage::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// An arrow hits one random player, not everyone in range
class spell_throngus_flaming_arrow : public SpellScript
{
    PrepareSpellScript(spell_throngus_flaming_arrow);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Skyfire::Containers::RandomResizeList(targets, 1);
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_throngus_flaming_arrow::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// Pick Weapon only tells the boss to choose one
class spell_throngus_pick_weapon : public SpellScript
{
    PrepareSpellScript(spell_throngus_pick_weapon);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Creature* creature = GetHitUnit()->ToCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_PICK_WEAPON);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_throngus_pick_weapon::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// Behind the shield he cannot attack
class spell_throngus_personal_phalanx : public AuraScript
{
    PrepareAuraScript(spell_throngus_personal_phalanx);

    void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->CastSpell(target, aurEff->GetAmount(), true);

        if (Creature* creature = target->ToCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_START_PHALANX);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* creature = GetTarget()->ToCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_END_PHALANX);
    }

    void Register() OVERRIDE
    {
        OnEffectApply += AuraEffectApplyFn(spell_throngus_personal_phalanx::AfterApply, EFFECT_2, SPELL_AURA_MOD_PACIFY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_throngus_personal_phalanx::AfterRemove, EFFECT_2, SPELL_AURA_MOD_PACIFY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_throngus_burning_dual_blades : public AuraScript
{
    PrepareAuraScript(spell_throngus_burning_dual_blades);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->SetCanDualWield(false);
        if (Creature* creature = target->ToCreature())
            if (creature->IsAlive())
                creature->LoadEquipment(creature->GetOriginalEquipmentId(), true);
    }

    void Register() OVERRIDE
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_throngus_burning_dual_blades::AfterRemove, EFFECT_0, SPELL_AURA_MOD_HIT_CHANCE, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_throngus_encumbered : public AuraScript
{
    PrepareAuraScript(spell_throngus_encumbered);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* creature = GetTarget()->ToCreature())
            if (creature->IsAlive())
                creature->LoadEquipment(creature->GetOriginalEquipmentId(), true);
    }

    void Register() OVERRIDE
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_throngus_encumbered::AfterRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
    }
};

// The slammed player is carried on the mace until the aura ends
class spell_throngus_impaling_slam : public AuraScript
{
    PrepareAuraScript(spell_throngus_impaling_slam);

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            GetTarget()->CastSpell(caster, SPELL_RIDE_VEHICLE_HARDCODED, true);
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (target->GetVehicleBase())
            target->ExitVehicle();
    }

    void Register() OVERRIDE
    {
        AfterEffectApply += AuraEffectApplyFn(spell_throngus_impaling_slam::AfterApply, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_throngus_impaling_slam::AfterRemove, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_forgemaster_throngus()
{
    RegisterCreatureAI(boss_forgemaster_throngus);
    RegisterSpellScript(spell_throngus_mighty_stomp);
    RegisterSpellScript(spell_throngus_pick_weapon);
    RegisterSpellScript(spell_throngus_personal_phalanx_aoe);
    RegisterSpellScript(spell_throngus_flame_arrow_barrage);
    RegisterSpellScript(spell_throngus_flaming_arrow);
    RegisterAuraScript(spell_throngus_personal_phalanx);
    RegisterAuraScript(spell_throngus_burning_dual_blades);
    RegisterAuraScript(spell_throngus_encumbered);
    RegisterAuraScript(spell_throngus_impaling_slam);
}
