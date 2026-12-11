/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See COPYRIGHT file for Copyright information
*/

#include "QuestRewardDisplay.h"

#include <cstdint>
#include <type_traits>

using Skyfire::QuestRewards::VisibleSpell;
using Skyfire::QuestRewards::IsHiddenPhasingHelper;

// Both quest packet fields must hide the maintenance spell, while genuine
// rewards, empty fields and the signed remove-source-aura sentinel survive.
static_assert(VisibleSpell(std::uint32_t(89457)) == 0, "Hide phase helper reward");
static_assert(VisibleSpell(std::int32_t(89457)) == 0, "Hide phase helper cast reward");
static_assert(VisibleSpell(std::uint32_t(81804)) == 0, "Hide Redridge zone detection reward");
static_assert(VisibleSpell(std::int32_t(81804)) == 0, "Hide Redridge zone detection cast");
static_assert(VisibleSpell(std::int32_t(85598)) == 0, "Hide the other zone-16 detection helper");
static_assert(VisibleSpell(std::int32_t(93425)) == 0, "Hide zone aura refresh scripts");
static_assert(VisibleSpell(std::int32_t(82238)) == 0, "Hide player phase-update helpers");
static_assert(VisibleSpell(std::int32_t(134209)) == 0, "Hide MoP player phase/aura refresh helpers");
static_assert(VisibleSpell(std::int32_t(94535)) == 0, "Hide combined phase and zone refresh scripts");
static_assert(VisibleSpell(std::int32_t(59187)) == 0, "Hide quest-visibility forcecast wrappers");
static_assert(VisibleSpell(std::uint32_t(3044)) == 3044, "Preserve learned ability rewards");
static_assert(VisibleSpell(std::int32_t(21562)) == 21562, "Preserve ordinary cast rewards");
static_assert(VisibleSpell(std::uint32_t(0)) == 0, "Preserve empty rewards");
static_assert(VisibleSpell(std::int32_t(-1)) == -1, "Preserve signed aura-removal sentinel");
static_assert(VisibleSpell(std::uint32_t(89457), true) == 89457, "Debug reveals hidden reward helper");
static_assert(VisibleSpell(std::int32_t(89457), true) == 89457, "Debug reveals hidden cast helper");
static_assert(VisibleSpell(std::uint32_t(3044), true) == 3044, "Debug preserves ordinary reward");
static_assert(VisibleSpell(std::int32_t(81804), true) == 81804, "Debug reveals zone detection helpers");
static_assert(VisibleSpell(std::int32_t(12345), false, IsHiddenPhasingHelper(true, true, false)) == 0,
    "Hide other client-hidden phasing helpers without enumerating spell IDs");
static_assert(VisibleSpell(std::int32_t(12345), true, IsHiddenPhasingHelper(true, true, false)) == 12345,
    "Debug reveals metadata-filtered phasing helpers");
static_assert(VisibleSpell(std::int32_t(21562), false, IsHiddenPhasingHelper(true, false, false)) == 21562,
    "Do not hide ordinary buffs just because a wrapper is hidden");
static_assert(VisibleSpell(std::int32_t(53821), false, IsHiddenPhasingHelper(true, true, true)) == 53821,
    "Preserve genuine spell-teaching rewards even when hidden or mixed with phasing");
static_assert(!IsHiddenPhasingHelper(true, true, true), "Preserve mixed phasing and ordinary buff rewards");
static_assert(!IsHiddenPhasingHelper(false, true, false), "Visible utility rewards remain visible");
static_assert(VisibleSpell(std::int32_t(-1), false, true) == -1, "Preserve signed sentinel even with helper metadata");
static_assert(std::is_same<decltype(VisibleSpell(std::int32_t(-1))), std::int32_t>::value,
    "Do not change the signed cast field type");

int main()
{
    return 0;
}
