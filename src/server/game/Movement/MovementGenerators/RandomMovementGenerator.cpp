/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Creature.h"
#include "CreatureGroups.h"
#include "Map.h"
#include "MapManager.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "RandomMovementGenerator.h"
#include "RandomMovementEligibility.h"
#include "WaterWanderBounds.h"
#include "Util.h"

static_assert(Skyfire::Movement::RandomWanderImmobileFlags == (UNIT_FLAG_STUNNED | UNIT_FLAG_DISABLE_POWERS), "Random wander flag mapping changed");
static_assert(Skyfire::Movement::RandomWanderFeignDeathFlag2 == UNIT_FLAG2_FEIGN_DEATH, "Feign-death flag mapping changed");

static bool CanCreatureRandomWander(Creature const* creature)
{
    return Skyfire::Movement::CanRandomWander(creature->IsAlive(),
        creature->getStandState() == UNIT_STAND_STATE_DEAD, creature->HasUnitState(UNIT_STATE_DIED),
        creature->GetUInt32Value(UNIT_FIELD_FLAGS), creature->GetUInt32Value(UNIT_FIELD_FLAGS2));
}

#define RUNNING_CHANCE_RANDOMMV 20                                  //will be "1 / RUNNING_CHANCE_RANDOMMV"

#ifdef MAP_BASED_RAND_GEN
#define rand_norm() creature.rand_norm()
#endif

template<>
void RandomMovementGenerator<Creature>::_setRandomLocation(Creature* creature)
{
    if (!CanCreatureRandomWander(creature)) return;

    float respX, respY, respZ, respO, destX, destY, destZ, travelDistZ;
    creature->GetHomePosition(respX, respY, respZ, respO);
    Map const* map = creature->GetBaseMap();

    // For 2D/3D system selection
    //bool is_land_ok  = creature.CanWalk();                // not used?
    //bool is_water_ok = creature.CanSwim();                // not used?
    bool is_air_ok = creature->CanFly();
    LiquidData homeLiquid;
    bool is_water_ok = creature->CanSwim() && !is_air_ok &&
        (map->getLiquidStatus(respX,respY,respZ,MAP_LIQUID_TYPE_WATER | MAP_LIQUID_TYPE_OCEAN,&homeLiquid) &
            (LIQUID_MAP_WATER_WALK | LIQUID_MAP_IN_WATER | LIQUID_MAP_UNDER_WATER));

    const float angle = float(rand_norm()) * static_cast<float>(M_PI * 2.0f);
    // Avoid near-zero steps: tiny XY deltas make the Z tolerance fail every retry.
    float range = float(rand_norm()) * wander_distance;
    if (wander_distance > 0.0f && range < wander_distance * 0.3f)
        range = wander_distance * 0.3f;

    const float distanceX = range * std::cos(angle);
    const float distanceY = range * std::sin(angle);

    destX = respX + distanceX;
    destY = respY + distanceY;

    // prevent invalid coordinates generation
    Skyfire::NormalizeMapCoord(destX);
    Skyfire::NormalizeMapCoord(destY);

    travelDistZ = distanceX * distanceX + distanceY * distanceY;

    if (is_air_ok)                                          // 3D system above ground and above water (flying mode)
    {
        // Limit height change
        const float distanceZ = float(rand_norm()) * sqrtf(travelDistZ) / 2.0f;
        destZ = respZ + distanceZ;
        float levelZ = map->GetWaterOrGroundLevel(destX, destY, destZ - 2.0f);

        // Problem here, we must fly above the ground and water, not under. Let's try on next tick
        if (levelZ >= destZ)
        {
            i_nextMoveTime.Reset(200);
            return;
        }
    }
    else if (is_water_ok)
    {
        LiquidData liquid;
        ZLiquidStatus status = map->getLiquidStatus(destX,destY,respZ,MAP_LIQUID_TYPE_WATER | MAP_LIQUID_TYPE_OCEAN,&liquid);
        if (status == LIQUID_MAP_NO_WATER || !Skyfire::Movement::WaterWanderHeight(
                respZ,homeLiquid.level,liquid.level,liquid.depth_level,destZ))
        {
            i_nextMoveTime.Reset(200);
            return;
        }
        // Direct splines must stay in water along the way, including around
        // rocks and shores. A wet destination alone is insufficient.
        for (uint32 i = 1; i <= 4; ++i)
        {
            float t = float(i)/4.0f;
            ZLiquidStatus step = map->getLiquidStatus(creature->GetPositionX()+(destX-creature->GetPositionX())*t,
                creature->GetPositionY()+(destY-creature->GetPositionY())*t,
                creature->GetPositionZ()+(destZ-creature->GetPositionZ())*t,
                MAP_LIQUID_TYPE_WATER | MAP_LIQUID_TYPE_OCEAN);
            if (!(step & (LIQUID_MAP_WATER_WALK | LIQUID_MAP_IN_WATER | LIQUID_MAP_UNDER_WATER)))
            {
                i_nextMoveTime.Reset(200);
                return;
            }
        }
    }
    else                                                    // 2D only
    {
        // 10.0 is the max that vmap high can check (MAX_CAN_FALL_DISTANCE)
        travelDistZ = travelDistZ >= 100.0f ? 10.0f : sqrtf(travelDistZ);

        // The fastest way to get an accurate result 90% of the time.
        // Better result can be obtained like 99% accuracy with a ray light, but the cost is too high and the code is too long.
        destZ = map->GetHeight(creature->GetPhaseMask(), destX, destY, respZ + travelDistZ - 2.0f, false);

        if (fabs(destZ - respZ) > travelDistZ)              // Map check
        {
            // Vmap Horizontal or above
            destZ = map->GetHeight(creature->GetPhaseMask(), destX, destY, respZ - 2.0f, true);

            if (fabs(destZ - respZ) > travelDistZ)
            {
                // Vmap Higher
                destZ = map->GetHeight(creature->GetPhaseMask(), destX, destY, respZ + travelDistZ - 2.0f, true);

                // let's forget this bad coords where a z cannot be find and retry at next tick
                if (fabs(destZ - respZ) > travelDistZ)
                {
                    i_nextMoveTime.Reset(200);
                    return;
                }
            }
        }
    }

    if (is_air_ok)
        i_nextMoveTime.Reset(0);
    else
        i_nextMoveTime.Reset(urand(500, 10000));

    creature->AddUnitState(UNIT_STATE_ROAMING_MOVE);

    Movement::MoveSplineInit init(creature);
    // Direct move: pathfinding can reject valid short wander points (Launch then no-ops).
    init.MoveTo(destX, destY, destZ, false);
    init.SetWalk(true);
    init.Launch();

    //Call for creature group update
    if (creature->GetFormation() && creature->GetFormation()->getLeader() == creature)
        creature->GetFormation()->LeaderMoveTo(destX, destY, destZ);
}

template<>
void RandomMovementGenerator<Creature>::DoInitialize(Creature* creature)
{
    if (!CanCreatureRandomWander(creature))
        return;

    if (!wander_distance)
        wander_distance = creature->GetRespawnRadius();

    creature->AddUnitState(UNIT_STATE_ROAMING | UNIT_STATE_ROAMING_MOVE);
    _setRandomLocation(creature);
}

template<>
void RandomMovementGenerator<Creature>::DoReset(Creature* creature)
{
    DoInitialize(creature);
}

template<>
void RandomMovementGenerator<Creature>::DoFinalize(Creature* creature)
{
    creature->ClearUnitState(UNIT_STATE_ROAMING | UNIT_STATE_ROAMING_MOVE);
    creature->SetWalk(false);
}

template<>
bool RandomMovementGenerator<Creature>::DoUpdate(Creature* creature, const uint32 diff)
{
    if (!CanCreatureRandomWander(creature))
    {
        if (!creature->movespline->Finalized()) creature->StopMoving();
        creature->ClearUnitState(UNIT_STATE_ROAMING_MOVE);
        i_nextMoveTime.Reset(0);
        return true;
    }

    if (creature->IsInCombat())
        return true;

    if (creature->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED | UNIT_STATE_DISTRACTED))
    {
        i_nextMoveTime.Reset(0);  // Expire the timer
        creature->ClearUnitState(UNIT_STATE_ROAMING_MOVE);
        return true;
    }

    if (creature->movespline->Finalized())
    {
        i_nextMoveTime.Update(diff);
        if (i_nextMoveTime.Passed())
            _setRandomLocation(creature);
    }
    return true;
}

template<>
bool RandomMovementGenerator<Creature>::GetResetPos(Creature* creature, float& x, float& y, float& z)
{
    float radius;
    creature->GetRespawnPosition(x, y, z, NULL, &radius);

    // use current if in range
    if (creature->IsWithinDist2d(x, y, radius))
        creature->GetPosition(x, y, z);

    return true;
}
