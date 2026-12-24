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
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "throne_of_the_tides.h"

enum EventTexts
{
    SAY_START_EVENT = 0,
    SAY_EVADE       = 1
};

enum EventActions
{
    ACTION_LADY_NAZJAR_START_EVENT = 1
};

enum EventEvents
{
    EVENT_LADY_RETREAT = 1
};

enum EventMisc
{
    POINT_EVADE                 = 1,
    CINEMATIC_DEFENSE_SYSTEM    = 169,
    RETREAT_DELAY_MS            = 5000,
    TENTACLE_KNOCKBACK_SPEED    = 20
};

// The invaders Lady Naz'jar sends at the party before the elevator hall, and where she retreats to.
Position const GauntletPos[6] =
{
    { -121.93f, 807.15f, 797.19f, 3.13f },
    { -122.00f, 799.22f, 797.13f, 3.13f },
    { -97.83f, 798.27f, 797.04f, 3.13f },
    { -98.13f, 806.96f, 797.04f, 3.13f },
    { -65.19f, 808.50f, 796.96f, 3.13f },
    { -66.57f, 798.02f, 796.87f, 3.13f }
};

uint32 const GauntletEntries[6] =
{
    NPC_NAZJAR_INVADER_EVENT, NPC_NAZJAR_INVADER_EVENT, NPC_NAZJAR_INVADER_EVENT,
    NPC_NAZJAR_TEMPEST_WITCH_EVENT, NPC_NAZJAR_SPIRITMENDER_2, NPC_NAZJAR_SPIRITMENDER_2
};

Position const LadyRetreatPos = { 13.67f, 802.34f, 806.43f, 0.12f };

// A copy of Lady Naz'jar who calls the invaders and then slips away; she is not the boss.
struct npc_lady_nazjar_event : public ScriptedAI
{
    explicit npc_lady_nazjar_event(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        me->setActive(true);
        if (_instance && _instance->GetData(DATA_EVENT_PROGRESS) >= EVENT_PROGRESS_LADY_GAUNTLET)
            me->DespawnOrUnsummon();
    }

    void DoAction(int32 action) OVERRIDE
    {
        if (action != ACTION_LADY_NAZJAR_START_EVENT)
            return;

        Talk(SAY_START_EVENT);
        for (uint8 i = 0; i < 6; ++i)
            if (Creature* invader = me->SummonCreature(GauntletEntries[i], GauntletPos[i], TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                invader->SetInCombatWithZone();

        _events.ScheduleEvent(EVENT_LADY_RETREAT, RETREAT_DELAY_MS);
    }

    void MovementInform(uint32 type, uint32 pointId) OVERRIDE
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_EVADE)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_LADY_RETREAT)
        {
            Talk(SAY_EVADE);
            me->GetMotionMaster()->MovePoint(POINT_EVADE, LadyRetreatPos);
        }
    }

private:
    InstanceScript* _instance;
    EventMap _events;
};

// The two teleporters between the entrance and the elevator hall work once Lady Naz'jar is dead.
struct npc_throne_of_the_tides_teleporter : public ScriptedAI
{
    explicit npc_throne_of_the_tides_teleporter(Creature* creature) : ScriptedAI(creature) { }

    void OnSpellClick(Unit* clicker, bool& /*result*/) OVERRIDE
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_LADY_NAZJAR) != DONE)
            return;

        if (me->GetEntry() == NPC_TELEPORTER_ENTRANCE)
            clicker->NearTeleportTo(-14.72f, 796.57f, 808.12f, 1.99f);
        else
            clicker->NearTeleportTo(-560.25f, 819.19f, 245.28f, 5.20f);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

struct go_totd_defense_system : public GameObjectAI
{
    explicit go_totd_defense_system(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* /*player*/) OVERRIDE
    {
        InstanceScript* instance = go->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_LADY_NAZJAR) != DONE ||
            instance->GetData(DATA_EVENT_PROGRESS) >= EVENT_PROGRESS_DEFENSE_SYSTEM)
            return false;

        Map::PlayerList const& players = go->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            if (Player* player = itr->GetSource())
                player->SendCinematicStart(CINEMATIC_DEFENSE_SYSTEM);

        instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_DEFENSE_SYSTEM);
        return false;
    }
};

// The invaders come when the party steps past the windows of the first corridor.
class at_tott_first_invaders : public AreaTriggerScript
{
public:
    at_tott_first_invaders() : AreaTriggerScript("at_tott_first_invaders") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_PROGRESS_FIRST_INVADERS)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_FIRST_INVADERS);
        return true;
    }
};

class at_tott_lady_nazjar_gauntlet : public AreaTriggerScript
{
public:
    at_tott_lady_nazjar_gauntlet() : AreaTriggerScript("at_tott_lady_nazjar_gauntlet") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance || instance->GetData(DATA_EVENT_PROGRESS) >= EVENT_PROGRESS_LADY_GAUNTLET)
            return true;

        instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_LADY_GAUNTLET);
        if (Creature* lady = ObjectAccessor::GetCreature(*player, instance->GetData64(DATA_LADY_NAZJAR_EVENT)))
            lady->AI()->DoAction(ACTION_LADY_NAZJAR_START_EVENT);
        return true;
    }
};

// Commander Ulthok comes down once the defense system has been used and the party walks back through the hall.
class at_tott_commander_ulthok : public AreaTriggerScript
{
public:
    at_tott_commander_ulthok() : AreaTriggerScript("at_tott_commander_ulthok") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) == EVENT_PROGRESS_DEFENSE_SYSTEM)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_ULTHOK_ARRIVED);
        return true;
    }
};

// Until the defense system has driven the leviathan back its tentacles throw the party out of the lower corridors.
class at_tott_tentacle_knockback : public AreaTriggerScript
{
public:
    at_tott_tentacle_knockback() : AreaTriggerScript("at_tott_tentacle_knockback") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (instance && instance->GetData(DATA_EVENT_PROGRESS) < EVENT_PROGRESS_DEFENSE_SYSTEM)
            player->KnockbackFrom(player->GetPositionX() + 5.0f * std::cos(player->GetOrientation()),
                player->GetPositionY() + 5.0f * std::sin(player->GetOrientation()), TENTACLE_KNOCKBACK_SPEED, 10.0f);
        return true;
    }
};

class at_tott_neptulon_intro : public AreaTriggerScript
{
public:
    at_tott_neptulon_intro() : AreaTriggerScript("at_tott_neptulon_intro") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_PROGRESS_NEPTULON_INTRO &&
                instance->GetBossState(DATA_OZUMAT) != DONE)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_NEPTULON_INTRO);
        return true;
    }
};

void AddSC_throne_of_the_tides()
{
    RegisterCreatureAI(npc_lady_nazjar_event);
    RegisterCreatureAI(npc_throne_of_the_tides_teleporter);
    RegisterGameObjectAI(go_totd_defense_system);
    RegisterAreaTriggerScript(at_tott_first_invaders);
    RegisterAreaTriggerScript(at_tott_lady_nazjar_gauntlet);
    RegisterAreaTriggerScript(at_tott_commander_ulthok);
    RegisterAreaTriggerScript(at_tott_tentacle_knockback);
    RegisterAreaTriggerScript(at_tott_neptulon_intro);
}
