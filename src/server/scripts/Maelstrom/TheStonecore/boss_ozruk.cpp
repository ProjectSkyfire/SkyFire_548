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
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "the_stonecore.h"

enum OzrukSpells
{
    // Ozruk
    SPELL_ELEMENTIUM_BULWARK        = 78939,
    SPELL_GROUND_SLAM               = 78903,
    SPELL_ELEMENTIUM_SPIKE_SHIELD   = 78835,
    SPELL_SHATTER                   = 78807,
    SPELL_ENRAGE                    = 80467,
    SPELL_PARALYZE                  = 92426,
    SPELL_PARALYZE_DAMAGE           = 94661
};

enum OzrukTexts
{
    SAY_AGGRO                   = 0,
    SAY_ELEMENTIUM_BULWARK      = 1,
    SAY_ELEMENTIUM_SPIKE_SHIELD = 2,
    SAY_ENRAGE                  = 3,
    SAY_DEATH                   = 4
};

enum OzrukEvents
{
    EVENT_ELEMENTIUM_BULWARK = 1,
    EVENT_GROUND_SLAM,
    EVENT_ELEMENTIUM_SPIKE_SHIELD,
    EVENT_PARALYZE,
    EVENT_SHATTER,
    EVENT_ENRAGE,

    // Rupture Controller
    EVENT_RUPTURE_STEP
};

enum OzrukMisc
{
    ENRAGE_HEALTH_PCT       = 25,
    SPIKE_SHIELD_PARALYZE   = 7000,
    SPIKE_SHIELD_DURATION   = 10000,
    SPIKE_SHIELD_SEATS_MS   = 10000,

    RUPTURE_STEPS           = 10,
    RUPTURE_STEP_MS         = 100,
    RUPTURE_LINES           = 3
};

float const RuptureStepDistance = 8.0f;
float const RuptureLineSpread   = 0.2f;

struct boss_ozruk : public BossAI
{
    boss_ozruk(Creature* creature) : BossAI(creature, DATA_OZRUK), _enraged(false) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _enraged = false;
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* who) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_AGGRO, who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(EVENT_ELEMENTIUM_BULWARK, 5000);
        events.ScheduleEvent(EVENT_GROUND_SLAM, 10000);
        events.ScheduleEvent(EVENT_ELEMENTIUM_SPIKE_SHIELD, 13000);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        BossAI::EnterEvadeMode();
    }

    void JustDied(Unit* killer) OVERRIDE
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH, killer);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (!_enraged && me->HealthBelowPctDamaged(ENRAGE_HEALTH_PCT, damage))
        {
            _enraged = true;
            events.ScheduleEvent(EVENT_ENRAGE, 1);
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
                case EVENT_ELEMENTIUM_BULWARK:
                    DoCast(me, SPELL_ELEMENTIUM_BULWARK);
                    Talk(SAY_ELEMENTIUM_BULWARK);
                    break;
                case EVENT_GROUND_SLAM:
                    DoCast(me, SPELL_GROUND_SLAM);
                    break;
                case EVENT_ELEMENTIUM_SPIKE_SHIELD:
                    DoCast(me, SPELL_ELEMENTIUM_SPIKE_SHIELD);
                    Talk(SAY_ELEMENTIUM_SPIKE_SHIELD);
                    SummonSpikes();
                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_PARALYZE, SPIKE_SHIELD_PARALYZE);
                    events.ScheduleEvent(EVENT_SHATTER, SPIKE_SHIELD_DURATION);
                    break;
                case EVENT_PARALYZE:
                    // The shield's own periodic spell does nothing visible: the stun comes from this cast
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    DoCast(me, SPELL_PARALYZE, true);
                    break;
                case EVENT_SHATTER:
                    summons.DespawnEntry(NPC_BOUNCER_SPIKE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoCast(me, SPELL_SHATTER);
                    events.ScheduleEvent(EVENT_ELEMENTIUM_BULWARK, urand(4000, 6000));
                    events.ScheduleEvent(EVENT_GROUND_SLAM, urand(7000, 9000));
                    events.ScheduleEvent(EVENT_ELEMENTIUM_SPIKE_SHIELD, urand(10000, 12000));
                    break;
                case EVENT_ENRAGE:
                    DoCast(me, SPELL_ENRAGE);
                    Talk(SAY_ENRAGE);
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
    // The spikes sit on Ozruk's back as long as the shield lasts
    void SummonSpikes()
    {
        Vehicle* vehicle = me->GetVehicleKit();
        if (!vehicle)
            return;

        uint8 const seats = vehicle->GetAvailableSeatCount();
        for (uint8 i = 0; i < seats; ++i)
            if (TempSummon* spike = me->SummonCreature(NPC_BOUNCER_SPIKE, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, SPIKE_SHIELD_SEATS_MS))
                spike->EnterVehicle(me, int8(i));
    }

    bool _enraged;
};

// Heroic: Ground Slam sets this off in front of Ozruk. Three lines of spikes run out from it, a step every tenth of a second.
struct npc_ozruk_rupture_controller : public ScriptedAI
{
    explicit npc_ozruk_rupture_controller(Creature* creature) : ScriptedAI(creature), _step(0), _facing(0.0f)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        _facing = summoner->GetOrientation();
        _events.ScheduleEvent(EVENT_RUPTURE_STEP, RUPTURE_STEP_MS);
        me->DespawnOrUnsummon(11000);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() != EVENT_RUPTURE_STEP)
            return;

        ++_step;
        float const dist = _step * RuptureStepDistance;
        float angle = _facing - RuptureLineSpread;
        for (uint8 i = 0; i < RUPTURE_LINES; ++i)
        {
            float const x = me->GetPositionX() + std::cos(angle) * dist;
            float const y = me->GetPositionY() + std::sin(angle) * dist;
            float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, me->GetPositionZ() + 3.0f);
            if (z <= INVALID_HEIGHT || std::fabs(z - me->GetPositionZ()) > 5.0f)
                z = me->GetPositionZ();

            me->SummonCreature(NPC_RUPTURE, x, y, z, angle, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 3600);
            angle += RuptureLineSpread;
        }

        if (_step < RUPTURE_STEPS)
            _events.ScheduleEvent(EVENT_RUPTURE_STEP, RUPTURE_STEP_MS);
    }

private:
    EventMap _events;
    uint32 _step;
    float _facing;
};

// A player who is not woken before Paralyze wears off takes damage when the stun ends
class spell_ozruk_paralyze_stun : public AuraScript
{
    PrepareAuraScript(spell_ozruk_paralyze_stun);

    bool Validate(SpellInfo const* /*spellInfo*/) OVERRIDE
    {
        return sSpellMgr->GetSpellInfo(SPELL_PARALYZE_DAMAGE) != NULL;
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AuraRemoveMode::AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* target = GetTarget())
            if (target->GetTypeId() == TypeID::TYPEID_PLAYER)
                target->CastSpell(target, SPELL_PARALYZE_DAMAGE, true);
    }

    void Register() OVERRIDE
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_ozruk_paralyze_stun::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_ozruk()
{
    RegisterCreatureAI(boss_ozruk);
    RegisterCreatureAI(npc_ozruk_rupture_controller);
    RegisterAuraScript(spell_ozruk_paralyze_stun);
}
