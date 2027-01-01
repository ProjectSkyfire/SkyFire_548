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

#ifndef DEF_THRONEOFTHETIDES_H
#define DEF_THRONEOFTHETIDES_H

#include "ScriptedCreature.h"
#include "EventProcessor.h"

enum TotTBosses
{
    DATA_LADY_NAZJAR            = 0,
    DATA_COMMANDER_ULTHOK       = 1,
    DATA_MINDBENDER_GHURSHA     = 2,
    DATA_OZUMAT                 = 3,
    MAX_ENCOUNTER               = 4
};

enum TotTData
{
    DATA_ERUNAK_STONESPEAKER    = 10,
    DATA_NEPTULON,
    DATA_LADY_NAZJAR_EVENT,
    DATA_OZUMAT_VEHICLE,
    DATA_TELEPORTER_ENTRANCE,
    DATA_TELEPORTER_HALL,
    DATA_DEFENSE_SYSTEM,
    DATA_ABYSSAL_MAW_DOOR_2,
    DATA_ABYSSAL_MAW_DOOR_4,
    DATA_ABYSSAL_CORAL,
    DATA_TENTACLE_RIGHT,
    DATA_TENTACLE_LEFT,
    DATA_INVISIBLE_DOOR_1,
    DATA_INVISIBLE_DOOR_2,
    DATA_NEPTULON_CACHE,
    DATA_NEPTULON_CACHE_H,

    // SmartAI sets the second one through SMART_ACTION_SET_INST_DATA, so the numbers are fixed
    DATA_EVENT_PROGRESS         = 40,
    DATA_TAINTED_SENTRY_DIED    = 41
};

enum TotTCreatures
{
    NPC_LADY_NAZJAR_EVENT       = 39959,
    NPC_LADY_NAZJAR             = 40586,
    NPC_COMMANDER_ULTHOK        = 40765,
    NPC_ERUNAK_STONESPEAKER     = 40825,
    NPC_MINDBENDER_GHURSHA      = 40788,
    NPC_OZUMAT                  = 44566,
    NPC_OZUMAT_VEHICLE          = 44581,
    NPC_NEPTULON                = 40792,
    NPC_CAPTAIN_TAYLOR          = 50270,
    NPC_LEGIONNAIRE_NAZGRIM     = 50272,
    NPC_TELEPORTER_ENTRANCE     = 51391,
    NPC_TELEPORTER_HALL         = 51395,
    NPC_NAZJAR_INVADER_EVENT    = 39616,
    NPC_NAZJAR_SPIRITMENDER     = 41096,
    NPC_NAZJAR_SPIRITMENDER_2   = 41139,
    NPC_NAZJAR_TEMPEST_WITCH_EVENT = 40634,
    NPC_TAINTED_SENTRY          = 40925
};

enum TotTGameObjects
{
    GO_ABYSSAL_MAW_DOOR_1       = 204338,
    GO_ABYSSAL_MAW_DOOR_2       = 204339,
    GO_ABYSSAL_MAW_DOOR_3       = 204340,
    GO_ABYSSAL_MAW_DOOR_4       = 204341,
    GO_ABYSSAL_CORAL            = 205542,
    GO_NEPTULON_CACHE           = 205216,
    GO_NEPTULON_CACHE_H         = 207973,
    GO_TENTACLE_RIGHT           = 208302,
    GO_TENTACLE_LEFT            = 208301,
    GO_DEFENSE_SYSTEM           = 203199,
    GO_INVISIBLE_DOOR_1         = 207997,
    GO_INVISIBLE_DOOR_2         = 207998
};

// What the party has already seen of the dungeon's events, saved with the lockout.
enum TotTEventProgress
{
    EVENT_PROGRESS_NONE             = 0,
    EVENT_PROGRESS_FIRST_INVADERS   = 1,
    EVENT_PROGRESS_LADY_GAUNTLET    = 2,
    EVENT_PROGRESS_DEFENSE_SYSTEM   = 3,
    EVENT_PROGRESS_ULTHOK_ARRIVED   = 4,
    EVENT_PROGRESS_NEPTULON_INTRO   = 5
};

enum TotTSpells
{
    SPELL_TOTT_TELEPORTER_VISUAL    = 95296
};

uint32 const TAINTED_SENTRY_COUNT = 4;

Position const UlthokIntroPos   = { 51.9911f, 802.6801f, 888.0374f, 6.198466f };
Position const UlthokHomePos    = { 51.5573f, 802.717f, 805.7309f, 6.230825f };

// The mechanics the dungeon's bosses shrug off.
inline void ApplyTotTBossImmunities(Creature* boss)
{
    boss->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_GRIP, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FEAR, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_ROOT, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FREEZE, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_POLYMORPH, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_HORROR, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SAPPED, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_CHARM, true);
    boss->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_DISORIENTED, true);
    boss->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_CONFUSE, true);
}

// Wakes a creature that has just jumped into the fight: it becomes attackable and joins the combat.
class TotTWakeEvent : public BasicEvent
{
public:
    explicit TotTWakeEvent(Creature* owner) : _owner(owner) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) OVERRIDE
    {
        _owner->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        _owner->SetReactState(REACT_AGGRESSIVE);
        _owner->SetInCombatWithZone();
        return true;
    }

private:
    Creature* _owner;
};

#endif
