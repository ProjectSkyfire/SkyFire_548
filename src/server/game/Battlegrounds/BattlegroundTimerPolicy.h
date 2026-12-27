/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SF_BATTLEGROUND_TIMER_POLICY_H
#define SF_BATTLEGROUND_TIMER_POLICY_H
namespace BattlegroundTimerPolicy
{
    // The active-status packet's remaining time is a closing countdown, not
    // the preparation countdown or the map's normal match time limit.
    inline unsigned ClientCloseTime(bool ending,bool inProgress,bool premature,unsigned closeTime,unsigned prematureTime)
    {
        return ending?closeTime:(inProgress && premature?prematureTime:0);
    }
}
#endif
