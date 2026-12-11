/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_QUEST_REWARD_DISPLAY_H
#define SKYFIRE_QUEST_REWARD_DISPLAY_H

#include <cstdint>
#include <memory>
#include <set>
#include <utility>

namespace Skyfire
{
    namespace QuestRewards
    {
        // Filter presentation only. The original reward spell must still run
        // after turn-in to update the player's phase and dependent auras.
        template <typename SpellId>
        constexpr SpellId VisibleSpell(SpellId spellId, bool debug = false, bool hidden = false)
        {
            return !debug && spellId > 0 && hidden ? SpellId(0) : spellId;
        }

        // Readers keep a complete snapshot while the world thread reloads SQL.
        class HiddenSpellStore
        {
        public:
            typedef std::set<std::uint32_t> SpellIds;
            HiddenSpellStore() : spells(std::make_shared<SpellIds const>()) { }

            void Replace(SpellIds ids)
            {
                std::shared_ptr<SpellIds const> replacement = std::make_shared<SpellIds const>(std::move(ids));
                std::atomic_store(&spells, replacement);
            }

            template <typename SpellId>
            bool Contains(SpellId spellId) const
            {
                if (spellId <= 0) return false;
                auto snapshot = std::atomic_load(&spells);
                return snapshot->count(std::uint32_t(spellId)) != 0;
            }

        private:
            std::shared_ptr<SpellIds const> spells;
        };
    }
}

#endif
