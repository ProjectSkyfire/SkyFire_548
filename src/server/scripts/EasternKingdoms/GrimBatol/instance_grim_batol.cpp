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
#include "Map.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "grim_batol.h"
#include <sstream>

namespace
{
    ObjectData const creatureData[] =
    {
        { NPC_GENERAL_UMBRISS, DATA_GENERAL_UMBRISS },
        { NPC_FORGEMASTER_THRONGUS, DATA_FORGEMASTER_THRONGUS },
        { NPC_DRAHGA_SHADOWBURNER, DATA_DRAHGA_SHADOWBURNER },
        { NPC_ERUDAX, DATA_ERUDAX },
        { NPC_VALIONA, DATA_VALIONA },
        { NPC_FACELESS_PORTAL_STALKER, DATA_FACELESS_PORTAL_STALKER },
        { 0, 0 }
    };

    enum GrimBatolEvents
    {
        EVENT_DESPAWN_BATTERED_RED_DRAKES = 1,
        EVENT_RESPAWN_EGGS,
        EVENT_FORWARD_SUMMONS
    };

    uint32 const DrakeDespawnDelay = 180000;
    uint32 const EggRespawnDelay = 30000;
    uint32 const ForwardSummonsDelay = 100;
    uint32 const NetsOfTheDrakes = 5;

    // Summons of a boss' spells belong to the player who cast them, so the script hands them to the boss
    uint32 GetSummonOwner(uint32 entry)
    {
        switch (entry)
        {
            case NPC_CAVE_IN_STALKER:
                return DATA_FORGEMASTER_THRONGUS;
            case NPC_INVOKED_FLAMING_SPIRIT:
            case NPC_SEEPING_TWILIGHT:
            case NPC_DEVOURING_FLAMES:
                return DATA_DRAHGA_SHADOWBURNER;
            case NPC_SHADOW_GALE_STALKER:
            case NPC_HATCHED_TWILIGHT_EGG:
            case NPC_TWILIGHT_HATCHLING:
                return DATA_ERUDAX;
            default:
                return GRIM_BATOL_MAX_ENCOUNTER;
        }
    }
}

class instance_grim_batol : public InstanceMapScript
{
public:
    instance_grim_batol() : InstanceMapScript("instance_grim_batol", 670) { }

    struct instance_grim_batol_InstanceMapScript : public InstanceScript
    {
        explicit instance_grim_batol_InstanceMapScript(InstanceMap* map) : InstanceScript(map),
            _drakeState(DRAKES_IMPRISONED), _destroyedNets(0), _initialSetupDone(false)
        {
            SetBossNumber(GRIM_BATOL_MAX_ENCOUNTER);
            LoadObjectData(creatureData, NULL);
        }

        // The drakes of the entrance are put there once, and not at all after the party has used them
        void OnPlayerEnter(Player* /*player*/) OVERRIDE
        {
            if (_initialSetupDone)
                return;

            _initialSetupDone = true;

            if (_drakeState != DRAKES_DESPAWNED)
                instance->SummonCreatureGroup(SUMMON_GROUP_BATTERED_DRAKES);
        }

        void OnCreatureCreate(Creature* creature) OVERRIDE
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_ALEXSTRASZAS_EGG:
                    creature->SetCorpseDelay(DAY);
                    _eggGUIDs.insert(creature->GetGUID());
                    break;
                case NPC_BATTERED_RED_DRAKE_BOMBARDMENT:
                    _drakeGUIDs.insert(creature->GetGUID());
                    break;
                default:
                    if (GetSummonOwner(creature->GetEntry()) < GRIM_BATOL_MAX_ENCOUNTER)
                    {
                        _summonsToForward.push_back(creature->GetGUID());
                        _events.ScheduleEvent(EVENT_FORWARD_SUMMONS, ForwardSummonsDelay);
                    }
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) OVERRIDE
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_ERUDAX)
            {
                if (Creature* portal = GetCreature(DATA_FACELESS_PORTAL_STALKER))
                {
                    if (state == IN_PROGRESS)
                        portal->CastSpell(portal, SPELL_PORTAL_VISUAL, true);
                    else
                        portal->RemoveAurasDueToSpell(SPELL_PORTAL_VISUAL);
                }

                if (state == FAIL)
                    _events.ScheduleEvent(EVENT_RESPAWN_EGGS, EggRespawnDelay);
                else if (state == DONE)
                    for (uint64 guid : _eggGUIDs)
                        if (Creature* egg = instance->GetCreature(guid))
                            egg->DespawnOrUnsummon();
            }
            return true;
        }

        uint32 GetData(uint32 type) const OVERRIDE
        {
            if (type == DATA_BATTERED_RED_DRAKE_STATE)
                return _drakeState;
            return 0;
        }

        void SetData(uint32 type, uint32 /*data*/) OVERRIDE
        {
            switch (type)
            {
                case DATA_BATTERED_RED_DRAKE_NET_DESTROYED:
                    ++_destroyedNets;
                    if (_destroyedNets >= NetsOfTheDrakes && _drakeState == DRAKES_IMPRISONED)
                    {
                        _drakeState = DRAKES_FREED;
                        SaveToDB();
                    }
                    break;
                case DATA_START_BATTERED_RED_DRAKE_DESPAWN_EVENT:
                    if (_drakeState != DRAKES_DESPAWNED)
                    {
                        _drakeState = DRAKES_DESPAWNED;
                        SaveToDB();
                        _events.ScheduleEvent(EVENT_DESPAWN_BATTERED_RED_DRAKES, DrakeDespawnDelay);
                    }
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) OVERRIDE
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_DESPAWN_BATTERED_RED_DRAKES:
                        // A drake that carries a player flies on until its ride is over
                        for (uint64 guid : _drakeGUIDs)
                            if (Creature* drake = instance->GetCreature(guid))
                                if (!drake->GetVehicleKit() || !drake->GetVehicleKit()->GetPassenger(0))
                                    drake->DespawnOrUnsummon();
                        break;
                    case EVENT_RESPAWN_EGGS:
                        for (uint64 guid : _eggGUIDs)
                            if (Creature* egg = instance->GetCreature(guid))
                                if (!egg->IsAlive())
                                    egg->Respawn(true);
                        break;
                    case EVENT_FORWARD_SUMMONS:
                        ForwardSummons();
                        break;
                    default:
                        break;
                }
            }
        }

        std::string GetSaveData() OVERRIDE
        {
            std::ostringstream saveStream;
            saveStream << "G B " << GetBossSaveData() << _drakeState;
            return saveStream.str();
        }

        void Load(char const* data) OVERRIDE
        {
            if (!data)
                return;

            std::istringstream loadStream(data);
            char head1 = 0;
            char head2 = 0;
            uint32 states[GRIM_BATOL_MAX_ENCOUNTER];
            if (!(loadStream >> head1 >> head2) || head1 != 'G' || head2 != 'B')
                return;

            for (uint8 i = 0; i < GRIM_BATOL_MAX_ENCOUNTER; ++i)
                if (!(loadStream >> states[i]))
                    return;

            uint32 drakeState = DRAKES_IMPRISONED;
            loadStream >> drakeState;
            _drakeState = std::min<uint32>(drakeState, DRAKES_DESPAWNED);

            for (uint8 i = 0; i < GRIM_BATOL_MAX_ENCOUNTER; ++i)
            {
                if (states[i] == IN_PROGRESS || states[i] > SPECIAL)
                    states[i] = NOT_STARTED;
                SetBossState(i, EncounterState(states[i]));
            }
        }

    private:
        void ForwardSummons()
        {
            std::vector<uint64> guids;
            guids.swap(_summonsToForward);
            for (uint64 guid : guids)
            {
                Creature* summon = instance->GetCreature(guid);
                if (!summon)
                    continue;

                Creature* owner = GetCreature(GetSummonOwner(summon->GetEntry()));
                if (!owner || !owner->IsAIEnabled || !summon->IsAlive())
                    continue;

                // The boss already has the summons of its own spells
                TempSummon const* tempSummon = summon->ToTempSummon();
                if (tempSummon && tempSummon->GetSummonerGUID() == owner->GetGUID())
                    continue;

                owner->AI()->JustSummoned(summon);
            }
        }

        EventMap _events;
        std::set<uint64> _eggGUIDs;
        std::set<uint64> _drakeGUIDs;
        std::vector<uint64> _summonsToForward;
        uint32 _drakeState;
        uint32 _destroyedNets;
        bool _initialSetupDone;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const OVERRIDE
    {
        return new instance_grim_batol_InstanceMapScript(map);
    }
};

void AddSC_instance_grim_batol()
{
    RegisterInstanceScript(instance_grim_batol);
}
