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
        // Zone refresh scripts and quest-visibility wrappers may have no aura
        // effects of their own. Keep these native maintenance spells out of rewards.
        template <typename SpellId>
        constexpr bool IsZoneMaintenanceSpell(SpellId spellId)
        {
            return spellId == 49416 || spellId == 59187 || spellId == 65397 || spellId == 65399 ||
                spellId == 65425 || spellId == 73714 || spellId == 74897 || spellId == 76629 ||
                spellId == 76652 || spellId == 77668 || spellId == 79677 || spellId == 81804 ||
                spellId == 82238 || spellId == 82283 || spellId == 82896 || spellId == 84034 ||
                spellId == 85398 || spellId == 85598 || spellId == 85954 || spellId == 86297 ||
                spellId == 86298 || spellId == 89180 || spellId == 89457 || spellId == 91098 ||
                spellId == 93425 || spellId == 93862 || spellId == 93997 || spellId == 94440 ||
                spellId == 94535 || spellId == 94634 || spellId == 94828 || spellId == 95840 ||
                spellId == 96878 || spellId == 98364 || spellId == 102863 || spellId == 103261 ||
                spellId == 105318 || spellId == 106963 || spellId == 108387 || spellId == 118854 ||
                spellId == 120004 || spellId == 120346 || spellId == 120750 || spellId == 122788 ||
                spellId == 123684 || spellId == 124074 || spellId == 125158 || spellId == 129394 ||
                spellId == 131341 || spellId == 131342 || spellId == 134209 || spellId == 134715 ||
                spellId == 135460;
        }

        // Hide only pure phasing effects. Mixed rewards, learned abilities and
        // ordinary buffs can also be delivered by hidden reward wrappers.
        constexpr bool IsHiddenPhasingHelper(bool hiddenClientSide, bool phasingEffect, bool otherEffects)
        {
            return hiddenClientSide && phasingEffect && !otherEffects;
        }

        // Filter presentation only. The original reward spell must still run
        // after turn-in to update the player's phase and dependent auras.
        template <typename SpellId>
        constexpr SpellId VisibleSpell(SpellId spellId, bool debug = false, bool hiddenPhasingHelper = false)
        {
            return !debug && spellId > 0 && (IsZoneMaintenanceSpell(spellId) || hiddenPhasingHelper) ? SpellId(0) : spellId;
        }
    }
}

#endif
