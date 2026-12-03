/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See COPYRIGHT file for Copyright information
*/

#include "QuestRewardDisplay.h"

#include <cstdint>
#include <type_traits>

using Skyfire::QuestRewards::VisibleSpell;

// Both quest packet fields must hide the maintenance spell, while genuine
// rewards, empty fields and the signed remove-source-aura sentinel survive.
static_assert(VisibleSpell(std::uint32_t(89457)) == 0, "Hide phase helper reward");
static_assert(VisibleSpell(std::int32_t(89457)) == 0, "Hide phase helper cast reward");
static_assert(VisibleSpell(std::uint32_t(3044)) == 3044, "Preserve learned ability rewards");
static_assert(VisibleSpell(std::int32_t(21562)) == 21562, "Preserve ordinary cast rewards");
static_assert(VisibleSpell(std::uint32_t(0)) == 0, "Preserve empty rewards");
static_assert(VisibleSpell(std::int32_t(-1)) == -1, "Preserve signed aura-removal sentinel");
static_assert(VisibleSpell(std::uint32_t(89457), true) == 89457, "Debug reveals hidden reward helper");
static_assert(VisibleSpell(std::int32_t(89457), true) == 89457, "Debug reveals hidden cast helper");
static_assert(VisibleSpell(std::uint32_t(3044), true) == 3044, "Debug preserves ordinary reward");
static_assert(std::is_same<decltype(VisibleSpell(std::int32_t(-1))), std::int32_t>::value,
    "Do not change the signed cast field type");

int main()
{
    return 0;
}
