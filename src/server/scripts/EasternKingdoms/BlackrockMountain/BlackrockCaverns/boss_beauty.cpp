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
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "blackrock_caverns.h"

enum BeautySounds
{
    SOUND_AGGRO = 18559,
    SOUND_DEATH = 18563
};

enum BeautySpells
{
    // Beauty
    SPELL_TERRIFYING_ROAR           = 76028,
    SPELL_BERSERKER_CHARGE          = 76030,
    SPELL_MAGMA_SPIT                = 76031,
    SPELL_FLAMEBREAK                = 76032,

    // Lucky, Spot and Buster
    SPELL_LAVA_DROOL                = 76628,
    SPELL_LITTLE_BIG_FLAME_BREATH   = 76665,

    // The four missiles that the spit throws when it ends
    SPELL_MAGMA_SPIT_MISSILE_1      = 76058,
    SPELL_MAGMA_SPIT_MISSILE_2      = 76072,
    SPELL_MAGMA_SPIT_MISSILE_3      = 76074,
    SPELL_MAGMA_SPIT_MISSILE_4      = 76076
};

enum BeautyEvents
{
    // Beauty
    EVENT_TERRIFYING_ROAR = 1,
    EVENT_BERSERKER_CHARGE,
    EVENT_MAGMA_SPIT,
    EVENT_FLAMEBREAK,

    // Lucky, Spot and Buster
    EVENT_LAVA_DROOL,
    EVENT_LITTLE_BIG_FLAME_BREATH
};

enum BeautyMisc
{
    PUPPY_WANDER_RADIUS = 5
};

Position const LuckyPosition    = { 116.337f, 567.625f, 76.4501f, 3.49996f };
Position const SpotPosition     = { 124.778f, 577.594f, 76.425f, 6.00992f };
Position const BusterPosition   = { 116.316f, 592.533f, 76.2866f, 4.00554f };
Position const RuntyPosition    = { 84.4645f, 612.958f, 76.8778f, 0.0431063f };

struct boss_beauty : public BossAI
{
    boss_beauty(Creature* creature) : BossAI(creature, DATA_BEAUTY) { }

    // Her puppies are not static spawns: a wipe brings them back with her
    void Reset() OVERRIDE
    {
        _Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        if (!me->IsAlive())
            return;

        SummonPuppy(NPC_LUCKY, LuckyPosition, true);
        SummonPuppy(NPC_SPOT, SpotPosition, true);

        if (!IsHeroic())
            SummonPuppy(NPC_BUSTER, BusterPosition, true);

        SummonPuppy(NPC_RUNTY, RuntyPosition, false);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        DoPlaySoundToSet(me, SOUND_AGGRO);

        events.ScheduleEvent(EVENT_MAGMA_SPIT, 10000);
        events.ScheduleEvent(EVENT_BERSERKER_CHARGE, 15000);
        events.ScheduleEvent(EVENT_FLAMEBREAK, 21000);
        events.ScheduleEvent(EVENT_TERRIFYING_ROAR, 36000);

        // The puppies join her at once
        for (uint64 guid : summons)
            if (Creature* puppy = Unit::GetCreature(*me, guid))
                if (puppy->GetEntry() != NPC_RUNTY && !puppy->IsInCombat() && puppy->IsAIEnabled)
                    puppy->AI()->DoZoneInCombat();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_MAGMA_SPIT);
        DoPlaySoundToSet(me, SOUND_DEATH);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_MAGMA_SPIT);
        summons.DespawnAll();
        BossAI::EnterEvadeMode();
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
                case EVENT_MAGMA_SPIT:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -int32(SPELL_MAGMA_SPIT)))
                        DoCast(target, SPELL_MAGMA_SPIT);
                    events.ScheduleEvent(EVENT_MAGMA_SPIT, urand(7000, 9000));
                    break;
                case EVENT_BERSERKER_CHARGE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 100.0f, true))
                        DoCast(target, SPELL_BERSERKER_CHARGE);
                    events.ScheduleEvent(EVENT_BERSERKER_CHARGE, urand(15000, 21000));
                    break;
                case EVENT_FLAMEBREAK:
                    DoCast(me, SPELL_FLAMEBREAK);
                    events.ScheduleEvent(EVENT_FLAMEBREAK, urand(15000, 21000));
                    break;
                case EVENT_TERRIFYING_ROAR:
                    DoCast(me, SPELL_TERRIFYING_ROAR);
                    events.ScheduleEvent(EVENT_TERRIFYING_ROAR, urand(31000, 33000));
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
    void SummonPuppy(uint32 entry, Position const& pos, bool wander)
    {
        if (Creature* puppy = me->SummonCreature(entry, pos, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
            if (wander)
                puppy->GetMotionMaster()->MoveRandom(float(PUPPY_WANDER_RADIUS));
    }
};

// Lucky, Spot and Buster: on heroic they bring Beauty into the fight, on normal they fight on their own
struct npc_beauty_puppy : public ScriptedAI
{
    explicit npc_beauty_puppy(Creature* creature) : ScriptedAI(creature)
    {
        if (!IsHeroic())
            me->SetNoCallAssistance(true);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        if (IsHeroic())
            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* beauty = instance->GetCreature(DATA_BEAUTY))
                    if (beauty->IsAIEnabled)
                        beauty->AI()->DoZoneInCombat();

        _events.ScheduleEvent(EVENT_LAVA_DROOL, urand(5500, 6500));
        _events.ScheduleEvent(EVENT_LITTLE_BIG_FLAME_BREATH, urand(7000, 9000));
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LAVA_DROOL:
                    DoCast(me, SPELL_LAVA_DROOL);
                    _events.ScheduleEvent(EVENT_LAVA_DROOL, urand(12000, 13000));
                    break;
                case EVENT_LITTLE_BIG_FLAME_BREATH:
                    DoCastVictim(SPELL_LITTLE_BIG_FLAME_BREATH);
                    _events.ScheduleEvent(EVENT_LITTLE_BIG_FLAME_BREATH, urand(11000, 12000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// The spit lands in four places around the player when its poison ends
class spell_beauty_magma_spit : public AuraScript
{
    PrepareAuraScript(spell_beauty_magma_spit);

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_MAGMA_SPIT_MISSILE_1, true);
        target->CastSpell(target, SPELL_MAGMA_SPIT_MISSILE_2, true);
        target->CastSpell(target, SPELL_MAGMA_SPIT_MISSILE_3, true);
        target->CastSpell(target, SPELL_MAGMA_SPIT_MISSILE_4, true);
    }

    void Register() OVERRIDE
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_beauty_magma_spit::AfterRemove, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_beauty()
{
    RegisterCreatureAI(boss_beauty);
    RegisterCreatureAI(npc_beauty_puppy);
    RegisterAuraScript(spell_beauty_magma_spit);
}
