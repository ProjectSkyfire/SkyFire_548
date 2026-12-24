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
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "grim_batol.h"

enum DrahgaSpells
{
    // Drahga
    SPELL_BURNING_SHADOWBOLT            = 75245,
    SPELL_INVOCATION_OF_FLAME_SUMMON    = 75218,
    SPELL_TWILIGHT_PROTECTION           = 76303,
    SPELL_RIDE_VEHICLE                  = 43671,

    // Invoked Flaming Spirit
    SPELL_FLAMING_FIXATE                = 82850,
    SPELL_QUIET_SUICIDE                 = 3617,

    // Valiona
    SPELL_TWILIGHT_SHIFT                = 75328,
    SPELL_SHREDDING_SWIPE               = 75271,
    SPELL_DEVOURING_FLAMES_AOE          = 90945,
    SPELL_DEVOURING_FLAMES              = 90950,
    SPELL_VALIONAS_FLAME                = 75321
};

enum DrahgaTexts
{
    // Drahga
    SAY_AGGRO                           = 1,
    SAY_ANNOUNCE_INVOCATION_OF_FLAME    = 2,
    SAY_INVOCATION_OF_FLAME             = 3,
    SAY_VALIONA_INTRO                   = 4,
    SAY_SLAY                            = 5,
    SAY_DEATH                           = 6,

    // Valiona
    SAY_VALIONA_AGGRO                   = 0,
    SAY_ANNOUNCE_DEVOURING_FLAMES       = 1,
    SAY_VALIONA_FLEE                    = 2
};

enum DrahgaEvents
{
    // Drahga
    EVENT_BURNING_SHADOWBOLT = 1,
    EVENT_INVOCATION_OF_FLAME,

    // Valiona
    EVENT_MOVE_INTRO,
    EVENT_SHREDDING_SWIPE,
    EVENT_DEVOURING_FLAMES,

    // Invoked Flaming Spirit
    EVENT_CHASE_PLAYER
};

enum DrahgaPhases
{
    PHASE_ONE = 1,
    PHASE_TWO,
    PHASE_THREE
};

enum DrahgaActions
{
    // Drahga Shadowburner
    ACTION_SCHEDULE_EVENTS      = 0,
    ACTION_ENTER_PHASE_THREE    = 1,

    // Valiona
    ACTION_DESPAWN              = 0
};

enum DrahgaPoints
{
    POINT_DRAHGA_BORDER = 1,
    POINT_INTRO_1,
    POINT_INTRO_2,
    POINT_LAND,
    POINT_TAKEOFF,
    POINT_FLEE
};

enum DrahgaMisc
{
    PHASE_TWO_HEALTH_PCT        = 30,
    VALIONA_FLEE_HEALTH_PCT     = 20,
    FLAMING_SPIRIT_THREAT       = 1500000
};

Position const DrahgaPos        = { -402.139f, -668.642f, 266.1214f, 0.0f };
Position const ValionaSummonPos = { -377.974f, -668.2292f, 195.078f, 0.3316126f };
Position const ValionaPos1      = { -376.5573f, -662.6962f, 263.1957f, 0.0f };
Position const ValionaPos2      = { -438.9549f, -697.1077f, 284.6884f, 0.0f };
Position const LandingPos       = { -434.099f, -702.906f, 268.767f, 0.0f };
Position const FleePos          = { -364.273f, -646.503f, 286.193f, 0.0f };

struct boss_drahga_shadowburner : public BossAI
{
    boss_drahga_shadowburner(Creature* creature) : BossAI(creature, DATA_DRAHGA_SHADOWBURNER), _phase(PHASE_ONE) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _phase = PHASE_ONE;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* who) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_AGGRO, who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        events.ScheduleEvent(EVENT_BURNING_SHADOWBOLT, 3000);
        events.ScheduleEvent(EVENT_INVOCATION_OF_FLAME, 10000);
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (Creature* valiona = instance->GetCreature(DATA_VALIONA))
            valiona->DespawnOrUnsummon();
        _JustDied();
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        if (Creature* valiona = instance->GetCreature(DATA_VALIONA))
            if (valiona->IsAIEnabled)
                valiona->AI()->DoAction(ACTION_DESPAWN);

        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        BossAI::EnterEvadeMode();
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        // Valiona leaves on her own and is not part of the list the boss despawns
        if (summon->GetEntry() == NPC_VALIONA)
            return;

        summons.Summon(summon);

        if (summon->GetEntry() == NPC_DEVOURING_FLAMES)
        {
            if (Creature* valiona = instance->GetCreature(DATA_VALIONA))
            {
                valiona->SetFacingToObject(summon);
                if (valiona->IsAIEnabled)
                    valiona->AI()->Talk(SAY_ANNOUNCE_DEVOURING_FLAMES);
                valiona->CastSpell(summon, SPELL_DEVOURING_FLAMES, false);
            }
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (_phase == PHASE_ONE && me->HealthBelowPctDamaged(PHASE_TWO_HEALTH_PCT, damage))
        {
            _phase = PHASE_TWO;
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(POINT_DRAHGA_BORDER, DrahgaPos);
            if (Creature* valiona = me->SummonCreature(NPC_VALIONA, ValionaSummonPos, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
            {
                valiona->SetHover(true);
                valiona->SetDisableGravity(true);
            }
        }

        // Drahga may not die before Valiona has left him
        if (_phase != PHASE_THREE && damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void MovementInform(uint32 type, uint32 point) OVERRIDE
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        if (point == POINT_DRAHGA_BORDER)
        {
            Talk(SAY_VALIONA_INTRO);
            if (Creature* valiona = instance->GetCreature(DATA_VALIONA))
                DoCast(valiona, SPELL_RIDE_VEHICLE, true);
        }
    }

    void DoAction(int32 action) OVERRIDE
    {
        switch (action)
        {
            case ACTION_SCHEDULE_EVENTS:
                events.ScheduleEvent(EVENT_INVOCATION_OF_FLAME, 1);
                events.ScheduleEvent(EVENT_BURNING_SHADOWBOLT, 1);
                break;
            case ACTION_ENTER_PHASE_THREE:
                _phase = PHASE_THREE;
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

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BURNING_SHADOWBOLT:
                    DoCast(me, SPELL_BURNING_SHADOWBOLT);
                    events.ScheduleEvent(EVENT_BURNING_SHADOWBOLT, 2500);
                    break;
                case EVENT_INVOCATION_OF_FLAME:
                    Talk(SAY_ANNOUNCE_INVOCATION_OF_FLAME);
                    Talk(SAY_INVOCATION_OF_FLAME);
                    DoCast(me, SPELL_INVOCATION_OF_FLAME_SUMMON);
                    events.ScheduleEvent(EVENT_INVOCATION_OF_FLAME, 29000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    uint8 _phase;
};

// Valiona carries Drahga, lands, fights with him on her back and flies away when she has lost most of her health
struct npc_drahga_valiona : public ScriptedAI
{
    explicit npc_drahga_valiona(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _finished(false) { }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        me->SetSpeed(MOVE_FLIGHT, 0.64285f);
        me->SetDisableGravity(true);
        me->SetHover(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) OVERRIDE
    {
        if (!passenger)
            return;

        if (apply)
        {
            passenger->CastSpell(passenger, SPELL_TWILIGHT_PROTECTION, true);
            passenger->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            _events.ScheduleEvent(EVENT_MOVE_INTRO, 5000);
        }
        else
        {
            passenger->RemoveAurasDueToSpell(SPELL_TWILIGHT_PROTECTION);
            passenger->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }
    }

    void MovementInform(uint32 type, uint32 point) OVERRIDE
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (point)
        {
            case POINT_INTRO_1:
                DoZoneInCombat();
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->GetMotionMaster()->MovePoint(POINT_INTRO_2, ValionaPos2);
                break;
            case POINT_INTRO_2:
                me->GetMotionMaster()->MoveLand(POINT_LAND, LandingPos);
                break;
            case POINT_LAND:
                me->SetDisableGravity(false);
                me->SetHover(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();

                if (Creature* drahga = _instance->GetCreature(DATA_DRAHGA_SHADOWBURNER))
                    if (drahga->IsAIEnabled)
                        drahga->AI()->DoAction(ACTION_SCHEDULE_EVENTS);

                _events.ScheduleEvent(EVENT_SHREDDING_SWIPE, 1000);
                _events.ScheduleEvent(EVENT_DEVOURING_FLAMES, 15500);
                break;
            case POINT_TAKEOFF:
                me->GetMotionMaster()->MovePoint(POINT_FLEE, FleePos);
                break;
            case POINT_FLEE:
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (!_finished && me->HealthBelowPctDamaged(VALIONA_FLEE_HEALTH_PCT, damage))
        {
            _finished = true;
            Talk(SAY_VALIONA_FLEE);
            DoCast(me, SPELL_TWILIGHT_SHIFT, true);
            me->AttackStop();
            me->InterruptNonMeleeSpells(true);
            me->SetReactState(REACT_PASSIVE);
            _events.Reset();
            me->RemoveAurasDueToSpell(SPELL_RIDE_VEHICLE);
            me->SetDisableGravity(true);
            me->SetHover(true);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveTakeoff(POINT_TAKEOFF, Position(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 12.0f, me->GetOrientation()));

            if (Creature* drahga = _instance->GetCreature(DATA_DRAHGA_SHADOWBURNER))
            {
                drahga->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                drahga->SetReactState(REACT_AGGRESSIVE);
                if (drahga->IsAIEnabled)
                    drahga->AI()->DoAction(ACTION_ENTER_PHASE_THREE);
            }
        }

        // Valiona must not die
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void DoAction(int32 action) OVERRIDE
    {
        if (action == ACTION_DESPAWN)
        {
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            me->DespawnOrUnsummon(100);
        }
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
                case EVENT_MOVE_INTRO:
                    Talk(SAY_VALIONA_AGGRO);
                    me->GetMotionMaster()->MovePoint(POINT_INTRO_1, ValionaPos1);
                    break;
                case EVENT_SHREDDING_SWIPE:
                    DoCastVictim(SPELL_SHREDDING_SWIPE);
                    _events.ScheduleEvent(EVENT_SHREDDING_SWIPE, 25000);
                    break;
                case EVENT_DEVOURING_FLAMES:
                    if (IsHeroic())
                        DoCast(me, SPELL_DEVOURING_FLAMES_AOE);
                    else if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_VALIONAS_FLAME);
                    _events.ScheduleEvent(EVENT_DEVOURING_FLAMES, 25000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
    bool _finished;
};

// The spirit runs at one player, and blows up and dies where it touches him
struct npc_drahga_invoked_flaming_spirit : public ScriptedAI
{
    explicit npc_drahga_invoked_flaming_spirit(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(true);
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_CHASE_PLAYER, 2000);
    }

    void DamageDealt(Unit* /*target*/, uint32& /*damage*/, DamageEffectType damageType) OVERRIDE
    {
        if (damageType == SPELL_DIRECT_DAMAGE)
            DoCast(me, SPELL_QUIET_SUICIDE, true);
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        me->DespawnOrUnsummon(3000);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_CHASE_PLAYER)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                {
                    DoCast(target, SPELL_FLAMING_FIXATE, true);
                    me->AddThreat(target, float(FLAMING_SPIRIT_THREAT));
                    me->ClearUnitState(UNIT_STATE_CASTING);
                    AttackStart(target);
                }
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// Devouring Flames on heroic goes to one player
class spell_drahga_devouring_flames_targeting : public SpellScript
{
    PrepareSpellScript(spell_drahga_devouring_flames_targeting);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Skyfire::Containers::RandomResizeList(targets, 1);
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_drahga_devouring_flames_targeting::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// The flames hurt less the further the player stands from Valiona
class spell_drahga_devouring_flames : public SpellScript
{
    PrepareSpellScript(spell_drahga_devouring_flames);

    void ChangeDamage()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        float const reduction = std::min(100.0f, target->GetDistance(caster) * 3.0f);
        SetHitDamage(GetHitDamage() - CalculatePct(GetHitDamage(), reduction));
    }

    void Register() OVERRIDE
    {
        OnHit += SpellHitFn(spell_drahga_devouring_flames::ChangeDamage);
    }
};

void AddSC_boss_drahga_shadowburner()
{
    RegisterCreatureAI(boss_drahga_shadowburner);
    RegisterCreatureAI(npc_drahga_valiona);
    RegisterCreatureAI(npc_drahga_invoked_flaming_spirit);
    RegisterSpellScript(spell_drahga_devouring_flames_targeting);
    RegisterSpellScript(spell_drahga_devouring_flames);
}
