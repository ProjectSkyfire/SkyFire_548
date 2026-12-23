/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/
#ifndef SKYFIRE_QUEST_MARKER_PHASE_H
#define SKYFIRE_QUEST_MARKER_PHASE_H

#include <cstdint>
#include <map>
#include <set>
#include <vector>

namespace Skyfire { namespace QuestMarkers {
using PhaseSet = std::set<std::uint32_t>;

inline bool SharesPhase(PhaseSet const& player, PhaseSet const& spawn, bool gameMaster = false)
{
    // Match WorldObject::IsPhased, including its default phase 169 fallback.
    if (gameMaster || (player.empty() && spawn.empty()) ||
        (player.empty() && spawn.count(169)) || (spawn.empty() && player.count(169)))
        return true;
    for (auto phase : player)
        if (spawn.count(phase)) return true;
    return false;
}

class PhaseView
{
    struct Spawn { float x, y; bool visible; };
    std::map<std::uint32_t, std::vector<Spawn>> _spawns;
    PhaseSet _phases;
    bool _gameMaster;
public:
    explicit PhaseView(PhaseSet const& phases, bool gameMaster = false) : _phases(phases), _gameMaster(gameMaster) { }
    void AddSpawn(std::uint32_t entry, float x, float y, PhaseSet const& phases)
    {
        _spawns[entry].push_back({x, y, SharesPhase(_phases, phases, _gameMaster)});
    }
    bool HasVisibleEntry(std::uint32_t entry) const
    {
        auto found = _spawns.find(entry);
        // Remote and scripted/summoned actors have no known placement in this map context.
        if (found == _spawns.end()) return true;
        for (auto const& spawn : found->second)
            if (spawn.visible) return true;
        return false;
    }
    bool HasVisibleAnchor(std::set<std::uint32_t> const& entries, float x, float y) const
    {
        bool matched = false, visibleElsewhere = false;
        // POI coordinates can be rounded or offset from the actor. Restrict this
        // test to nearby known placements, so distant copies cannot expose a pin.
        float const anchorRangeSquared = 50.0f * 50.0f;
        for (auto entry : entries)
        {
            auto found = _spawns.find(entry);
            if (found == _spawns.end()) return true;
            for (auto const& spawn : found->second)
            {
                if (spawn.visible) visibleElsewhere = true;
                float dx = spawn.x - x, dy = spawn.y - y;
                if (dx * dx + dy * dy > anchorRangeSquared) continue;
                matched = true;
                if (spawn.visible) return true;
            }
        }
        return entries.empty() || (!matched && visibleElsewhere);
    }
};
} }
#endif
