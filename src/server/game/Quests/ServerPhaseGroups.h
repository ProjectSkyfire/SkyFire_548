/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_SERVER_PHASE_GROUPS_H
#define SKYFIRE_SERVER_PHASE_GROUPS_H
#include <cstdint>
#include <set>

namespace Skyfire { namespace Phases {
// Server groups compose existing client cosmetic phases. Unlike the component
// phase IDs, these group IDs are not sent to the client or added to client DBCs.
constexpr std::uint32_t TempleOpeningMasterGroup = 9004700;
constexpr std::uint32_t TempleInnerMasterGroup = 9004701;

inline std::set<std::uint32_t> const* ServerGroup(std::uint32_t group)
{
    static std::set<std::uint32_t> const opening{1323, 1324};
    static std::set<std::uint32_t> const inner{1325, 1326};
    if (group == TempleOpeningMasterGroup) return &opening;
    if (group == TempleInnerMasterGroup) return &inner;
    return nullptr;
}
} }
#endif
