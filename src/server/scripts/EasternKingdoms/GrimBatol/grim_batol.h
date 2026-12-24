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

#ifndef DEF_GRIMBATOL_H
#define DEF_GRIMBATOL_H

#include "ScriptedCreature.h"

enum GrimBatolBosses
{
    DATA_GENERAL_UMBRISS            = 0,
    DATA_FORGEMASTER_THRONGUS       = 1,
    DATA_DRAHGA_SHADOWBURNER        = 2,
    DATA_ERUDAX                     = 3,
    GRIM_BATOL_MAX_ENCOUNTER        = 4
};

enum GrimBatolData
{
    DATA_VALIONA                    = 10,
    DATA_FACELESS_PORTAL_STALKER,

    DATA_BATTERED_RED_DRAKE_STATE   = 20,
    DATA_START_BATTERED_RED_DRAKE_DESPAWN_EVENT,
    DATA_BATTERED_RED_DRAKE_NET_DESTROYED
};

enum GrimBatolCreatures
{
    // Bosses
    NPC_GENERAL_UMBRISS             = 39625,
    NPC_FORGEMASTER_THRONGUS        = 40177,
    NPC_DRAHGA_SHADOWBURNER         = 40319,
    NPC_ERUDAX                      = 40484,

    // General Umbriss
    NPC_BLITZ_STALKER               = 40040,
    NPC_GROUND_SIEGE_STALKER        = 40030,
    NPC_MALIGNANT_TROGG             = 39984,
    NPC_TROGG_DWELLER               = 45467,

    // Forgemaster Throngus
    NPC_CAVE_IN_STALKER             = 40228,
    NPC_FIXATE_STALKER              = 40255,
    NPC_TWILIGHT_ARCHER             = 40197,

    // Drahga Shadowburner
    NPC_INVOKED_FLAMING_SPIRIT      = 40357,
    NPC_SEEPING_TWILIGHT            = 40365,
    NPC_DEVOURING_FLAMES            = 48798,
    NPC_VALIONA                     = 40320,

    // Erudax
    NPC_FACELESS_PORTAL_STALKER     = 44314,
    NPC_ALEXSTRASZAS_EGG            = 40486,
    NPC_SHADOW_GALE_STALKER         = 40567,
    NPC_FACELESS_CORRUPTOR_1        = 40600,
    NPC_FACELESS_CORRUPTOR_2        = 48844,
    NPC_TWILIGHT_HATCHLING          = 39388,
    NPC_HATCHED_TWILIGHT_EGG        = 40846,

    // The drakes of the entrance
    NPC_NET                         = 42570,
    NPC_BATTERED_RED_DRAKE_BOMBARDMENT = 39294,
    NPC_BATTERED_RED_DRAKE_SHORTCUT = 42571,

    NPC_ENSLAVED_GRONN_BRUTE        = 40166
};

enum GrimBatolSpells
{
    SPELL_PORTAL_VISUAL             = 82847
};

enum GrimBatolMisc
{
    SUMMON_GROUP_BATTERED_DRAKES    = 0,

    WORLD_STATE_DONT_NEED_TO_BREAK_EGGS = 5117  // 0 while no Faceless Corruptor has reached an egg
};

// The state of the drakes at the entrance, saved with the lockout
enum BatteredDrakeStates
{
    DRAKES_IMPRISONED   = 0,
    DRAKES_FREED        = 1,
    DRAKES_DESPAWNED    = 2
};

#endif
