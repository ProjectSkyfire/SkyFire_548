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
#include "Player.h"
#include "ScriptedCreature.h"
#include "blackrock_caverns.h"

// The two Twilight Portals of the dungeon lead to each other once Karsh Steelbender is dead: the one at the forge up to the
// ledge above Beauty's den and back
Position const ForgePortalPosition  = { 289.391f, 844.403f, 96.007f, 3.97935f };
Position const ForgeLandingPosition = { 284.838f, 840.364f, 95.920f, 3.881242f };
Position const LedgeLandingPosition = { 233.555f, 1128.875f, 205.569f, 3.551373f };

enum PortalMisc
{
    PORTAL_POSITION_RANGE = 5
};

struct npc_brc_twilight_portal : public ScriptedAI
{
    explicit npc_brc_twilight_portal(Creature* creature) : ScriptedAI(creature) { }

    void OnSpellClick(Unit* clicker, bool& /*result*/) OVERRIDE
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_KARSH_STEELBENDER) != DONE)
            return;

        Position const& landing = me->GetExactDist2d(&ForgePortalPosition) < float(PORTAL_POSITION_RANGE) ? LedgeLandingPosition : ForgeLandingPosition;
        clicker->NearTeleportTo(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(), landing.GetOrientation());
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

void AddSC_blackrock_caverns()
{
    RegisterCreatureAI(npc_brc_twilight_portal);
}
