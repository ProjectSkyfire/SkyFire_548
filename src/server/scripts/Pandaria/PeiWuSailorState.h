/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_PEI_WU_SAILOR_STATE_H
#define SKYFIRE_PEI_WU_SAILOR_STATE_H

#include "Creature.h"

namespace PeiWu
{
inline void SetInjuredSailorState(Creature& sailor)
{
    // The capture has 99/396 health, standing bytes and the feign-death flag.
    // Restore the health pool zeroed by the loader's DISABLE_POWERS handling.
    sailor.RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS);
    sailor.SetMaxHealth(sailor.GetCreateHealth());
    sailor.SetHealth(sailor.CountPctFromMaxHealth(25));
    sailor.SetStandState(UNIT_STAND_STATE_STAND);
    sailor.SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS | UNIT_FLAG_STUNNED);
    sailor.SetFlag(UNIT_FIELD_FLAGS2,UNIT_FLAG2_FEIGN_DEATH);
    // The generic permanent-death aura adds this, but the native sailor has none.
    sailor.RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS,UNIT_DYNFLAG_DEAD);
    sailor.SetFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
}

inline void ClearInjuredSailorState(Creature& sailor)
{
    sailor.RemoveAurasDueToSpell(130966);
    sailor.RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS | UNIT_FLAG_STUNNED);
    sailor.RemoveFlag(UNIT_FIELD_FLAGS2,UNIT_FLAG2_FEIGN_DEATH);
    sailor.RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS,UNIT_DYNFLAG_DEAD);
    sailor.ClearUnitState(UNIT_STATE_DIED | UNIT_STATE_STUNNED);
    sailor.SetStandState(UNIT_STAND_STATE_STAND);
    sailor.RemoveFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
}
}
#endif
