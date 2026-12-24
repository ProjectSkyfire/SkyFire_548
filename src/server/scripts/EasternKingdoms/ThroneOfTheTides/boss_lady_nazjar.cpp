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
#include "MotionMaster.h"
#include "Player.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "throne_of_the_tides.h"

enum LadyNazjarTexts
{
    SAY_AGGRO       = 0,
    SAY_KILL        = 1,
    SAY_ADDS        = 2,
    SAY_DEATH       = 3
};

enum LadyNazjarSpells
{
    SPELL_FUNGAL_SPORES         = 76001,
    SPELL_SHOCK_BLAST           = 76008,
    SPELL_SUMMON_GEYSER         = 75722,
    SPELL_GEYSER_VISUAL         = 75699,
    SPELL_GEYSER_ERUPTION       = 75700,
    SPELL_WATERSPOUT_SHIELD     = 75683,
    SPELL_WATERSPOUT_SUMMON     = 90495,
    SPELL_WATERSPOUT_VISUAL     = 90440,
    SPELL_WATERSPOUT_RIDE       = 90479,
    SPELL_WATER_WINDOW_BREAK    = 75808,

    // Naz'jar Honor Guard
    SPELL_ARC_SLASH             = 75907,
    SPELL_ENRAGE                = 75998,

    // Naz'jar Tempest Witch
    SPELL_CHAIN_LIGHTNING       = 75813,
    SPELL_LIGHTNING_SURGE       = 75992
};

enum LadyNazjarEvents
{
    EVENT_GEYSER = 1,
    EVENT_FUNGAL_SPORES,
    EVENT_SHOCK_BLAST,
    EVENT_REENGAGE,

    EVENT_ARC_SLASH,
    EVENT_CHAIN_LIGHTNING,
    EVENT_LIGHTNING_SURGE,

    EVENT_WATERSPOUT_EJECT,
    EVENT_WATERSPOUT_TOUCH
};

enum LadyNazjarMisc
{
    NPC_NAZJAR_TEMPEST_WITCH    = 44404,
    NPC_NAZJAR_HONOR_GUARD      = 40633,
    NPC_WATERSPOUT              = 48571,

    POINT_WATERSPOUT            = 1,

    PHASE_FIRST_PERCENT         = 60,
    PHASE_SECOND_PERCENT        = 30,
    WATERSPOUT_PHASE_MS         = 60000,
    WATERSPOUT_RIDE_MS          = 20500,
    ADD_WAKE_MS                 = 2500
};

// The windows the adds jump through and where they land, then the middle of the room she stands in.
Position const AddWindowPos[3] =
{
    { 249.9375f, 802.25f, 828.8116f, 3.147335f },
    { 191.1979f, 745.6007f, 830.6442f, 1.532863f },
    { 191.8733f, 859.5452f, 831.4933f, 4.705678f }
};

Position const AddLandingPos[3] =
{
    { 208.7847f, 802.2274f, 808.3681f, 3.14f },
    { 191.4826f, 784.6146f, 808.3681f, 1.55f },
    { 191.8229f, 820.0486f, 808.3681f, 4.71f }
};

Position const NazjarCenterPos = { 191.5f, 802.7f, 807.6f, 4.414708f };

struct boss_lady_nazjar : public BossAI
{
    boss_lady_nazjar(Creature* creature) : BossAI(creature, DATA_LADY_NAZJAR), _waterspoutPhases(0), _addsKilled(0), _inTransition(false)
    {
        ApplyTotTBossImmunities(me);
    }

    void Reset() OVERRIDE
    {
        _Reset();
        _waterspoutPhases = 0;
        _addsKilled = 0;
        _inTransition = false;
        me->SetReactState(REACT_AGGRESSIVE);
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_AGGRO);
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleNormalEvents();
    }

    void EnterEvadeMode() OVERRIDE
    {
        RemovePlayerAuras();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode();
        summons.DespawnAll();
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH);
        RemovePlayerAuras();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        summons.Summon(summon);

        if (summon->GetEntry() == NPC_WATERSPOUT)
            SendWaterspout(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE
    {
        if (summon->GetEntry() != NPC_NAZJAR_HONOR_GUARD && summon->GetEntry() != NPC_NAZJAR_TEMPEST_WITCH)
            return;

        ++_addsKilled;
        if (_addsKilled >= 3 && _inTransition)
            events.RescheduleEvent(EVENT_REENGAGE, 1);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        // She cannot be killed before she has been through both waterspout phases
        if (damage >= me->GetHealth() && (_waterspoutPhases < 2 || _inTransition))
            damage = me->GetHealth() - 1;

        if (_inTransition)
            return;

        if ((_waterspoutPhases == 0 && me->HealthBelowPctDamaged(PHASE_FIRST_PERCENT, damage)) ||
            (_waterspoutPhases == 1 && me->HealthBelowPctDamaged(PHASE_SECOND_PERCENT, damage)))
            StartWaterspoutPhase();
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
                case EVENT_GEYSER:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                        DoCast(target, SPELL_SUMMON_GEYSER);
                    events.ScheduleEvent(EVENT_GEYSER, urand(11000, 16000));
                    break;
                case EVENT_FUNGAL_SPORES:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                        DoCast(target, SPELL_FUNGAL_SPORES);
                    events.ScheduleEvent(EVENT_FUNGAL_SPORES, urand(13000, 19000));
                    break;
                case EVENT_SHOCK_BLAST:
                    DoCastVictim(SPELL_SHOCK_BLAST);
                    events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(15000, 16000));
                    break;
                case EVENT_REENGAGE:
                    EndWaterspoutPhase();
                    break;
                default:
                    break;
            }
        }

        if (!_inTransition)
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleNormalEvents()
    {
        events.ScheduleEvent(EVENT_GEYSER, urand(11000, 16000));
        events.ScheduleEvent(EVENT_FUNGAL_SPORES, urand(13000, 19000));
        events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(13000, 16000));
    }

    void RemovePlayerAuras()
    {
        if (!instance)
            return;
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_FUNGAL_SPORES);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_LIGHTNING_SURGE);
    }

    void StartWaterspoutPhase()
    {
        _inTransition = true;
        _addsKilled = 0;
        ++_waterspoutPhases;
        events.Reset();
        me->InterruptNonMeleeSpells(true);
        me->NearTeleportTo(NazjarCenterPos.GetPositionX(), NazjarCenterPos.GetPositionY(), NazjarCenterPos.GetPositionZ(), NazjarCenterPos.GetOrientation());
        Talk(SAY_ADDS);

        if (IsHeroic())
            DoCast(me, SPELL_WATERSPOUT_SUMMON, true);
        DoCast(me, SPELL_WATERSPOUT_SHIELD, true);
        events.ScheduleEvent(EVENT_REENGAGE, WATERSPOUT_PHASE_MS);

        for (uint8 i = 0; i < 3; ++i)
        {
            Creature* add = me->SummonCreature(i == 0 ? NPC_NAZJAR_HONOR_GUARD : NPC_NAZJAR_TEMPEST_WITCH, AddWindowPos[i]);
            if (!add)
                continue;

            add->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            add->SetReactState(REACT_PASSIVE);
            add->SetHomePosition(AddLandingPos[i]);
            add->CastSpell(add, SPELL_WATER_WINDOW_BREAK, true);
            add->GetMotionMaster()->MoveJump(AddLandingPos[i], 16.0f, 11.0f);
            add->m_Events.AddEvent(new TotTWakeEvent(add), add->m_Events.CalculateTime(ADD_WAKE_MS));
        }
    }

    void EndWaterspoutPhase()
    {
        if (!_inTransition)
            return;

        _inTransition = false;
        events.CancelEvent(EVENT_REENGAGE);
        me->RemoveAurasDueToSpell(SPELL_WATERSPOUT_SHIELD);
        me->RemoveAurasDueToSpell(SPELL_WATERSPOUT_SUMMON);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* victim = me->GetVictim())
            AttackStart(victim);
        ScheduleNormalEvents();
    }

    // Waterspouts drift away from her towards the players and pick up whoever they touch
    void SendWaterspout(Creature* waterspout)
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
        {
            float x, y;
            me->GetNearPoint2D(x, y, 30.0f, me->GetAngle(target->GetPositionX(), target->GetPositionY()));
            waterspout->GetMotionMaster()->MovePoint(POINT_WATERSPOUT, x, y, 808.0f, false);
        }
    }

    uint8 _waterspoutPhases;
    uint8 _addsKilled;
    bool _inTransition;
};


struct npc_nazjar_honor_guard : public ScriptedAI
{
    explicit npc_nazjar_honor_guard(Creature* creature) : ScriptedAI(creature), _enraged(false) { }

    void Reset() OVERRIDE
    {
        _events.Reset();
        _enraged = false;
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _events.ScheduleEvent(EVENT_ARC_SLASH, urand(5000, 6000));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (!_enraged && me->HealthBelowPctDamaged(35, damage))
        {
            _enraged = true;
            DoCast(me, SPELL_ENRAGE, true);
        }
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_ARC_SLASH)
        {
            DoCastVictim(SPELL_ARC_SLASH);
            _events.ScheduleEvent(EVENT_ARC_SLASH, urand(5000, 6000));
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _enraged;
};

struct npc_nazjar_tempest_witch : public ScriptedAI
{
    explicit npc_nazjar_tempest_witch(Creature* creature) : ScriptedAI(creature) { }

    void Reset() OVERRIDE
    {
        _events.Reset();
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(1000, 2000));
        _events.ScheduleEvent(EVENT_LIGHTNING_SURGE, urand(14000, 16000));
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_CHAIN_LIGHTNING:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                    DoCast(target, SPELL_CHAIN_LIGHTNING);
                _events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 2500);
                break;
            case EVENT_LIGHTNING_SURGE:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                    DoCast(target, SPELL_LIGHTNING_SURGE);
                _events.ScheduleEvent(EVENT_LIGHTNING_SURGE, urand(14000, 16000));
                break;
            default:
                break;
        }
    }

private:
    EventMap _events;
};

struct npc_nazjar_waterspout : public ScriptedAI
{
    explicit npc_nazjar_waterspout(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
        DoCast(me, SPELL_WATERSPOUT_VISUAL, true);
        _events.ScheduleEvent(EVENT_WATERSPOUT_EJECT, WATERSPOUT_RIDE_MS);
        _events.ScheduleEvent(EVENT_WATERSPOUT_TOUCH, 500);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        switch (_events.ExecuteEvent())
        {
            case EVENT_WATERSPOUT_TOUCH:
                // whoever the waterspout touches is carried until it ends
                if (Player* player = me->FindNearestPlayer(2.0f))
                    if (!player->IsOnVehicle(me))
                        DoCast(player, SPELL_WATERSPOUT_RIDE, true);
                _events.ScheduleEvent(EVENT_WATERSPOUT_TOUCH, 500);
                break;
            case EVENT_WATERSPOUT_EJECT:
                me->RemoveAllAuras();
                me->DespawnOrUnsummon(500);
                break;
            default:
                break;
        }
    }

private:
    EventMap _events;
};

struct npc_nazjar_geyser : public ScriptedAI
{
    explicit npc_nazjar_geyser(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
        DoCast(me, SPELL_GEYSER_VISUAL, true);
        _events.ScheduleEvent(1, 5000);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == 1)
        {
            me->RemoveAurasDueToSpell(SPELL_GEYSER_VISUAL);
            DoCast(me, SPELL_GEYSER_ERUPTION, true);
            me->DespawnOrUnsummon(1000);
        }
    }

private:
    EventMap _events;
};

void AddSC_boss_lady_nazjar()
{
    RegisterCreatureAI(boss_lady_nazjar);
    RegisterCreatureAI(npc_nazjar_honor_guard);
    RegisterCreatureAI(npc_nazjar_tempest_witch);
    RegisterCreatureAI(npc_nazjar_waterspout);
    RegisterCreatureAI(npc_nazjar_geyser);
}
