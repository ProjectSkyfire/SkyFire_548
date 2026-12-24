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
#include "Map.h"
#include "Player.h"
#include "SpellInfo.h"
#include "throne_of_the_tides.h"

enum UlthokTexts
{
    SAY_AGGRO           = 0,
    SAY_WHISPER_AGGRO   = 1,
    SAY_SLAY            = 2,
    SAY_WHISPER_SLAY    = 3,
    SAY_DEATH           = 4,
    SAY_WHISPER_DEATH   = 5
};

enum UlthokSpells
{
    SPELL_SQUEEZE               = 76026,
    SPELL_SQUEEZE_RIDE          = 76038,
    SPELL_ENRAGE                = 76100,
    SPELL_CURSE_OF_FATIGUE      = 76094,
    SPELL_DARK_FISSURE          = 76047,
    SPELL_DARK_FISSURE_AURA     = 76066,
    SPELL_DARK_FISSURE_AURA_H   = 91371
};

enum UlthokEvents
{
    EVENT_SQUEEZE = 1,
    EVENT_ENRAGE,
    EVENT_CURSE_OF_FATIGUE,
    EVENT_DARK_FISSURE
};

struct boss_commander_ulthok : public BossAI
{
    boss_commander_ulthok(Creature* creature) : BossAI(creature, DATA_COMMANDER_ULTHOK)
    {
        ApplyTotTBossImmunities(me);
    }

    void Reset() OVERRIDE
    {
        _Reset();
        RemovePlayerAuras();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        Talk(SAY_AGGRO);
        WhisperToPlayers(SAY_WHISPER_AGGRO);
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_SQUEEZE, 13200);
        events.ScheduleEvent(EVENT_ENRAGE, urand(32000, 33000));
        events.ScheduleEvent(EVENT_CURSE_OF_FATIGUE, 13000);
        events.ScheduleEvent(EVENT_DARK_FISSURE, 7000);
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() != TypeID::TYPEID_PLAYER)
            return;

        Talk(SAY_SLAY);
        Talk(SAY_WHISPER_SLAY, victim);
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH);
        WhisperToPlayers(SAY_WHISPER_DEATH);
        RemovePlayerAuras();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode() OVERRIDE
    {
        RemovePlayerAuras();
        if (instance)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode();
    }

    // The squeezed player is held in Ulthok's grip for as long as the spell lasts
    void SpellHitTarget(Unit* target, SpellInfo const* spell) OVERRIDE
    {
        if (spell->Id == SPELL_SQUEEZE)
            target->CastSpell(me, SPELL_SQUEEZE_RIDE, true);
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
                case EVENT_SQUEEZE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_SQUEEZE);
                    events.ScheduleEvent(EVENT_SQUEEZE, 20000);
                    break;
                case EVENT_ENRAGE:
                    DoCast(me, SPELL_ENRAGE);
                    events.ScheduleEvent(EVENT_ENRAGE, urand(32000, 33000));
                    break;
                case EVENT_CURSE_OF_FATIGUE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                        DoCast(target, SPELL_CURSE_OF_FATIGUE);
                    events.ScheduleEvent(EVENT_CURSE_OF_FATIGUE, urand(18000, 23000));
                    break;
                case EVENT_DARK_FISSURE:
                    DoCast(me, SPELL_DARK_FISSURE);
                    events.ScheduleEvent(EVENT_DARK_FISSURE, urand(20000, 23000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void RemovePlayerAuras()
    {
        if (!instance)
            return;
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SQUEEZE);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SQUEEZE_RIDE);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CURSE_OF_FATIGUE);
    }

    void WhisperToPlayers(uint8 textId)
    {
        Map::PlayerList const& players = me->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            if (Player* player = itr->GetSource())
                Talk(textId, player);
    }
};


struct npc_ulthok_dark_fissure : public ScriptedAI
{
    explicit npc_ulthok_dark_fissure(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void Reset() OVERRIDE
    {
        // the heroic version also makes the fissure grow
        DoCast(me, IsHeroic() ? SPELL_DARK_FISSURE_AURA_H : SPELL_DARK_FISSURE_AURA, true);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

void AddSC_boss_commander_ulthok()
{
    RegisterCreatureAI(boss_commander_ulthok);
    RegisterCreatureAI(npc_ulthok_dark_fissure);
}
