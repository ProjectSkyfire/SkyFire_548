/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/
/* ScriptData
SDName: instance_uldaman
SD%Complete: 99
SDComment: Need some cosmetics updates when archeadas door are closing (Guardians Waypoints).
SDCategory: Uldaman
EndScriptData */

#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "CreatureAI.h"
#include "uldaman.h"

enum Spells
{
    SPELL_ARCHAEDAS_AWAKEN      = 10347,
    SPELL_AWAKEN_VAULT_WALKER   = 10258,
    SPELL_STONED                = 10255
};

enum Misc
{
    // Archaedas wakes two Vault Warders at 33 percent: the two inside the chamber (x 91 and 118). The other two stand in the
    // corridor west of it (x about 50) and stay asleep.
    VAULT_WARDER_CORRIDOR_MAX_X = 70
};

enum Events
{
    EVENT_SUB_BOSS_AGGRO        = 2228
};

class instance_uldaman : public InstanceMapScript
{
public:
    instance_uldaman() : InstanceMapScript("instance_uldaman", 70) { }

    struct instance_uldaman_InstanceMapScript : public InstanceScript
    {
        instance_uldaman_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() OVERRIDE
        {
            memset(&m_auiEncounter, 0, sizeof(m_auiEncounter));

            archaedasGUID = 0;
            ironayaGUID = 0;
            whoWokeuiArchaedasGUID = 0;

            altarOfTheKeeperTempleDoor = 0;
            archaedasTempleDoor = 0;
            ancientVaultDoor = 0;

            ironayaSealDoor = 0;

            keystoneGUID = 0;

            ironayaSealDoorTimer = 27000; //animation time
            keystoneCheck = false;
            archaedasActivated = false;
        }

        bool IsEncounterInProgress() const OVERRIDE
        {
            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                if (m_auiEncounter[i] == IN_PROGRESS)
                    return true;

            return false;
        }

        uint64 archaedasGUID;
        uint64 ironayaGUID;
        uint64 whoWokeuiArchaedasGUID;

        uint64 altarOfTheKeeperTempleDoor;
        uint64 archaedasTempleDoor;
        uint64 ancientVaultDoor;
        uint64 ironayaSealDoor;

        uint64 keystoneGUID;

        uint32 ironayaSealDoorTimer;
        bool keystoneCheck;
        bool archaedasActivated;                      // the altar works once per attempt

        std::vector<uint64> stoneKeepers;
        std::vector<uint64> altarOfTheKeeperCounts;
        std::vector<uint64> vaultWalkers;
        std::vector<uint64> chamberVaultWarders;
        std::vector<uint64> earthenGuardians;
        std::vector<uint64> archaedasWallMinions;    // minions lined up around the wall

        uint32 m_auiEncounter[MAX_ENCOUNTER];
        std::string str_data;

        void OnGameObjectCreate(GameObject* go) OVERRIDE
        {
            switch (go->GetEntry())
            {
                case GO_ALTAR_OF_THE_KEEPER_TEMPLE_DOOR:         // lock the door
                {
                    altarOfTheKeeperTempleDoor = go->GetGUID();

                    if (m_auiEncounter[0] == DONE)
                        HandleGameObject(0, true, go);
                    break;
                }
                case GO_ARCHAEDAS_TEMPLE_DOOR:
                {
                    archaedasTempleDoor = go->GetGUID();

                    if (m_auiEncounter[0] == DONE)
                        HandleGameObject(0, true, go);
                    break;
                }
                case GO_ANCIENT_VAULT_DOOR:
                {
                    go->SetGoState(GOState::GO_STATE_READY);
                    go->SetUInt32Value(GAMEOBJECT_FIELD_FLAGS, 33);
                    ancientVaultDoor = go->GetGUID();

                    if (m_auiEncounter[1] == DONE)
                        HandleGameObject(0, true, go);
                    break;
                }
                case GO_IRONAYA_SEAL_DOOR:
                {
                    ironayaSealDoor = go->GetGUID();

                    if (m_auiEncounter[2] == DONE)
                        HandleGameObject(0, true, go);
                    break;
                }
                case GO_KEYSTONE:
                {
                    keystoneGUID = go->GetGUID();

                    if (m_auiEncounter[2] == DONE)
                    {
                        HandleGameObject(0, true, go);
                        go->SetUInt32Value(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_INTERACT_COND);
                    }
                    break;
                } 
                default:
                    break;
            }
        }

        // The event creatures' data makes them immune to players and creatures while they are stone (unit_flags 0x300);
        // every awakening clears that with the not-selectable flag and every freeze sets it again, or a woken keeper,
        // minion or Archaedas could not be attacked and never fought.
        void SetFrozenState(Creature* creature)
        {
            creature->setFaction(35);
            creature->RemoveAllAuras();
            //creature->RemoveFlag (UNIT_FIELD_FLAGS, UNIT_FLAG_ANIMATION_FROZEN);
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
        }

        void SetDoor(uint64 guid, bool open)
        {
            GameObject* go = instance->GetGameObject(guid);
            if (!go)
                return;

            HandleGameObject(guid, open);
        }

        void BlockGO(uint64 guid)
        {
            GameObject* go = instance->GetGameObject(guid);
            if (!go)
                return;

            go->SetUInt32Value(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_INTERACT_COND);
        }

        void ActivateStoneKeepers()
        {
            if (GetData(DATA_ALTAR_DOORS) != DONE)
            {
                for (std::vector<uint64>::const_iterator i = stoneKeepers.begin(); i != stoneKeepers.end(); ++i)
                {
                    Creature* target = instance->GetCreature(*i);
                    if (!target || !target->IsAlive())
                        continue;
                    target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                    target->setFaction(14);
                    target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                    target->RemoveAurasDueToSpell(SPELL_STONED);
                    return;        // only want the first one we find
                }
                // if we get this far than all four are dead so open the door
                SetData(DATA_ALTAR_DOORS, DONE);
                SetDoor(archaedasTempleDoor, true); //open next the door too
            }
        }

        void ActivateWallMinions()
        {
            Creature* archaedas = instance->GetCreature(archaedasGUID);
            if (!archaedas)
                return;

            for (std::vector<uint64>::const_iterator i = archaedasWallMinions.begin(); i != archaedasWallMinions.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (!target || !target->IsAlive() || target->getFaction() == 14)
                    continue;
                archaedas->CastSpell(target, SPELL_AWAKEN_VAULT_WALKER, true);
                target->CastSpell(target, SPELL_ARCHAEDAS_AWAKEN, true);
                target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                target->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                target->RemoveAurasDueToSpell(SPELL_STONED);
                target->setFaction(14);
                return;        // only want the first one we find
            }
        }

        // used when Archaedas dies.  All active minions must be despawned.
        void DeActivateMinions()
        {
            // first despawn any aggroed wall minions
            for (std::vector<uint64>::const_iterator i = archaedasWallMinions.begin(); i != archaedasWallMinions.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (!target || target->isDead() || target->getFaction() != 14)
                    continue;
                target->setDeathState(DeathState::JUST_DIED);
                target->RemoveCorpse();
            }

            // Vault Walkers
            for (std::vector<uint64>::const_iterator i = vaultWalkers.begin(); i != vaultWalkers.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (!target || target->isDead() || target->getFaction() != 14)
                    continue;
                target->setDeathState(DeathState::JUST_DIED);
                target->RemoveCorpse();
            }

            // Earthen Guardians
            for (std::vector<uint64>::const_iterator i = earthenGuardians.begin(); i != earthenGuardians.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (!target || target->isDead() || target->getFaction() != 14)
                    continue;
                target->setDeathState(DeathState::JUST_DIED);
                target->RemoveCorpse();
            }
        }

        void ActivateArchaedas(uint64 target)
        {
            // A second click while the fight runs would start his awakening again
            if (archaedasActivated)
                return;

            Creature* archaedas = instance->GetCreature(archaedasGUID);
            if (!archaedas || !archaedas->IsAlive())
                return;

            if (Unit::GetUnit(*archaedas, target))
            {
                archaedasActivated = true;
                archaedas->CastSpell(archaedas, SPELL_ARCHAEDAS_AWAKEN, false);
                whoWokeuiArchaedasGUID = target;
            }
        }

        void ActivateIronaya()
        {
            Creature* ironaya = instance->GetCreature(ironayaGUID);
            if (!ironaya)
                return;

            ironaya->setFaction(415);
            ironaya->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            ironaya->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            ironaya->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }

        void RespawnMinions()
        {
            // Archaedas has reset, so the fight is over: send the minions that are still awake back to sleep
            archaedasActivated = false;
            FreezeAwakeMinions(archaedasWallMinions);
            FreezeAwakeMinions(vaultWalkers);
            FreezeAwakeMinions(earthenGuardians);

            // first respawn any aggroed wall minions
            for (std::vector<uint64>::const_iterator i = archaedasWallMinions.begin(); i != archaedasWallMinions.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (target && target->isDead())
                {
                    target->Respawn();
                    target->GetMotionMaster()->MoveTargetedHome();
                    SetFrozenState(target);
                }
            }

            // Vault Walkers
            for (std::vector<uint64>::const_iterator i = vaultWalkers.begin(); i != vaultWalkers.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (target && target->isDead())
                {
                    target->Respawn();
                    target->GetMotionMaster()->MoveTargetedHome();
                    SetFrozenState(target);
                }
            }

            // Earthen Guardians
            for (std::vector<uint64>::const_iterator i = earthenGuardians.begin(); i != earthenGuardians.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (target && target->isDead())
                {
                    target->Respawn();
                    target->GetMotionMaster()->MoveTargetedHome();
                    SetFrozenState(target);
                }
            }
        }

        // A minion that is awake but not fighting would otherwise stay awake until it is killed
        void FreezeAwakeMinions(std::vector<uint64> const& minions)
        {
            for (std::vector<uint64>::const_iterator i = minions.begin(); i != minions.end(); ++i)
            {
                Creature* target = instance->GetCreature(*i);
                if (target && target->IsAlive() && !target->IsInCombat() && target->getFaction() == 14 && target->AI())
                    target->AI()->Reset();
            }
        }

        void Update(uint32 diff) OVERRIDE
        {
            if (!keystoneCheck)
                return;

            if (ironayaSealDoorTimer <= diff)
            {
                ActivateIronaya();

                SetDoor(ironayaSealDoor, true);
                BlockGO(keystoneGUID);

                SetData(DATA_IRONAYA_DOOR, DONE); //save state
                keystoneCheck = false;
            }
            else
                ironayaSealDoorTimer -= diff;
        }

        void SetData(uint32 type, uint32 data) OVERRIDE
        {
            switch (type)
            {
                case DATA_ALTAR_DOORS:
                {
                    m_auiEncounter[0] = data;
                    if (data == DONE)
                        SetDoor(altarOfTheKeeperTempleDoor, true);
                    break;
                }
                case DATA_ANCIENT_DOOR:
                {
                    m_auiEncounter[1] = data;
                    if (data == DONE) //archeadas defeat
                    {
                        SetDoor(archaedasTempleDoor, true); //re open enter door
                        SetDoor(ancientVaultDoor, true);
                    }
                    break;
                }
                case DATA_IRONAYA_DOOR:
                {
                    m_auiEncounter[2] = data;
                    break;
                }
                case DATA_STONE_KEEPERS:
                {
                    ActivateStoneKeepers();
                    break;
                }
                case DATA_MINIONS:
                {
                    switch (data)
                    {
                        case NOT_STARTED:
                        {
                            if (m_auiEncounter[0] == DONE) //if players opened the doors
                                SetDoor(archaedasTempleDoor, true);

                            RespawnMinions();
                            break;
                        }
                        case IN_PROGRESS:
                        {
                            ActivateWallMinions();
                            break;
                        }
                        case SPECIAL:
                        {
                            DeActivateMinions();
                            break;
                        }
                    }
                    break;
                }
                case DATA_IRONAYA_SEAL:
                {
                    keystoneCheck = true;
                    break;
                }
                default:
                    break;
            }

            if (data == DONE)
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << m_auiEncounter[0] << ' ' << m_auiEncounter[1] << ' ' << m_auiEncounter[2];

                str_data = saveStream.str();

                SaveToDB();
                OUT_SAVE_INST_DATA_COMPLETE;
            }
        }

        void SetData64(uint32 type, uint64 data) OVERRIDE
        {
            // Archaedas
            if (type == 0 && !archaedasActivated)
            {
                ActivateArchaedas (data);
                if (archaedasActivated)
                    SetDoor(archaedasTempleDoor, false); //close when event is started
            }
        }

        std::string GetSaveData() OVERRIDE
        {
            return str_data;
        }

        void Load(const char* in) OVERRIDE
        {
            if (!in)
            {
                OUT_LOAD_INST_DATA_FAIL;
                return;
            }

            OUT_LOAD_INST_DATA(in);

            std::istringstream loadStream(in);
            loadStream >> m_auiEncounter[0] >> m_auiEncounter[1] >> m_auiEncounter[2];

            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
            {
                if (m_auiEncounter[i] == IN_PROGRESS)
                    m_auiEncounter[i] = NOT_STARTED;
            }

            OUT_LOAD_INST_DATA_COMPLETE;
        }

        void OnCreatureCreate(Creature* creature) OVERRIDE
        {
            switch (creature->GetEntry())
            {
                case 4857:    // Stone Keeper
                {
                    SetFrozenState(creature);
                    stoneKeepers.push_back(creature->GetGUID());
                    break;
                }
                case 7309:    // Earthen Custodian
                {
                    archaedasWallMinions.push_back(creature->GetGUID());
                    break;
                }
                case 7077:    // Earthen Hallshaper
                {
                    archaedasWallMinions.push_back(creature->GetGUID());
                    break;
                }
                case 7076:    // Earthen Guardian
                {
                    earthenGuardians.push_back(creature->GetGUID());
                    break;
                }
                case 7228:    // Ironaya
                {
                    ironayaGUID = creature->GetGUID();

                    if (m_auiEncounter[2] != DONE)
                        SetFrozenState(creature);
                    break;
                }
                case 10120:    // Vault Warder
                {
                    vaultWalkers.push_back(creature->GetGUID());
                    if (creature->GetPositionX() >= VAULT_WARDER_CORRIDOR_MAX_X)
                        chamberVaultWarders.push_back(creature->GetGUID());
                    break;
                }
                case 2748:    // Archaedas
                {
                    archaedasGUID = creature->GetGUID();
                    break;
                }
            }
        }

        static uint64 GetGuidAt(std::vector<uint64> const& guids, size_t index)
        {
            return index < guids.size() ? guids[index] : 0;
        }

        uint64 GetData64(uint32 identifier) const OVERRIDE
        {
            switch (identifier)
            {
                case 0:
                    return whoWokeuiArchaedasGUID;
                case 1:
                case 2:
                    return GetGuidAt(chamberVaultWarders, identifier - 1);
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    return GetGuidAt(earthenGuardians, identifier - 5);
                default:
                    break;
            }

            return 0;
        } // end GetData64

        void ProcessEvent(WorldObject* /*gameObject*/, uint32 eventId) OVERRIDE
        {
            switch (eventId)
            {
                case EVENT_SUB_BOSS_AGGRO:
                {
                    SetData(DATA_STONE_KEEPERS, IN_PROGRESS); // activate the Stone Keepers
                    break;
                }
                default:
                    break;
            }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const OVERRIDE
    {
        return new instance_uldaman_InstanceMapScript(map);
    }
};

void AddSC_instance_uldaman()
{
    new instance_uldaman();
}
