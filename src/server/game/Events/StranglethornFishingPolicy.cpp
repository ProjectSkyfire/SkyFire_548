/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "StranglethornFishing.h"

bool StranglethornFishing::IsPrizeQuest(uint32 questId)
{
    return questId == 8193 || questId == 32435 || questId == 32436;
}

bool StranglethornFishing::IsContestSchool(uint32 mapId, uint32 zoneId, uint32 goType, bool fishingActive)
{
    return fishingActive && mapId == 0 && (zoneId == 33 || zoneId == 5287) && goType == 25;
}

uint32 StranglethornFishing::PrizeForState(uint32 savedState, uint32 cycle)
{
    if (!cycle)
        return 0;
    uint32 rank = savedState / 4 == cycle ? savedState % 4 : 0;
    switch (rank)
    {
        case 0: return 8193;
        case 1: return 32435;
        case 2: return 32436;
        default: return 0;
    }
}

uint32 StranglethornFishing::StateAfterPrize(uint32 savedState, uint32 cycle)
{
    if (!PrizeForState(savedState, cycle))
        return savedState;
    return cycle * 4 + (savedState / 4 == cycle ? savedState % 4 : 0) + 1;
}
