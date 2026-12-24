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

#ifndef DEF_THESTONECORE_H
#define DEF_THESTONECORE_H

#include "ScriptedCreature.h"

enum StonecoreBosses
{
    DATA_CORBORUS               = 0,
    DATA_SLABHIDE               = 1,
    DATA_OZRUK                  = 2,
    DATA_HIGH_PRIESTESS_AZIL    = 3,
    STONECORE_MAX_ENCOUNTER     = 4
};

enum StonecoreData
{
    DATA_MILLHOUSE_MANASTORM    = 10,
    DATA_STONECORE_TELEPORTER_1,
    DATA_STONECORE_TELEPORTER_2,
    DATA_CORBORUS_ROCKDOOR,

    DATA_EVENT_PROGRESS         = 40,
    DATA_MILLHOUSE_EVENT_FACE,
    DATA_MILLHOUSE_EVENT_KNOCKBACK,
    DATA_MILLHOUSE_EVENT_DESPAWN,
    DATA_SLABHIDE_ROCK_WALL
};

enum StonecoreCreatures
{
    NPC_CORBORUS                = 43438,
    NPC_SLABHIDE                = 43214,
    NPC_OZRUK                   = 42188,
    NPC_HIGH_PRIESTESS_AZIL     = 42333,

    NPC_WORLD_TRIGGER           = 22515,
    NPC_MILLHOUSE_MANASTORM     = 43391,
    NPC_THRASHING_CHARGE        = 43743,
    NPC_CRYSTAL_SHARD           = 49267,
    NPC_ROCK_BORER              = 42845,
    NPC_LAVA_FISSURE            = 43242,
    NPC_STALACTITE_TRIGGER_GROUND = 43357,
    NPC_STALACTITE_TRIGGER      = 43159,
    NPC_BOUNCER_SPIKE           = 42189,
    NPC_RUPTURE_CONTROLLER      = 49597,
    NPC_RUPTURE                 = 49576,
    NPC_DEVOUT_FOLLOWER         = 42428,
    NPC_SEISMIC_SHARD           = 42355,
    NPC_GRAVITY_WELL            = 42499,
    NPC_STONECORE_TELEPORTER_1  = 51396,
    NPC_STONECORE_TELEPORTER_2  = 51397
};

enum StonecoreGameObjects
{
    GO_TWILIGHT_DOCUMENTS       = 207415,
    GO_CORBORUS_ROCKDOOR        = 207343,
    GO_SLABHIDE_ROCK_WALL       = 204381,
    GO_STALACTITE               = 204337
};

enum StonecoreActions
{
    ACTION_CORBORUS_INTRO       = 1,
    ACTION_SLABHIDE_INTRO       = 2
};

// What the party has already seen of the dungeon's events, saved with the lockout.
enum StonecoreEventProgress
{
    EVENT_PROGRESS_NONE             = 0,
    EVENT_PROGRESS_CORBORUS_INTRO   = 1,
    EVENT_PROGRESS_SLABHIDE_INTRO   = 2
};

enum StonecoreSpells
{
    SPELL_RING_WYRM_KNOCKBACK       = 81235,
    SPELL_TELEPORTER_ACTIVE_VISUAL  = 95298
};

// Creature formations of the packs that stand in Millhouse Manastorm's way (the guid of the leader)
uint32 const FORMATION_MILLHOUSE_EVENT_TRASH        = 222233;
uint32 const FORMATION_MILLHOUSE_EVENT_LAST_GROUP   = 222307;

Position const CorborusRespawnPos   = { 1154.55f,  878.843f,  284.963f,  3.176499f };
Position const CorborusSpawnPos     = { 1150.34f,  947.063f,  283.89f,   4.69494f  };
Position const SlabhideRespawnPos   = { 1292.352f, 1226.478f, 247.6368f, 3.630285f };
Position const SlabhideSpawnPos     = { 1191.1f,   1154.01f,  270.759f,  4.69494f  };

#endif
