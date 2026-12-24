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
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "throne_of_the_tides.h"

enum ErunakTexts
{
    SAY_ERUNAK_FREED    = 0,
    SAY_ERUNAK_VICTORY  = 1
};

enum GhurshaTexts
{
    SAY_PHASE           = 0,
    SAY_KILL            = 1,
    SAY_DEATH           = 2,
    SAY_ENSLAVE         = 3,
    SAY_FOG             = 4
};

enum ErunakGhurshaSpells
{
    // Erunak Stonespeaker
    SPELL_EARTH_SHARDS          = 84931,
    SPELL_EARTH_SHARDS_AURA     = 84935,
    SPELL_EMBERSTRIKE           = 76165,
    SPELL_LAVA_BOLT             = 76171,
    SPELL_MAGMA_SPLASH          = 76170,

    // Mindbender Ghur'sha
    SPELL_ENSLAVE               = 76207,
    SPELL_ENSLAVE_BUFF          = 76213,
    SPELL_ABSORB_MAGIC          = 76307,
    SPELL_MIND_FOG              = 76234,
    SPELL_MIND_FOG_AURA         = 76230,
    SPELL_MIND_FOG_VISUAL       = 76231,
    SPELL_UNRELENTING_AGONY     = 76339
};

enum ErunakGhurshaEvents
{
    EVENT_EARTH_SHARDS = 1,
    EVENT_EMBERSTRIKE,
    EVENT_LAVA_BOLT,
    EVENT_MAGMA_SPLASH,

    EVENT_ENSLAVE,
    EVENT_ABSORB_MAGIC,
    EVENT_MIND_FOG,
    EVENT_UNRELENTING_AGONY,

    EVENT_DESPAWN
};

// A charmed player is let go below half of their health.
uint32 const EnslaveReleasePercent = 50;
uint32 const EnslaveCheckMs = 500;
uint32 const AbsorbMagicHealFactor = 3;

enum ErunakGhurshaMisc
{
    ACTION_GHURSHA_START    = 1,
    ACTION_ERUNAK_RESET     = 2,
    ERUNAK_PHASE_PERCENT    = 50,
    EARTH_SHARDS_MS         = 5000,
    FACTION_FRIENDLY_TO_ALL = 35
};

// Erunak fights alone until half of his health is gone, then Ghur'sha leaves him and takes over the fight.
struct boss_erunak_stonespeaker : public ScriptedAI
{
    boss_erunak_stonespeaker(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _handedOver(false)
    {
        ApplyTotTBossImmunities(me);
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
        if (_handedOver || (_instance && _instance->GetBossState(DATA_MINDBENDER_GHURSHA) == DONE))
            me->setFaction(FACTION_FRIENDLY_TO_ALL);
        else
            me->RestoreFaction();
    }

    void DoAction(int32 action) OVERRIDE
    {
        // the party wiped on Ghur'sha: Erunak is back at the start of the fight
        if (action == ACTION_ERUNAK_RESET)
        {
            _handedOver = false;
            me->SetFullHealth();
            EnterEvadeMode();
        }
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        if (_instance)
            _instance->SetBossState(DATA_MINDBENDER_GHURSHA, IN_PROGRESS);

        _events.ScheduleEvent(EVENT_EARTH_SHARDS, 8000);
        _events.ScheduleEvent(EVENT_EMBERSTRIKE, 11000);
        _events.ScheduleEvent(EVENT_LAVA_BOLT, 13000);
        _events.ScheduleEvent(EVENT_MAGMA_SPLASH, 6000);
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() != TypeID::TYPEID_PLAYER || !_instance)
            return;

        if (Creature* ghursha = ObjectAccessor::GetCreature(*me, _instance->GetData64(DATA_MINDBENDER_GHURSHA)))
            ghursha->AI()->Talk(SAY_KILL);
    }

    void EnterEvadeMode() OVERRIDE
    {
        _events.Reset();
        ScriptedAI::EnterEvadeMode();
        if (_instance && !_handedOver && _instance->GetBossState(DATA_MINDBENDER_GHURSHA) == IN_PROGRESS)
            _instance->SetBossState(DATA_MINDBENDER_GHURSHA, NOT_STARTED);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        if (!_handedOver && me->HealthBelowPct(ERUNAK_PHASE_PERCENT))
        {
            HandOverToGhursha();
            return;
        }

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EARTH_SHARDS:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_EARTH_SHARDS);
                    _events.ScheduleEvent(EVENT_EARTH_SHARDS, 20000);
                    break;
                case EVENT_EMBERSTRIKE:
                    DoCastVictim(SPELL_EMBERSTRIKE);
                    _events.ScheduleEvent(EVENT_EMBERSTRIKE, 11000);
                    break;
                case EVENT_LAVA_BOLT:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_LAVA_BOLT);
                    _events.ScheduleEvent(EVENT_LAVA_BOLT, 14000);
                    break;
                case EVENT_MAGMA_SPLASH:
                    DoCast(me, SPELL_MAGMA_SPLASH);
                    _events.ScheduleEvent(EVENT_MAGMA_SPLASH, 13000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void HandOverToGhursha()
    {
        _handedOver = true;
        _events.Reset();
        Talk(SAY_ERUNAK_FREED);
        me->setFaction(FACTION_FRIENDLY_TO_ALL);
        ScriptedAI::EnterEvadeMode();

        if (!_instance)
            return;

        if (Creature* ghursha = ObjectAccessor::GetCreature(*me, _instance->GetData64(DATA_MINDBENDER_GHURSHA)))
            ghursha->AI()->DoAction(ACTION_GHURSHA_START);
    }

    InstanceScript* _instance;
    EventMap _events;
    bool _handedOver;
};


struct boss_mindbender_ghursha : public BossAI
{
    boss_mindbender_ghursha(Creature* creature) : BossAI(creature, DATA_MINDBENDER_GHURSHA), _leftErunak(false), _enslaveCheckTimer(0)
    {
        ApplyTotTBossImmunities(me);
    }

    void Reset() OVERRIDE
    {
        _Reset();
        _enslaved.clear();
        // he rides inside Erunak until Erunak has lost half of his health
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        if (!instance)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        // after a wipe he goes back into Erunak's head and Erunak starts the fight over
        if (_leftErunak && instance->GetBossState(DATA_MINDBENDER_GHURSHA) != DONE)
        {
            _leftErunak = false;
            if (Creature* erunak = ObjectAccessor::GetCreature(*me, instance->GetData64(DATA_ERUNAK_STONESPEAKER)))
            {
                me->EnterVehicle(erunak, 0);
                erunak->AI()->DoAction(ACTION_ERUNAK_RESET);
            }
        }
    }

    void DoAction(int32 action) OVERRIDE
    {
        if (action != ACTION_GHURSHA_START)
            return;

        _leftErunak = true;
        me->ExitVehicle();
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = me->SelectNearestTarget(100.0f))
            AttackStart(target);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_PHASE);
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_ENSLAVE, 13000);
        events.ScheduleEvent(EVENT_ABSORB_MAGIC, 20000);
        events.ScheduleEvent(EVENT_MIND_FOG, urand(6000, 12000));
        events.ScheduleEvent(EVENT_UNRELENTING_AGONY, 10000);
        _enslaveCheckTimer = EnslaveCheckMs;
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void EnterEvadeMode() OVERRIDE
    {
        // Nothing releases the enslaved players once he has reset, so the buff would stay on them for good
        if (instance)
        {
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ENSLAVE);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ENSLAVE_BUFF);
        }
        BossAI::EnterEvadeMode();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH);
        if (instance)
        {
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ENSLAVE);
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ENSLAVE_BUFF);
            if (Creature* erunak = ObjectAccessor::GetCreature(*me, instance->GetData64(DATA_ERUNAK_STONESPEAKER)))
                erunak->AI()->Talk(SAY_ERUNAK_VICTORY);
        }
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        if (_enslaveCheckTimer <= diff)
        {
            ReleaseWeakEnslaved();
            _enslaveCheckTimer = EnslaveCheckMs;
        }
        else
            _enslaveCheckTimer -= diff;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENSLAVE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    {
                        Talk(SAY_ENSLAVE);
                        DoCast(target, SPELL_ENSLAVE);
                        me->AddAura(SPELL_ENSLAVE_BUFF, target);
                        _enslaved.push_back(target->GetGUID());
                    }
                    events.ScheduleEvent(EVENT_ENSLAVE, 31000);
                    break;
                case EVENT_ABSORB_MAGIC:
                    DoCast(me, SPELL_ABSORB_MAGIC);
                    events.ScheduleEvent(EVENT_ABSORB_MAGIC, 15000);
                    break;
                case EVENT_MIND_FOG:
                    Talk(SAY_FOG);
                    DoCast(me, SPELL_MIND_FOG);
                    events.ScheduleEvent(EVENT_MIND_FOG, urand(23000, 25000));
                    break;
                case EVENT_UNRELENTING_AGONY:
                    DoCast(me, SPELL_UNRELENTING_AGONY);
                    events.ScheduleEvent(EVENT_UNRELENTING_AGONY, 30000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    // Enslave holds a player until the spell is cancelled or the player drops below half of their health
    void ReleaseWeakEnslaved()
    {
        for (std::vector<uint64>::iterator itr = _enslaved.begin(); itr != _enslaved.end();)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, *itr);
            if (!player || !player->IsAlive() || !player->HasAura(SPELL_ENSLAVE))
            {
                if (player)
                    player->RemoveAurasDueToSpell(SPELL_ENSLAVE_BUFF);
                itr = _enslaved.erase(itr);
            }
            else if (player->HealthBelowPct(EnslaveReleasePercent))
            {
                player->RemoveAurasDueToSpell(SPELL_ENSLAVE);
                player->RemoveAurasDueToSpell(SPELL_ENSLAVE_BUFF);
                itr = _enslaved.erase(itr);
            }
            else
                ++itr;
        }
    }

    std::vector<uint64> _enslaved;
    bool _leftErunak;
    uint32 _enslaveCheckTimer;
};

// Absorb Magic shields Ghur'sha and heals him for three times what it took in when it ends
class spell_ghursha_absorb_magic : public AuraScript
{
    PrepareAuraScript(spell_ghursha_absorb_magic);

    void HandleAbsorbed(AuraEffect* /*aurEff*/, DamageInfo& /*dmgInfo*/, uint32& absorbAmount)
    {
        _absorbed += absorbAmount;
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (_absorbed && target->IsAlive())
            target->HealBySpell(target, GetSpellInfo(), _absorbed * AbsorbMagicHealFactor);
    }

    void Register() OVERRIDE
    {
        AfterEffectAbsorb += AuraEffectAbsorbFn(spell_ghursha_absorb_magic::HandleAbsorbed, EFFECT_0);
        OnEffectRemove += AuraEffectRemoveFn(spell_ghursha_absorb_magic::HandleRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }

    uint32 _absorbed = 0;
};

struct npc_erunak_earth_shards : public ScriptedAI
{
    explicit npc_erunak_earth_shards(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
        DoCast(me, SPELL_EARTH_SHARDS_AURA, true);
        _events.ScheduleEvent(EVENT_DESPAWN, EARTH_SHARDS_MS);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_DESPAWN)
            me->DespawnOrUnsummon();
    }

private:
    EventMap _events;
};

struct npc_ghursha_mind_fog : public ScriptedAI
{
    explicit npc_ghursha_mind_fog(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void Reset() OVERRIDE
    {
        DoCast(me, SPELL_MIND_FOG_AURA, true);
        DoCast(me, SPELL_MIND_FOG_VISUAL, true);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

void AddSC_boss_mindbender_ghursha()
{
    RegisterCreatureAI(boss_erunak_stonespeaker);
    RegisterCreatureAI(boss_mindbender_ghursha);
    RegisterAuraScript(spell_ghursha_absorb_magic);
    RegisterCreatureAI(npc_erunak_earth_shards);
    RegisterCreatureAI(npc_ghursha_mind_fog);
}
