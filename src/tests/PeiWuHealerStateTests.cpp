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
class Healer : public Creature
{
public:
    explicit Healer(uint32 low)
    {
        Object::_Create(low,60834,HIGHGUID_UNIT);
        m_creatureInfo=&creatureTemplate;
        SetMaxHealth(396); SetHealth(120);
        Relocate(249.0f,3950.0f,66.0f);
        SetReactState(REACT_PASSIVE);
    }
    void SetDead() { m_deathState=DeathState::CORPSE; }
};
void Check(bool value,char const* message)
{
    if (!value) { std::cerr<<message<<'\n'; std::exit(EXIT_FAILURE); }
}
}
int main()
{
    Healer healer(1),enemy(2);
    Check(PeiWu::ResumeWoundHealing(healer),"An idle healer may heal");
    healer.SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IN_COMBAT);
    enemy.getThreatManager().doAddThreat(&healer,1.0f);
    Check(!PeiWu::ResumeWoundHealing(healer) && healer.IsInCombat(),"Incoming enemy threat must interrupt healing and prevent rescue");
    enemy.getThreatManager().clearReferences();
    Check(healer.IsInCombat(),"Removing the enemy threat alone leaves a passive NPC in combat");
    Check(PeiWu::ResumeWoundHealing(healer) && !healer.IsInCombat(),"Clearing the last hostile reference permits healing and rescue again");
    Check(healer.GetHealth()==120 && healer.GetPositionX()==249.0f && healer.GetPositionY()==3950.0f,"Recovery must preserve injured health and the wound position");
    healer.SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IN_COMBAT);
    healer.getThreatManager().doAddThreat(&enemy,1.0f);
    Check(!PeiWu::ResumeWoundHealing(healer),"A healer with outgoing threat remains engaged");
    healer.getThreatManager().clearReferences();
    Check(PeiWu::ResumeWoundHealing(healer),"Recovery is repeatable after later attacks");
    healer.SetDead();
    Check(!PeiWu::ResumeWoundHealing(healer),"A dead healer never contributes");
    return EXIT_SUCCESS;
}
