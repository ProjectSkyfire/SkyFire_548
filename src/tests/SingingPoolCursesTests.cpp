/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "zone_wandering_isle_east.h"
#include <iostream>
#define CHECK(c) do { if (!(c)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)
int main()
{
    using namespace WanderingIsle;
    // Real client skunk volume: shallow water applies the curse while the
    // raised rock beside Aysa is above its vertical limit.
    PoolVolume skunk{1004.4f,3237.67f,114.016f,0,77.26f,88.14f,1.8f,5.017f};
    CHECK(skunk.Contains(1004.4f,3237.67f,114.016f));
    CHECK(!skunk.Contains(1027.4f,3227.35f,115.256f));
    CHECK(!skunk.Contains(1004.4f,3237.67f,120.0f));
    CHECK(!skunk.Contains(1500,3500,114.016f));
    // Rotation uses the client's oriented box, not a broad world-axis rectangle.
    PoolVolume box{0,0,0,0,20,4,2,1.57079632679f};
    CHECK(box.Contains(0,9,0));
    CHECK(!box.Contains(9,0,0));
    CHECK(!box.Contains(0,9,2));
    CHECK(PoolSpellFor(6988)==102939 && PoolSpellFor(6989)==102939);
    CHECK(PoolSpellFor(6987)==102938 && PoolSpellFor(7012)==102940);
    CHECK(PoolSpellFor(6991)==102941 && PoolSpellFor(6990)==102942);
    CHECK(PoolSpellFor(6986)==0); // Not an unconditional frog-removal region.
    // Crossing from either wing into the shared middle cannot remove the
    // curse; leaving both volumes or climbing onto Aysa's rock does remove it.
    PoolRegion regions[] = {{skunk,102939},
        {{1041.94f,3230.8f,114.016f,0,66.07f,95.07f,1.8f,5.459f},102939},
        {{968.771f,3329.2f,116.0f,0,108.4f,86.9f,5.0f,5.048f},102938}};
    CHECK(CurseAt(regions,3,970,3240,114.016f)==102939);
    CHECK(CurseAt(regions,3,1027,3230,114.016f)==102939);
    CHECK(CurseAt(regions,3,1065,3210,114.016f)==102939);
    CHECK(CurseAt(regions,3,1027.4f,3227.35f,115.256f)==0);
    CHECK(CurseAt(regions,3,968.771f,3329.2f,116.0f)==102938);
    CHECK(CurseAt(regions,3,1500,3500,114.016f)==0);
    CHECK(CanUsePoolCurse(true,true,false,false));
    CHECK(!CanUsePoolCurse(false,true,false,false));
    CHECK(!CanUsePoolCurse(true,false,false,false));
    CHECK(!CanUsePoolCurse(true,true,true,false));
    CHECK(!CanUsePoolCurse(true,true,false,true));
    std::cout << "Pool geometry, shallow water, raised rocks, overlap and cleanup gates passed\n";
}
