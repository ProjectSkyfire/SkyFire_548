/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SF_BATTLEGROUND_BOT_POLICY_H
#define SF_BATTLEGROUND_BOT_POLICY_H
#include <cstdint>
namespace BattlegroundBotPolicy
{
    inline unsigned SelectionMinimum(unsigned nativeMinimum,unsigned maximum,bool enabled,bool queuedBots)
    {
        return enabled && queuedBots ? maximum : nativeMinimum;
    }
    // One human total is sufficient; neither faction needs its own human.
    inline bool CanStart(bool bots, bool human, unsigned alliance, unsigned horde,
        unsigned maximum, bool fillToMaximum)
    {
        return !bots || (human && (!fillToMaximum ||
            (maximum && alliance >= maximum && horde >= maximum)));
    }
    inline unsigned Missing(unsigned maximum, unsigned waiting, bool human)
    {
        return human && waiting < maximum ? maximum - waiting : 0;
    }
    inline bool CanEnter(bool enabled, bool invited, bool humanInInstance)
    {
        return enabled && invited && humanInInstance;
    }
    inline bool ShouldWithdraw(bool enabled, bool humanWaiting, bool humanInInstance,
        bool humanInvited, bool humanEntering)
    {
        return !enabled || !(humanWaiting || humanInInstance || humanInvited || humanEntering);
    }
}
#endif
