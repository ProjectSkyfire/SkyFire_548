/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_south.h"
#include "Creature.h"
#include "ThreatManager.h"
#include "HostileRefManager.h"
#include "DatabaseEnv.h"
#include <cstdlib>
#include <iostream>

uint32 realmID = 0;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32,std::string> realmNameStore;

namespace
{
CreatureTemplate const creatureTemplate = {};
class Sailor : public Creature
{
public:
    Sailor()
    {
        Object::_Create(1,55999,HIGHGUID_UNIT);
        m_creatureInfo=&creatureTemplate;
        SetCreateHealth(396);
        // Reproduce LoadCreatureFromDB zeroing health, then the generic aura
        // marking this living, feigning creature as a corpse for the client.
        SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        SetMaxHealth(0); SetHealth(0);
        SetFlag(OBJECT_FIELD_DYNAMIC_FLAGS,UNIT_DYNFLAG_DEAD);
        SetStandState(UNIT_STAND_STATE_DEAD);
    }
};
void Check(bool value,char const* message)
{
    if (!value) { std::cerr<<message<<'\n';std::exit(EXIT_FAILURE); }
}
}

int main()
{
    Sailor sailor;
    Check(sailor.IsAlive() && !sailor.GetHealth() && !sailor.GetMaxHealth(),"Reproduce the living zero-health loader state");
    for (unsigned i=0;i<2;++i)
    {
        PeiWu::SetInjuredSailorState(sailor);
        Check(sailor.GetMaxHealth()==396 && sailor.GetHealth()==99,"Restore captured injured health instead of a corpse or full healing");
        Check(sailor.getStandState()==UNIT_STAND_STATE_STAND && sailor.HasFlag(UNIT_FIELD_FLAGS2,UNIT_FLAG2_FEIGN_DEATH),"Feign death supplies the captured pose without the dead stand state");
        Check(!sailor.HasFlag(OBJECT_FIELD_DYNAMIC_FLAGS,UNIT_DYNFLAG_DEAD),"Do not send the corpse flag that blocks pickup");
        Check(sailor.HasFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK),"Expose the scripted rescue interaction");
        Check((sailor.GetUInt32Value(UNIT_FIELD_FLAGS)&(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC))==(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC),"Preserve the native damage immunities");
    }
    sailor.AddUnitState(UNIT_STATE_DIED | UNIT_STATE_STUNNED);
    PeiWu::ClearInjuredSailorState(sailor);
    Check(!sailor.HasFlag(UNIT_FIELD_FLAGS2,UNIT_FLAG2_FEIGN_DEATH) && !sailor.HasFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_STUNNED | UNIT_FLAG_DISABLE_POWERS),"Clear the injury flags before boarding the carrier");
    Check(!sailor.HasUnitState(UNIT_STATE_DIED | UNIT_STATE_STUNNED) && !sailor.HasFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK),"Claimed sailors cannot be picked up twice or remain internally dead");
    Check(sailor.IsAlive() && sailor.GetHealth()==99 && sailor.HasFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC),"Pickup preserves living health and native immunities");
    PeiWu::SetInjuredSailorState(sailor);
    Check(sailor.GetHealth()==99 && sailor.HasFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK),"Failed boarding can restore a usable injured sailor");
    return EXIT_SUCCESS;
}
