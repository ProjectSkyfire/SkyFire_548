/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See COPYRIGHT file for Copyright information
*/

#ifndef SKYFIRE_QUEST_REWARD_DISPLAY_H
#define SKYFIRE_QUEST_REWARD_DISPLAY_H

namespace Skyfire
{
    namespace QuestRewards
    {
        // Filter presentation only. The original reward spell must still run
        // after turn-in to update the player's phase and dependent auras.
        template <typename SpellId>
        constexpr SpellId VisibleSpell(SpellId spellId, bool debug = false)
        {
            return !debug && spellId == 89457 ? SpellId(0) : spellId;
        }
    }
}

#endif
