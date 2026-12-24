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
#include "GameObject.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "throne_of_the_tides.h"
#include <sstream>

namespace
{
    uint32 const UlthokIntroJumpMs = 2500;
    uint32 const InvaderWakeMs = 2500;

    Position const FirstInvaderPositions[4] =
    {
        { -409.0035f, 839.2552f, 262.0498f, 5.119945f },
        { -396.9653f, 779.9288f, 265.7069f, 1.55391f },
        { -421.6042f, 839.7882f, 263.3889f, 4.842506f },
        { -411.3646f, 778.8055f, 262.9503f, 1.528872f }
    };

    Position const FirstInvaderLandings[4] =
    {
        { -410.087f, 807.931f, 248.335f, 3.106686f },
        { -409.13f, 802.774f, 248.357f, 3.106686f },
        { -414.969f, 810.604f, 248.433f, 3.106686f },
        { -413.5f, 798.38f, 248.561f, 3.106686f }
    };

    DoorData const doorData[] =
    {
        { GO_ABYSSAL_MAW_DOOR_1, DATA_COMMANDER_ULTHOK, DOOR_TYPE_ROOM, BOUNDARY_NONE },
        { GO_ABYSSAL_MAW_DOOR_2, DATA_LADY_NAZJAR, DOOR_TYPE_ROOM, BOUNDARY_NONE },
        { GO_ABYSSAL_MAW_DOOR_2, DATA_COMMANDER_ULTHOK, DOOR_TYPE_ROOM, BOUNDARY_NONE },
        { GO_ABYSSAL_MAW_DOOR_3, DATA_MINDBENDER_GHURSHA, DOOR_TYPE_ROOM, BOUNDARY_NONE },
        { 0, 0, DOOR_TYPE_ROOM, BOUNDARY_NONE }
    };

    ObjectData const creatureData[] =
    {
        { NPC_LADY_NAZJAR, DATA_LADY_NAZJAR },
        { NPC_COMMANDER_ULTHOK, DATA_COMMANDER_ULTHOK },
        { NPC_MINDBENDER_GHURSHA, DATA_MINDBENDER_GHURSHA },
        { NPC_OZUMAT, DATA_OZUMAT },
        { NPC_ERUNAK_STONESPEAKER, DATA_ERUNAK_STONESPEAKER },
        { NPC_NEPTULON, DATA_NEPTULON },
        { NPC_LADY_NAZJAR_EVENT, DATA_LADY_NAZJAR_EVENT },
        { NPC_OZUMAT_VEHICLE, DATA_OZUMAT_VEHICLE },
        { NPC_TELEPORTER_ENTRANCE, DATA_TELEPORTER_ENTRANCE },
        { NPC_TELEPORTER_HALL, DATA_TELEPORTER_HALL },
        { 0, 0 }
    };

    ObjectData const gameObjectData[] =
    {
        { GO_DEFENSE_SYSTEM, DATA_DEFENSE_SYSTEM },
        { GO_ABYSSAL_MAW_DOOR_4, DATA_ABYSSAL_MAW_DOOR_4 },
        { GO_ABYSSAL_CORAL, DATA_ABYSSAL_CORAL },
        { GO_TENTACLE_RIGHT, DATA_TENTACLE_RIGHT },
        { GO_TENTACLE_LEFT, DATA_TENTACLE_LEFT },
        { GO_INVISIBLE_DOOR_1, DATA_INVISIBLE_DOOR_1 },
        { GO_INVISIBLE_DOOR_2, DATA_INVISIBLE_DOOR_2 },
        { GO_NEPTULON_CACHE, DATA_NEPTULON_CACHE },
        { GO_NEPTULON_CACHE_H, DATA_NEPTULON_CACHE_H },
        { 0, 0 }
    };
}

class instance_throne_of_the_tides : public InstanceMapScript
{
public:
    instance_throne_of_the_tides() : InstanceMapScript("instance_throne_of_the_tides", 643) { }

    struct instance_throne_of_the_tides_InstanceMapScript : public InstanceScript
    {
        instance_throne_of_the_tides_InstanceMapScript(InstanceMap* map) : InstanceScript(map),
            _eventProgress(EVENT_PROGRESS_NONE), _taintedSentriesDead(0), _team(0), _ulthokGUID(0)
        {
            SetBossNumber(MAX_ENCOUNTER);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        void OnPlayerEnter(Player* player) OVERRIDE
        {
            if (!_team)
            {
                _team = player->GetTeam();
                SwapEntranceNpc();
            }

            // A reloaded dungeon puts Ulthok back where the party left him
            if (_eventProgress >= EVENT_PROGRESS_ULTHOK_ARRIVED && GetBossState(DATA_COMMANDER_ULTHOK) != DONE &&
                !instance->GetCreature(_ulthokGUID))
                SummonUlthok(false);
        }

        void OnCreatureCreate(Creature* creature) OVERRIDE
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_COMMANDER_ULTHOK:
                    _ulthokGUID = creature->GetGUID();
                    break;
                case NPC_TELEPORTER_ENTRANCE:
                case NPC_TELEPORTER_HALL:
                    if (GetBossState(DATA_LADY_NAZJAR) == DONE)
                        ActivateTeleporter(creature);
                    break;
                case NPC_CAPTAIN_TAYLOR:
                case NPC_LEGIONNAIRE_NAZGRIM:
                    _entranceNpcGUID = creature->GetGUID();
                    SwapEntranceNpc();
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) OVERRIDE
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_DEFENSE_SYSTEM:
                    if (GetBossState(DATA_LADY_NAZJAR) == DONE && _eventProgress < EVENT_PROGRESS_DEFENSE_SYSTEM)
                        go->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    break;
                case GO_ABYSSAL_MAW_DOOR_4:
                    // Neptulon's room stays shut until the four Tainted Sentries are dead
                    go->SetGoState(_taintedSentriesDead >= TAINTED_SENTRY_COUNT || GetBossState(DATA_OZUMAT) == DONE ?
                        GOState::GO_STATE_ACTIVE : GOState::GO_STATE_READY);
                    break;
                case GO_ABYSSAL_CORAL:
                    if (_eventProgress >= EVENT_PROGRESS_ULTHOK_ARRIVED)
                        go->SetPhaseMask(2, true);
                    break;
                case GO_TENTACLE_RIGHT:
                case GO_TENTACLE_LEFT:
                case GO_INVISIBLE_DOOR_1:
                case GO_INVISIBLE_DOOR_2:
                    if (_eventProgress >= EVENT_PROGRESS_DEFENSE_SYSTEM)
                        go->SetPhaseMask(2, true);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) OVERRIDE
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_LADY_NAZJAR:
                    if (state == DONE)
                    {
                        if (GameObject* defenseSystem = GetGameObject(DATA_DEFENSE_SYSTEM))
                            if (_eventProgress < EVENT_PROGRESS_DEFENSE_SYSTEM)
                                defenseSystem->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        if (Creature* teleporter = GetCreature(DATA_TELEPORTER_ENTRANCE))
                            ActivateTeleporter(teleporter);
                        if (Creature* teleporter = GetCreature(DATA_TELEPORTER_HALL))
                            ActivateTeleporter(teleporter);
                    }
                    break;
                case DATA_OZUMAT:
                    if (state == DONE)
                    {
                        // Ozumat's loot lies in Neptulon's cache, which exists on one difficulty each
                        DoRespawnGameObject(GetObjectGuid(DATA_NEPTULON_CACHE), DAY);
                        DoRespawnGameObject(GetObjectGuid(DATA_NEPTULON_CACHE_H), DAY);
                    }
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
                case DATA_EVENT_PROGRESS:
                    if (data > _eventProgress)
                    {
                        _eventProgress = data;
                        HandleEventProgress(data);
                        SaveToDB();
                    }
                    break;
                case DATA_TAINTED_SENTRY_DIED:
                    if (_taintedSentriesDead < TAINTED_SENTRY_COUNT)
                    {
                        ++_taintedSentriesDead;
                        if (_taintedSentriesDead == TAINTED_SENTRY_COUNT)
                            if (GameObject* door = GetGameObject(DATA_ABYSSAL_MAW_DOOR_4))
                                door->SetGoState(GOState::GO_STATE_ACTIVE);
                        SaveToDB();
                    }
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

        uint32 GetTeam() const { return _team; }

        std::string GetSaveData() OVERRIDE
        {
            std::ostringstream saveStream;
            saveStream << "T T " << GetBossSaveData() << _eventProgress << ' ' << _taintedSentriesDead;
            return saveStream.str();
        }

        void Load(char const* data) OVERRIDE
        {
            if (!data)
                return;

            std::istringstream loadStream(data);
            char head1 = 0;
            char head2 = 0;
            uint32 states[MAX_ENCOUNTER];
            if (!(loadStream >> head1 >> head2) || head1 != 'T' || head2 != 'T')
                return;

            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                if (!(loadStream >> states[i]))
                    return;

            uint32 progress = 0;
            uint32 sentries = 0;
            loadStream >> progress >> sentries;
            _eventProgress = std::min<uint32>(progress, EVENT_PROGRESS_NEPTULON_INTRO);
            _taintedSentriesDead = std::min<uint32>(sentries, TAINTED_SENTRY_COUNT);

            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
            {
                if (states[i] == IN_PROGRESS || states[i] > SPECIAL)
                    states[i] = NOT_STARTED;
                SetBossState(i, EncounterState(states[i]));
            }
        }

    private:
        void HandleEventProgress(uint32 progress)
        {
            switch (progress)
            {
                case EVENT_PROGRESS_FIRST_INVADERS:
                    SummonFirstInvaders();
                    break;
                case EVENT_PROGRESS_DEFENSE_SYSTEM:
                    if (GameObject* defenseSystem = GetGameObject(DATA_DEFENSE_SYSTEM))
                        defenseSystem->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    // The shock defense drives the leviathan back, which opens the way down
                    for (uint32 type : { DATA_TENTACLE_RIGHT, DATA_TENTACLE_LEFT, DATA_INVISIBLE_DOOR_1, DATA_INVISIBLE_DOOR_2 })
                        if (GameObject* go = GetGameObject(type))
                            go->SetPhaseMask(2, true);
                    break;
                case EVENT_PROGRESS_ULTHOK_ARRIVED:
                    SummonUlthok(true);
                    break;
                case EVENT_PROGRESS_NEPTULON_INTRO:
                    if (Creature* neptulon = GetCreature(DATA_NEPTULON))
                        if (neptulon->IsAIEnabled)
                            neptulon->AI()->DoAction(1);
                    break;
                default:
                    break;
            }
        }

        void SummonFirstInvaders()
        {
            for (uint8 i = 0; i < 4; ++i)
            {
                Creature* invader = instance->SummonCreature(i < 2 ? NPC_NAZJAR_SPIRITMENDER : NPC_NAZJAR_INVADER_EVENT,
                    FirstInvaderPositions[i]);
                if (!invader)
                    continue;

                invader->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                invader->SetReactState(REACT_PASSIVE);
                invader->SetHomePosition(FirstInvaderLandings[i]);
                invader->GetMotionMaster()->MoveJump(FirstInvaderLandings[i], 16.0f, 10.0f);
                invader->m_Events.AddEvent(new TotTWakeEvent(invader), invader->m_Events.CalculateTime(InvaderWakeMs));
            }
        }

        void SummonUlthok(bool fromCeiling)
        {
            Creature* ulthok = instance->SummonCreature(NPC_COMMANDER_ULTHOK, fromCeiling ? UlthokIntroPos : UlthokHomePos);
            if (!ulthok)
                return;

            _ulthokGUID = ulthok->GetGUID();
            ulthok->SetHomePosition(UlthokHomePos);
            if (!fromCeiling)
            {
                ulthok->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                return;
            }

            ulthok->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            ulthok->GetMotionMaster()->MoveJump(UlthokHomePos, 25.0f, 20.0f);
            ulthok->m_Events.AddEvent(new TotTWakeEvent(ulthok), ulthok->m_Events.CalculateTime(UlthokIntroJumpMs));
            if (GameObject* coral = GetGameObject(DATA_ABYSSAL_CORAL))
                coral->SetPhaseMask(2, true);
        }

        void ActivateTeleporter(Creature* teleporter)
        {
            teleporter->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            if (!teleporter->HasAura(SPELL_TOTT_TELEPORTER_VISUAL))
                teleporter->CastSpell(teleporter, SPELL_TOTT_TELEPORTER_VISUAL, true);
        }

        // The entrance quest giver is Captain Taylor for the Alliance and Legionnaire Nazgrim for the Horde
        void SwapEntranceNpc()
        {
            if (!_team || !_entranceNpcGUID)
                return;

            Creature* npc = instance->GetCreature(_entranceNpcGUID);
            if (!npc)
                return;

            uint32 wanted = _team == HORDE ? NPC_LEGIONNAIRE_NAZGRIM : NPC_CAPTAIN_TAYLOR;
            if (npc->GetEntry() != wanted)
                npc->UpdateEntry(wanted);
        }

        uint32 _eventProgress;
        uint32 _taintedSentriesDead;
        uint32 _team;
        uint64 _ulthokGUID;
        uint64 _entranceNpcGUID = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const OVERRIDE
    {
        return new instance_throne_of_the_tides_InstanceMapScript(map);
    }
};

void AddSC_instance_throne_of_the_tides()
{
    RegisterInstanceScript(instance_throne_of_the_tides);
}
