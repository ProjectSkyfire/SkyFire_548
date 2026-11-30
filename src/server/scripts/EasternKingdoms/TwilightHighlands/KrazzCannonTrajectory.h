/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_KRAZZ_CANNON_TRAJECTORY_H
#define SKYFIRE_KRAZZ_CANNON_TRAJECTORY_H

#include <algorithm>
#include <cmath>

namespace Krazzworks
{
    struct ShotPoint { float x, y, z; };

    // Use the submitted trajectory, rather than the stationary cannon's spawn facing.
    inline bool IsWithinShot(ShotPoint source, ShotPoint destination, float elevation,
        float range, ShotPoint target, float radius, float& forwardDistance)
    {
        float dx = destination.x - source.x, dy = destination.y - source.y;
        float length = std::sqrt(dx * dx + dy * dy);
        if (!std::isfinite(length) || length < 0.01f || !std::isfinite(elevation) ||
            !std::isfinite(range) || range <= 0 || !std::isfinite(radius) || radius < 0) return false;
        float ux = dx / length, uy = dy / length;
        float tx = target.x - source.x, ty = target.y - source.y;
        forwardDistance = tx * ux + ty * uy;
        if (!std::isfinite(forwardDistance) || forwardDistance < 0 || forwardDistance > std::min(length, range)) return false;
        float slope = std::tan(elevation);
        float curve = (destination.z - source.z - length * slope) / (length * length);
        if (curve > -0.0001f) curve = 0; // Same arc convention as native missile collision.
        float height = source.z + forwardDistance * (curve * forwardDistance + slope);
        float sideways = tx * uy - ty * ux, vertical = target.z - height;
        return std::isfinite(height) && sideways * sideways + vertical * vertical <= radius * radius;
    }
}

#endif
