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
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "the_stonecore.h"

enum CorborusSpells
{
    // The intro
    SPELL_RING_WYRM_CHARGE              = 81237,
    SPELL_DOOR_BREAK                    = 81232,

    // Corborus
    SPELL_DAMPENING_WAVE                = 82415,
    SPELL_CRYSTAL_BARRAGE               = 86881,
    SPELL_CRYSTAL_BARRAGE_AURA          = 81638,
    SPELL_CRYSTAL_BARRAGE_SHARD         = 92012,
    SPELL_CLEAR_ALL_DEBUFFS             = 34098,
    SPELL_SUBMERGE                      = 81629,
    SPELL_TRASHING_CHARGE_TELEPORT      = 81839,
    SPELL_SUMMON_TRASHING_CHARGE        = 81816,
    SPELL_TRASHING_CHARGE_VISUAL        = 81801,
    SPELL_TRASHING_CHARGE_EFFECT        = 81828,
    SPELL_EMERGE                        = 81948,

    // Rock Borer
    SPELL_ROCK_BORER_EMERGE             = 82185,
    SPELL_ROCK_BORE                     = 80028,

    // Crystal Shard
    SPELL_RANDOM_AGGRO                  = 92112,
    SPELL_CRYSTAL_SHARDS                = 92117,
    SPELL_CRYSTAL_SHARDS_TARGET         = 92116,
    SPELL_CRYSTAL_SHARDS_DAMAGE         = 92122,
    SPELL_PERMANENT_FEIGN_DEATH         = 70628
};

enum CorborusEvents
{
    // The intro
    EVENT_CORBORUS_CHARGE = 1,
    EVENT_CORBORUS_KNOCKBACK,
    EVENT_CORBORUS_FACE_PLAYERS,

    // The fight
    EVENT_DAMPENING_WAVE,
    EVENT_CRYSTAL_BARRAGE,
    EVENT_SUBMERGE,
    EVENT_TELEPORT,
    EVENT_TRASHING_CHARGE,
    EVENT_EMERGE,
    EVENT_ATTACK,

    // Rock Borer
    EVENT_EMERGED,
    EVENT_ROCK_BORE,

    // Crystal Shard
    EVENT_SHARD_ACTIVE
};

uint32 const TrashingChargeCount        = 4;
uint32 const CrystalBarrageShardTicks   = 5;    // the aura ticks every tenth of a second, a shard comes every half second

struct boss_corborus : public BossAI
{
    boss_corborus(Creature* creature) : BossAI(creature, DATA_CORBORUS), _countTrashingCharge(0), _intro(false) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _countTrashingCharge = 0;
        _intro = false;

        // He stays behind the rock until the party reaches Millhouse's last stand
        if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_PROGRESS_CORBORUS_INTRO)
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_DAMPENING_WAVE, 10000);
        events.ScheduleEvent(EVENT_CRYSTAL_BARRAGE, 15000);
        events.ScheduleEvent(EVENT_SUBMERGE, 36000);
    }

    // The instance puts a fresh Corborus where the intro ended half a minute after a wipe
    void EnterEvadeMode() OVERRIDE
    {
        if (!_EnterEvadeMode())
            return;

        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->SetBossState(DATA_CORBORUS, FAIL);
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
    }

    void DoAction(int32 action) OVERRIDE
    {
        if (action != ACTION_CORBORUS_INTRO)
            return;

        _intro = true;

        if (Creature* millhouse = instance->GetCreature(DATA_MILLHOUSE_MANASTORM))
        {
            millhouse->InterruptNonMeleeSpells(true);
            millhouse->RemoveAllAuras();
            millhouse->HandleEmoteCommand(EMOTE_ONESHOT_KNOCKDOWN);
        }

        events.ScheduleEvent(EVENT_CORBORUS_CHARGE, 1000);
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        BossAI::JustSummoned(summon);

        if (summon->GetEntry() == NPC_THRASHING_CHARGE)
            summon->CastSpell(summon, SPELL_TRASHING_CHARGE_EFFECT);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim() && !_intro)
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CORBORUS_CHARGE:
                    // Millhouse and his friends face the door as Corborus breaks through it
                    instance->SetData(DATA_MILLHOUSE_EVENT_FACE, 0);
                    instance->SetData(DATA_CORBORUS_ROCKDOOR, 0);
                    if (Creature* worldTrigger = me->FindNearestCreature(NPC_WORLD_TRIGGER, 60.0f))
                        worldTrigger->CastSpell(worldTrigger, SPELL_DOOR_BREAK, true);

                    DoCast(me, SPELL_RING_WYRM_CHARGE, true);
                    events.ScheduleEvent(EVENT_CORBORUS_KNOCKBACK, 1000);
                    break;
                case EVENT_CORBORUS_KNOCKBACK:
                    instance->SetData(DATA_MILLHOUSE_EVENT_KNOCKBACK, 0);
                    events.ScheduleEvent(EVENT_CORBORUS_FACE_PLAYERS, 2000);
                    break;
                case EVENT_CORBORUS_FACE_PLAYERS:
                    me->SetFacingTo(CorborusRespawnPos.GetOrientation());
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NOT_SELECTABLE);
                    instance->SetData(DATA_MILLHOUSE_EVENT_DESPAWN, 0);
                    _intro = false;
                    break;
                case EVENT_DAMPENING_WAVE:
                    DoCastAOE(SPELL_DAMPENING_WAVE);
                    events.ScheduleEvent(EVENT_DAMPENING_WAVE, 15000);
                    break;
                case EVENT_CRYSTAL_BARRAGE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                    {
                        me->StopMoving();
                        DoCast(target, SPELL_CRYSTAL_BARRAGE);
                    }
                    events.ScheduleEvent(EVENT_CRYSTAL_BARRAGE, 10000);
                    break;
                case EVENT_SUBMERGE:
                    events.RescheduleEvent(EVENT_DAMPENING_WAVE, 35000);
                    events.RescheduleEvent(EVENT_CRYSTAL_BARRAGE, 30000);
                    events.ScheduleEvent(EVENT_SUBMERGE, 100000);

                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    DoCast(me, SPELL_CLEAR_ALL_DEBUFFS);
                    me->AttackStop();
                    DoCast(me, SPELL_SUBMERGE);

                    _countTrashingCharge = 0;
                    events.ScheduleEvent(EVENT_TELEPORT, 500);
                    break;
                case EVENT_TELEPORT:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_TRASHING_CHARGE_TELEPORT);
                    ++_countTrashingCharge;

                    if (_countTrashingCharge <= TrashingChargeCount)
                        events.ScheduleEvent(EVENT_TRASHING_CHARGE, 1000);
                    else
                        events.ScheduleEvent(EVENT_EMERGE, 2500);
                    break;
                case EVENT_TRASHING_CHARGE:
                    DoCast(me, SPELL_SUMMON_TRASHING_CHARGE);
                    DoCast(me, SPELL_TRASHING_CHARGE_VISUAL);
                    events.ScheduleEvent(EVENT_TELEPORT, 5000);
                    break;
                case EVENT_EMERGE:
                    me->RemoveAllAuras();
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    DoCast(me, SPELL_EMERGE);
                    events.ScheduleEvent(EVENT_ATTACK, 2500);
                    break;
                case EVENT_ATTACK:
                    me->SetReactState(REACT_AGGRESSIVE);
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
    uint32 _countTrashingCharge;
    bool _intro;
};

struct npc_corborus_rock_borer : public ScriptedAI
{
    explicit npc_corborus_rock_borer(Creature* creature) : ScriptedAI(creature)
    {
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* corborus = instance->GetCreature(DATA_CORBORUS))
                corborus->AI()->JustSummoned(me);

        _events.ScheduleEvent(EVENT_EMERGED, 1200);
        _events.ScheduleEvent(EVENT_ROCK_BORE, 17000);
        DoZoneInCombat();
        DoCast(me, SPELL_ROCK_BORER_EMERGE);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim() && me->GetReactState() != REACT_PASSIVE)
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EMERGED:
                    me->RemoveAurasDueToSpell(SPELL_ROCK_BORER_EMERGE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_ROCK_BORE:
                    DoCastVictim(SPELL_ROCK_BORE);
                    _events.ScheduleEvent(EVENT_ROCK_BORE, 17000);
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

// Crystal Barrage's shards run at the player they were drawn to and burst there
struct npc_corborus_crystal_shard : public ScriptedAI
{
    explicit npc_corborus_crystal_shard(Creature* creature) : ScriptedAI(creature), _active(false)
    {
        SetCombatMovement(false);
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        if (Unit* target = me->SelectNearestPlayer(80.0f))
            target->CastSpell(me, SPELL_RANDOM_AGGRO, true);

        DoCast(me, SPELL_CRYSTAL_SHARDS, true);
        _events.ScheduleEvent(EVENT_SHARD_ACTIVE, 3200);
    }

    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) OVERRIDE
    {
        if (spell->Id != SPELL_CRYSTAL_SHARDS_TARGET)
            return;

        DoCast(me, SPELL_CRYSTAL_SHARDS_DAMAGE, true);
        DoCast(me, SPELL_PERMANENT_FEIGN_DEATH, true);
        me->DespawnOrUnsummon(3500);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        UpdateVictim();

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_SHARD_ACTIVE)
            {
                _active = true;
                SetCombatMovement(true);
                if (Unit* victim = me->GetVictim())
                    me->GetMotionMaster()->MoveChase(victim);
            }
        }

        if (_active)
            DoSpellAttackIfReady(SPELL_CRYSTAL_SHARDS_TARGET);
    }

private:
    EventMap _events;
    bool _active;
};

// In heroic mode the Crystal Barrage drops a Crystal Shard every half second
class spell_corborus_crystal_barrage : public AuraScript
{
    PrepareAuraScript(spell_corborus_crystal_barrage);

    bool Validate(SpellInfo const* /*spellInfo*/) OVERRIDE
    {
        return sSpellMgr->GetSpellInfo(SPELL_CRYSTAL_BARRAGE_SHARD) != NULL;
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->GetMap()->IsHeroic() || aurEff->GetTickNumber() % CrystalBarrageShardTicks)
            return;

        caster->CastSpell(caster, SPELL_CRYSTAL_BARRAGE_SHARD, true);
    }

    void Register() OVERRIDE
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_corborus_crystal_barrage::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_corborus()
{
    RegisterCreatureAI(boss_corborus);
    RegisterCreatureAI(npc_corborus_rock_borer);
    RegisterCreatureAI(npc_corborus_crystal_shard);
    RegisterAuraScript(spell_corborus_crystal_barrage);
}
