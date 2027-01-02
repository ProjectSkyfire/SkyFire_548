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
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "grim_batol.h"

enum BatteredRedDrakeSpells
{
    SPELL_NET                               = 79377,
    SPELL_BOMBING_RUN_PROTECTION_TRIGGER    = 80364
};

enum BatteredRedDrakeEvents
{
    EVENT_PREPARE_BOMBARDMENT = 1,
    EVENT_FLY_BOMBARDMENT,
    EVENT_FLY_AWAY,
    EVENT_DESPAWN
};

enum BatteredRedDrakeTexts
{
    SAY_WHISPER_BOMBARDMENT     = 0,
    SAY_ANNOUNCE_BOMBARDMENT    = 1,

    // General Umbriss
    SAY_UMBRISS_BOMBARDMENT     = 0
};

enum BatteredRedDrakeMisc
{
    PATH_BOMBARDMENT            = 392940,
    PATH_ESCAPE                 = 392941,
    PATH_BOMBARDMENT_NODES      = 22,

    DRAKE_FLIGHT_SPEED          = 13,
    DRAKE_BASE_SPEED            = 7,
    DRAKE_ESCAPE_DESPAWN_MS     = 6700
};

// The five drakes of the entrance hang in nets until the party cuts them loose. A freed drake takes one player on a ride over the camps
// below, where he drops Engulfing Flames, and puts him down at the start again.
struct npc_grim_batol_battered_red_drake : public ScriptedAI
{
    explicit npc_grim_batol_battered_red_drake(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _playerGUID(0)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() OVERRIDE
    {
        if (_instance->GetData(DATA_BATTERED_RED_DRAKE_STATE) != DRAKES_IMPRISONED)
            return;

        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        DoCast(me, SPELL_NET, true);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE
    {
        if (summon->GetEntry() != NPC_NET)
            return;

        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->RemoveAurasDueToSpell(SPELL_NET);
        DoCast(me, SPELL_BOMBING_RUN_PROTECTION_TRIGGER, true);
        _instance->SetData(DATA_BATTERED_RED_DRAKE_NET_DESTROYED, 1);
        summon->DespawnOrUnsummon(3000);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) OVERRIDE
    {
        if (!apply)
        {
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            return;
        }

        Player* player = passenger->ToPlayer();
        if (!player)
            return;

        // The first ride in the dungeon wakes General Umbriss, who calls out to his troops
        if (_instance->GetData(DATA_BATTERED_RED_DRAKE_STATE) != DRAKES_DESPAWNED)
            if (Creature* umbriss = _instance->GetCreature(DATA_GENERAL_UMBRISS))
                if (umbriss->IsAIEnabled && umbriss->IsAlive())
                    umbriss->AI()->Talk(SAY_UMBRISS_BOMBARDMENT);

        _instance->SetData(DATA_START_BATTERED_RED_DRAKE_DESPAWN_EVENT, 1);
        _playerGUID = player->GetGUID();
        _events.ScheduleEvent(EVENT_PREPARE_BOMBARDMENT, 1000);
    }

    void MovementInform(uint32 type, uint32 point) OVERRIDE
    {
        if (type != WAYPOINT_MOTION_TYPE || point != PATH_BOMBARDMENT_NODES - 1 || me->GetVehicleKit() == NULL || !me->GetVehicleKit()->GetPassenger(0))
            return;

        me->GetVehicleKit()->RemoveAllPassengers();
        _events.ScheduleEvent(EVENT_FLY_AWAY, 2500);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PREPARE_BOMBARDMENT:
                    if (Player* player = ObjectAccessor::FindPlayer(_playerGUID))
                    {
                        Talk(SAY_WHISPER_BOMBARDMENT, player);
                        Talk(SAY_ANNOUNCE_BOMBARDMENT, player);
                        _events.ScheduleEvent(EVENT_FLY_BOMBARDMENT, 2000);
                    }
                    break;
                case EVENT_FLY_BOMBARDMENT:
                    StartFlight(PATH_BOMBARDMENT);
                    break;
                case EVENT_FLY_AWAY:
                    StartFlight(PATH_ESCAPE);
                    me->DespawnOrUnsummon(DRAKE_ESCAPE_DESPAWN_MS);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void StartFlight(uint32 path)
    {
        float const rate = float(DRAKE_FLIGHT_SPEED) / float(DRAKE_BASE_SPEED);
        me->SetDisableGravity(true);
        me->SetHover(true);
        me->SetSpeed(MOVE_FLIGHT, rate);
        me->SetSpeed(MOVE_RUN, rate);
        me->GetMotionMaster()->MovePath(path, false);
    }

    EventMap _events;
    InstanceScript* _instance;
    uint64 _playerGUID;
};

// After Forgemaster Throngus the drakes at the entrance take the party back to the way on: a click on one puts the player there
struct npc_grim_batol_shortcut_drake : public ScriptedAI
{
    explicit npc_grim_batol_shortcut_drake(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void OnSpellClick(Unit* clicker, bool& /*result*/) OVERRIDE
    {
        if (_instance->GetBossState(DATA_FORGEMASTER_THRONGUS) == DONE)
            clicker->NearTeleportTo(-549.354f, -582.390f, 276.597f, 2.73476f);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }

private:
    InstanceScript* _instance;
};

// The flames keep what they burn from healing
class spell_grim_batol_engulfing_flames : public SpellScript
{
    PrepareSpellScript(spell_grim_batol_engulfing_flames);

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        if (Creature* creature = GetHitCreature())
            creature->setRegeneratingHealth(false);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_grim_batol_engulfing_flames::HandleEffect, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_grim_batol()
{
    RegisterCreatureAI(npc_grim_batol_battered_red_drake);
    RegisterCreatureAI(npc_grim_batol_shortcut_drake);
    RegisterSpellScript(spell_grim_batol_engulfing_flames);
}
