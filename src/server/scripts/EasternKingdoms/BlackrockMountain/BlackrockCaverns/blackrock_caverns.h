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

#ifndef DEF_BLACKROCK_CAVERNS_H
#define DEF_BLACKROCK_CAVERNS_H

#include "ScriptedCreature.h"

enum BlackrockCavernsBosses
{
    DATA_ROMOGG_BONECRUSHER         = 0,
    DATA_CORLA_HERALD_OF_TWILIGHT   = 1,
    DATA_KARSH_STEELBENDER          = 2,
    DATA_BEAUTY                     = 3,
    DATA_ASCENDANT_LORD_OBSIDIUS    = 4,
    BLACKROCK_CAVERNS_MAX_ENCOUNTER = 5
};

enum BlackrockCavernsCreatures
{
    // Bosses
    NPC_ROMOGG_BONECRUSHER          = 39665,
    NPC_CORLA_HERALD_OF_TWILIGHT    = 39679,
    NPC_KARSH_STEELBENDER           = 39698,
    NPC_BEAUTY                      = 39700,
    NPC_ASCENDANT_LORD_OBSIDIUS     = 39705,

    // Rom'ogg Bonecrusher
    NPC_QUAKE                       = 40401,
    NPC_ANGERED_EARTH               = 50376,
    NPC_CHAINS_OF_WOE               = 40447,

    // Corla, Herald of Twilight
    NPC_TWILIGHT_ZEALOT             = 50284,
    NPC_EVOLVED_TWILIGHT_ZEALOT     = 39987,

    // Karsh Steelbender
    NPC_INVISIBLE_STALKER           = 39842,
    NPC_BOUND_FLAMES                = 50417,
    NPC_LAVA_POOL                   = 50423,

    // Beauty
    NPC_LUCKY                       = 40008,
    NPC_SPOT                        = 40011,
    NPC_BUSTER                      = 40013,
    NPC_RUNTY                       = 40015,

    // Ascendant Lord Obsidius
    NPC_SHADOW_OF_OBSIDIUS          = 40817,

    // Trash
    NPC_TWILIGHT_PORTAL             = 51340,
    NPC_FIRE_CYCLONE                = 40164
};

enum BlackrockCavernsData
{
    // Boss spells summon their helpers for the player who cast them, the instance script hands them to the boss
    DATA_FORWARD_SUMMONS            = 10
};

enum BlackrockCavernsWorldStates
{
    WORLD_STATE_ASCENDANT_DESCENDING = 5637
};

// A helper that the boss spells summon waits a moment, then joins the fight
class BlackrockCavernsAttackStartEvent : public BasicEvent
{
public:
    explicit BlackrockCavernsAttackStartEvent(Creature* owner) : _owner(owner) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) OVERRIDE
    {
        _owner->SetReactState(REACT_AGGRESSIVE);
        if (_owner->IsAIEnabled)
            _owner->AI()->DoZoneInCombat();
        return true;
    }

private:
    Creature* _owner;
};

#endif
