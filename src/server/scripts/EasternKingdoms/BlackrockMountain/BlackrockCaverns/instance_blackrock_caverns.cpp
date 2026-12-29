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
#include "TemporarySummon.h"
#include "blackrock_caverns.h"
#include <sstream>

namespace
{
    ObjectData const creatureData[] =
    {
        { NPC_ROMOGG_BONECRUSHER, DATA_ROMOGG_BONECRUSHER },
        { NPC_CORLA_HERALD_OF_TWILIGHT, DATA_CORLA_HERALD_OF_TWILIGHT },
        { NPC_KARSH_STEELBENDER, DATA_KARSH_STEELBENDER },
        { NPC_BEAUTY, DATA_BEAUTY },
        { NPC_ASCENDANT_LORD_OBSIDIUS, DATA_ASCENDANT_LORD_OBSIDIUS },
        { 0, 0 }
    };

    uint32 const ForwardSummonsDelay = 100;

    // The Quake of Rom'ogg is cast by whoever stands in it and the Bound Flames of Karsh by a stalker, so the summons belong to them.
    // The boss despawns them with the others
    uint32 GetSummonOwner(uint32 entry)
    {
        switch (entry)
        {
            case NPC_QUAKE:
            case NPC_ANGERED_EARTH:
                return DATA_ROMOGG_BONECRUSHER;
            case NPC_BOUND_FLAMES:
                return DATA_KARSH_STEELBENDER;
            default:
                return BLACKROCK_CAVERNS_MAX_ENCOUNTER;
        }
    }
}

class instance_blackrock_caverns : public InstanceMapScript
{
public:
    instance_blackrock_caverns() : InstanceMapScript("instance_blackrock_caverns", 645) { }

    struct instance_blackrock_caverns_InstanceMapScript : public InstanceScript
    {
        explicit instance_blackrock_caverns_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetBossNumber(BLACKROCK_CAVERNS_MAX_ENCOUNTER);
            LoadObjectData(creatureData, NULL);
        }

        void OnCreatureCreate(Creature* creature) OVERRIDE
        {
            InstanceScript::OnCreatureCreate(creature);

            if (GetSummonOwner(creature->GetEntry()) < BLACKROCK_CAVERNS_MAX_ENCOUNTER)
            {
                _summonsToForward.push_back(creature->GetGUID());
                _events.ScheduleEvent(DATA_FORWARD_SUMMONS, ForwardSummonsDelay);
            }
        }

        void Update(uint32 diff) OVERRIDE
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
                if (eventId == DATA_FORWARD_SUMMONS)
                    ForwardSummons();
        }

        std::string GetSaveData() OVERRIDE
        {
            std::ostringstream saveStream;
            saveStream << "B C " << GetBossSaveData();
            return saveStream.str();
        }

        void Load(char const* data) OVERRIDE
        {
            if (!data)
                return;

            std::istringstream loadStream(data);
            char head1 = 0;
            char head2 = 0;
            uint32 states[BLACKROCK_CAVERNS_MAX_ENCOUNTER];
            if (!(loadStream >> head1 >> head2) || head1 != 'B' || head2 != 'C')
                return;

            for (uint8 i = 0; i < BLACKROCK_CAVERNS_MAX_ENCOUNTER; ++i)
                if (!(loadStream >> states[i]))
                    return;

            for (uint8 i = 0; i < BLACKROCK_CAVERNS_MAX_ENCOUNTER; ++i)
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
        std::vector<uint64> _summonsToForward;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const OVERRIDE
    {
        return new instance_blackrock_caverns_InstanceMapScript(map);
    }
};

void AddSC_instance_blackrock_caverns()
{
    RegisterInstanceScript(instance_blackrock_caverns);
}
