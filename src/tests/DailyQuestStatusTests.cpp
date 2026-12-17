/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#include "DailyQuestStatus.h"
#include <iostream>
#include <vector>

int main()
{
    unsigned failures = 0;
    auto check = [&](bool result, char const* message)
    {
        if (!result) { ++failures; std::cerr << message << '\n'; }
    };
    DailyQuestStatus player;
    check(player.CanTake(26452), "An uncompleted daily must be available");
    check(player.Record(26452), "First reward must record its lockout");
    check(!player.CanTake(26452), "A rewarded daily must reject another acceptance or reward");
    check(!player.Record(26452), "Repeated reward must not duplicate a persisted row");
    check(player.CanTake(26451), "One daily must not block a different quest");
    for (std::uint32_t quest = 100000; quest < 101100; ++quest)
        check(player.Record(quest), "MoP must not impose a 25-quest or legacy-array cap");
    check(player.Completed().size() == 1101, "All distinct daily completions must be persisted");

    std::vector<std::uint32_t> saved(player.Completed().begin(), player.Completed().end());
    DailyQuestStatus relog;
    for (std::uint32_t quest : saved)
        check(relog.Load(quest, 2000, 1000), "Current-reset rows must survive relog or restart");
    check(!relog.CanTake(26452), "Reloaded completion must still reject the same daily");
    check(relog.Completed() == player.Completed(), "Saving and loading must preserve every completion");
    relog.Reset();
    check(relog.CanTake(26452) && relog.Completed().empty(), "Daily reset must reopen the quest and clear rows");
    check(!relog.Load(26452, 1999, 2000), "A stale offline row must not leak across the reset boundary");
    check(relog.CanTake(26452), "An offline character with stale rows may take the daily again");
    check(relog.Load(26452, 2000, 2000), "Completion exactly at reset belongs to the new period");
    check(!relog.CanTake(26452), "A completion at the boundary must remain locked");
    check(!relog.Record(0), "Invalid quest IDs must not enter persistent completion data");

    DailyQuestStatus anotherCharacter;
    check(anotherCharacter.CanTake(26452), "Lockouts must remain character-specific");
    player.Reset();
    check(player.CanTake(26452), "An online character must reopen after the world reset");
    return failures ? 1 : 0;
}
