/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_DAILY_QUEST_STATUS_H
#define SKYFIRE_DAILY_QUEST_STATUS_H

#include <cstdint>
#include <set>

// Ordinary daily completions have no corresponding fixed client-field array
// in MoP. Track them on the server independently of dungeon-finder rewards.
class DailyQuestStatus
{
public:
    bool CanTake(std::uint32_t quest) const { return _completed.count(quest) == 0; }
    bool Record(std::uint32_t quest) { return quest && _completed.insert(quest).second; }
    bool Load(std::uint32_t quest, std::uint64_t completedAt, std::uint64_t lastReset)
    {
        return completedAt >= lastReset && Record(quest);
    }
    void Reset() { _completed.clear(); }
    std::set<std::uint32_t> const& Completed() const { return _completed; }

private:
    std::set<std::uint32_t> _completed;
};
#endif
