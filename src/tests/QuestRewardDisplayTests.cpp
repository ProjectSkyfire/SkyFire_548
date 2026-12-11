/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "QuestRewardDisplay.h"
#include <cstdint>
#include <type_traits>

using Skyfire::QuestRewards::HiddenSpellStore;
using Skyfire::QuestRewards::VisibleSpell;

static_assert(VisibleSpell(std::uint32_t(81804), false, true) == 0, "Hide a configured reward");
static_assert(VisibleSpell(std::int32_t(81804), false, true) == 0, "Hide a configured cast reward");
static_assert(VisibleSpell(std::uint32_t(81804)) == 81804, "Unlisted helpers are controlled by SQL");
static_assert(VisibleSpell(std::int32_t(81804), true, true) == 81804, "Debug reveals configured helpers");
static_assert(VisibleSpell(std::int32_t(-1), false, true) == -1, "Preserve aura-removal sentinel");
static_assert(VisibleSpell(std::uint32_t(0), false, true) == 0, "Preserve empty rewards");
static_assert(std::is_same<decltype(VisibleSpell(std::int32_t(-1))), std::int32_t>::value,
    "Do not change the signed cast field type");

int main()
{
    HiddenSpellStore spells;
    if (spells.Contains(81804)) return 1;
    spells.Replace({81804, 89457});
    if (!spells.Contains(81804) || !spells.Contains(89457)) return 2;
    if (VisibleSpell(std::uint32_t(81804), false, spells.Contains(81804)) != 0) return 3;
    if (VisibleSpell(std::int32_t(81804), true, spells.Contains(81804)) != 81804) return 4;
    if (VisibleSpell(std::uint32_t(3044), false, spells.Contains(3044)) != 3044) return 5;
    if (VisibleSpell(std::int32_t(21562), false, spells.Contains(21562)) != 21562) return 6;
    if (spells.Contains(0) || spells.Contains(-1)) return 7;
    spells.Replace({12345}); // A new SQL row needs no compiled spell ID.
    if (spells.Contains(81804) || spells.Contains(89457) || !spells.Contains(12345)) return 8;
    if (VisibleSpell(std::int32_t(12345), false, spells.Contains(12345)) != 0) return 9;
    if (VisibleSpell(std::int32_t(81804), false, spells.Contains(81804)) != 81804) return 10;
    spells.Replace({}); // Deleting all rows clears the previous cache.
    if (spells.Contains(12345)) return 11;
    return 0;
}
