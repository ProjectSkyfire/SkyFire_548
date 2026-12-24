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
#include "Creature.h"
#include "CreatureAI.h"
#include "CreatureGroups.h"
#include "GameObject.h"
#include "Map.h"
#include "Player.h"
#include "the_stonecore.h"
#include <sstream>

namespace
{
    uint32 const SummonRetryMs = 30000;
    uint32 const Event_RespawnCorborus = 1;
    uint32 const Event_RespawnSlabhide = 2;

    ObjectData const creatureData[] =
    {
        { NPC_MILLHOUSE_MANASTORM, DATA_MILLHOUSE_MANASTORM },
        { NPC_CORBORUS, DATA_CORBORUS },
        { NPC_SLABHIDE, DATA_SLABHIDE },
        { NPC_OZRUK, DATA_OZRUK },
        { NPC_HIGH_PRIESTESS_AZIL, DATA_HIGH_PRIESTESS_AZIL },
        { NPC_STONECORE_TELEPORTER_1, DATA_STONECORE_TELEPORTER_1 },
        { NPC_STONECORE_TELEPORTER_2, DATA_STONECORE_TELEPORTER_2 },
        { 0, 0 }
    };

    ObjectData const gameObjectData[] =
    {
        { GO_CORBORUS_ROCKDOOR, DATA_CORBORUS_ROCKDOOR },
        { 0, 0 }
    };
}

class instance_the_stonecore : public InstanceMapScript
{
public:
    instance_the_stonecore() : InstanceMapScript("instance_the_stonecore", 725) { }

    struct instance_the_stonecore_InstanceMapScript : public InstanceScript
    {
        explicit instance_the_stonecore_InstanceMapScript(InstanceMap* map) : InstanceScript(map),
            _eventProgress(EVENT_PROGRESS_NONE), _initialSetupDone(false)
        {
            SetBossNumber(STONECORE_MAX_ENCOUNTER);
            LoadObjectData(creatureData, gameObjectData);
        }

        // Corborus and Slabhide are not part of the map's spawns: the script puts them where the party's progress says
        void OnPlayerEnter(Player* /*player*/) OVERRIDE
        {
            if (_initialSetupDone)
                return;

            _initialSetupDone = true;

            if (GetBossState(DATA_CORBORUS) != DONE)
                instance->SummonCreature(NPC_CORBORUS, _eventProgress >= EVENT_PROGRESS_CORBORUS_INTRO ? CorborusRespawnPos : CorborusSpawnPos);

            if (GetBossState(DATA_SLABHIDE) != DONE)
                instance->SummonCreature(NPC_SLABHIDE, _eventProgress >= EVENT_PROGRESS_SLABHIDE_INTRO ? SlabhideRespawnPos : SlabhideSpawnPos);
        }

        void OnGameObjectCreate(GameObject* go) OVERRIDE
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_CORBORUS_ROCKDOOR:
                    if (_eventProgress >= EVENT_PROGRESS_CORBORUS_INTRO)
                        go->SetGoState(GOState::GO_STATE_ACTIVE);
                    break;
                case GO_SLABHIDE_ROCK_WALL:
                    _slabhideRockWallGUIDs.push_back(go->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnCreatureCreate(Creature* creature) OVERRIDE
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_STONECORE_TELEPORTER_1:
                case NPC_STONECORE_TELEPORTER_2:
                    if (GetBossState(DATA_SLABHIDE) == DONE)
                        ActivateTeleporter(creature);
                    break;
                case NPC_CORBORUS:
                case NPC_SLABHIDE:
                    creature->setActive(true);
                    break;
                default:
                    break;
            }

            // Packs that stand in Millhouse Manastorm's way
            creature->SearchFormation();
            if (CreatureGroup* group = creature->GetFormation())
            {
                switch (group->GetId())
                {
                    case FORMATION_MILLHOUSE_EVENT_TRASH:
                        _millhouseTrashGUIDs.push_back(creature->GetGUID());
                        break;
                    case FORMATION_MILLHOUSE_EVENT_LAST_GROUP:
                        _millhouseLastGroupGUIDs.push_back(creature->GetGUID());
                        creature->SetReactState(REACT_PASSIVE);
                        break;
                    default:
                        break;
                }
            }
        }

        bool SetBossState(uint32 type, EncounterState state) OVERRIDE
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_CORBORUS:
                    if (state == FAIL)
                        _events.ScheduleEvent(Event_RespawnCorborus, SummonRetryMs);
                    break;
                case DATA_SLABHIDE:
                    // The rock walls stay open outside the fight; Slabhide closes them a little after the pull
                    if (state != IN_PROGRESS)
                        SetData(DATA_SLABHIDE_ROCK_WALL, 1);

                    if (state == DONE)
                    {
                        if (Creature* teleporter = GetCreature(DATA_STONECORE_TELEPORTER_1))
                            ActivateTeleporter(teleporter);
                        if (Creature* teleporter = GetCreature(DATA_STONECORE_TELEPORTER_2))
                            ActivateTeleporter(teleporter);
                    }

                    if (state == FAIL)
                        _events.ScheduleEvent(Event_RespawnSlabhide, SummonRetryMs);
                    break;
                default:
                    break;
            }
            return true;
        }

        void SetData(uint32 type, uint32 data) OVERRIDE
        {
            switch (type)
            {
                case DATA_CORBORUS_ROCKDOOR:
                    HandleGameObject(GetObjectGuid(DATA_CORBORUS_ROCKDOOR), true);
                    break;
                case DATA_MILLHOUSE_EVENT_FACE:
                    MillhouseEventFace();
                    break;
                case DATA_MILLHOUSE_EVENT_KNOCKBACK:
                    MillhouseEventKnockback();
                    break;
                case DATA_MILLHOUSE_EVENT_DESPAWN:
                    MillhouseEventDespawn();
                    break;
                case DATA_SLABHIDE_ROCK_WALL:
                    for (uint64 guid : _slabhideRockWallGUIDs)
                        HandleGameObject(guid, data != 0);
                    break;
                case DATA_EVENT_PROGRESS:
                    if (data <= _eventProgress)
                        break;

                    _eventProgress = data;
                    if (data == EVENT_PROGRESS_CORBORUS_INTRO)
                    {
                        if (Creature* corborus = GetCreature(DATA_CORBORUS))
                            corborus->AI()->DoAction(ACTION_CORBORUS_INTRO);
                    }
                    else if (data == EVENT_PROGRESS_SLABHIDE_INTRO)
                    {
                        if (Creature* slabhide = GetCreature(DATA_SLABHIDE))
                            slabhide->AI()->DoAction(ACTION_SLABHIDE_INTRO);
                    }
                    SaveToDB();
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const OVERRIDE
        {
            if (type == DATA_EVENT_PROGRESS)
                return _eventProgress;
            return 0;
        }

        void Update(uint32 diff) OVERRIDE
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case Event_RespawnCorborus:
                        instance->SummonCreature(NPC_CORBORUS, CorborusRespawnPos);
                        break;
                    case Event_RespawnSlabhide:
                        instance->SummonCreature(NPC_SLABHIDE, SlabhideRespawnPos);
                        break;
                    default:
                        break;
                }
            }
        }

        std::string GetSaveData() OVERRIDE
        {
            std::ostringstream saveStream;
            saveStream << "S C " << GetBossSaveData() << _eventProgress;
            return saveStream.str();
        }

        void Load(char const* data) OVERRIDE
        {
            if (!data)
                return;

            std::istringstream loadStream(data);
            char head1 = 0;
            char head2 = 0;
            uint32 states[STONECORE_MAX_ENCOUNTER];
            if (!(loadStream >> head1 >> head2) || head1 != 'S' || head2 != 'C')
                return;

            for (uint8 i = 0; i < STONECORE_MAX_ENCOUNTER; ++i)
                if (!(loadStream >> states[i]))
                    return;

            uint32 progress = 0;
            loadStream >> progress;
            _eventProgress = std::min<uint32>(progress, EVENT_PROGRESS_SLABHIDE_INTRO);

            for (uint8 i = 0; i < STONECORE_MAX_ENCOUNTER; ++i)
            {
                if (states[i] == IN_PROGRESS || states[i] > SPECIAL)
                    states[i] = NOT_STARTED;
                SetBossState(i, EncounterState(states[i]));
            }
        }

    private:
        void ActivateTeleporter(Creature* teleporter)
        {
            teleporter->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            if (!teleporter->HasAura(SPELL_TELEPORTER_ACTIVE_VISUAL))
                teleporter->CastSpell(teleporter, SPELL_TELEPORTER_ACTIVE_VISUAL, true);
        }

        // Millhouse and the pack next to him turn towards the door Corborus is about to break
        void MillhouseEventFace()
        {
            if (Creature* millhouse = GetCreature(DATA_MILLHOUSE_MANASTORM))
                millhouse->SetFacingTo(1.570796f);

            for (uint64 guid : _millhouseLastGroupGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->SetFacingTo(1.570796f);
        }

        void MillhouseEventKnockback()
        {
            if (Creature* millhouse = GetCreature(DATA_MILLHOUSE_MANASTORM))
                millhouse->CastSpell(millhouse, SPELL_RING_WYRM_KNOCKBACK, true);

            for (uint64 guid : _millhouseLastGroupGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->CastSpell(creature, SPELL_RING_WYRM_KNOCKBACK, true);
        }

        void MillhouseEventDespawn()
        {
            if (Creature* millhouse = GetCreature(DATA_MILLHOUSE_MANASTORM))
                millhouse->DespawnOrUnsummon(3000);

            for (uint64 guid : _millhouseTrashGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon(3000);

            for (uint64 guid : _millhouseLastGroupGUIDs)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon(3000);
        }

        EventMap _events;
        std::vector<uint64> _millhouseTrashGUIDs;
        std::vector<uint64> _millhouseLastGroupGUIDs;
        std::vector<uint64> _slabhideRockWallGUIDs;
        uint32 _eventProgress;
        bool _initialSetupDone;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const OVERRIDE
    {
        return new instance_the_stonecore_InstanceMapScript(map);
    }
};

void AddSC_instance_the_stonecore()
{
    RegisterInstanceScript(instance_the_stonecore);
}
