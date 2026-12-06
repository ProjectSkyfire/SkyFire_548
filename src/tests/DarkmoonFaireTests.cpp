/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "darkmoon_faire.h"

#include <cmath>
#include <iostream>

namespace
{
    bool Expect(bool condition, char const* message)
    {
        if (!condition)
            std::cerr << message << '\n';

        return condition;
    }

    bool NearlyEqual(float left, float right, float tolerance = 0.001f)
    {
        return std::fabs(left - right) < tolerance;
    }


    bool TestConcertWindows()
    {
        bool passed = true;
        DarkmoonFaire::ConcertWindow start(3600000);
        passed &= Expect(!start.Crosses(9400, 3609399), "Concert sound must wait for its cue");
        passed &= Expect(start.Crosses(9400, 3609400), "Concert sound must fire at its cue");
        DarkmoonFaire::ConcertWindow played(3609400);
        passed &= Expect(!played.Crosses(9400, 3609500), "Concert cue must not repeat on later updates");
        DarkmoonFaire::ConcertWindow loaded(3750000);
        passed &= Expect(!loaded.Crosses(9400, 3750100), "Loading mid-show must not restart its soundtrack");
        passed &= Expect(loaded.Crosses(158300, 3760000), "Loading mid-show must retain upcoming cues");
        DarkmoonFaire::ConcertWindow end(7199900);
        passed &= Expect(end.Crosses(9400, 7209400), "Concert cues must rearm at the next hour");
        passed &= Expect(!end.Crosses(13000, 7209400), "Hour rollover must retain cue order");
        passed &= Expect(!loaded.Crosses(9400, 3600000), "Clock rollback must not fire past cues");
        passed &= Expect(DarkmoonFaire::GetConcertRevealTime(23625) == 9900 &&
            DarkmoonFaire::GetConcertRevealTime(23619) == 27990, "Stage entrances must retain the existing choreography");
        return passed;
    }

    bool TestMysticMageTravel()
    {
        bool passed = true;
        struct Fare { uint32 level; uint32 copper; };
        Fare const fares[] = {{1,25},{10,25},{11,100},{40,100},{41,500},{55,500},
            {56,2000},{70,2000},{71,3000},{85,3000},{86,5000},{90,5000}};
        for (Fare const& fare : fares)
            passed &= Expect(DarkmoonFaire::GetMysticMageFare(fare.level) == fare.copper, "Mage fare boundary mismatch");
        passed &= Expect(DarkmoonFaire::CanUseMysticMage(true,54334,false,true), "Alliance mage should offer travel");
        passed &= Expect(DarkmoonFaire::CanUseMysticMage(true,55382,true,true), "Horde mage should offer travel");
        passed &= Expect(!DarkmoonFaire::CanUseMysticMage(false,54334,false,true), "Closed event must deny travel");
        passed &= Expect(!DarkmoonFaire::CanUseMysticMage(true,54334,true,true), "Wrong faction must deny travel");
        passed &= Expect(!DarkmoonFaire::CanUseMysticMage(true,55382,false,true), "Wrong faction must deny travel");
        passed &= Expect(!DarkmoonFaire::CanUseMysticMage(true,54334,false,false), "Dead players must not travel");
        passed &= Expect(!DarkmoonFaire::CanUseMysticMage(true,1,false,true), "Other NPCs must not offer travel");
        passed &= Expect(DarkmoonFaire::GetMysticMageMenu(54334)==12992 && DarkmoonFaire::GetMysticMageMenu(55382)==13124 && DarkmoonFaire::GetMysticMageMenu(1)==0, "Mage menus must match faction entries");
        auto const& alliance=DarkmoonFaire::GetMysticMageDestination(false);
        auto const& horde=DarkmoonFaire::GetMysticMageDestination(true);
        passed &= Expect(alliance.MapId==0 && NearlyEqual(alliance.X,-9517.5f) && NearlyEqual(alliance.Z,59.51f), "Alliance mage destination must match the staging spell");
        passed &= Expect(horde.MapId==1 && NearlyEqual(horde.X,-1444.41f) && NearlyEqual(horde.Z,-7.75f), "Horde mage destination must match the staging spell");
        return passed;
    }

    bool TestEventEndTeleportGate()
    {
        bool passed = true;

        passed &= Expect(DarkmoonFaire::IsDarkmoonFaireEventEnd(false, DarkmoonFaire::GameEventId),
            "Darkmoon Faire should identify event 75 stop as its shutdown signal");
        passed &= Expect(!DarkmoonFaire::IsDarkmoonFaireEventEnd(true, DarkmoonFaire::GameEventId),
            "Darkmoon Faire should not identify event 75 start as its shutdown signal");
        passed &= Expect(DarkmoonFaire::ShouldTeleportOffIsland(false, DarkmoonFaire::GameEventId, DarkmoonFaire::IslandMapId),
            "Darkmoon Faire should teleport island players when event 75 stops");
        passed &= Expect(!DarkmoonFaire::ShouldTeleportOffIsland(true, DarkmoonFaire::GameEventId, DarkmoonFaire::IslandMapId),
            "Darkmoon Faire should not teleport island players when event 75 starts");
        passed &= Expect(!DarkmoonFaire::ShouldTeleportOffIsland(false, DarkmoonFaire::GameEventId + 1, DarkmoonFaire::IslandMapId),
            "Darkmoon Faire should ignore other game events");
        passed &= Expect(!DarkmoonFaire::ShouldTeleportOffIsland(false, DarkmoonFaire::GameEventId, 0),
            "Darkmoon Faire should ignore players who are already outside Darkmoon Island");
        passed &= Expect(DarkmoonFaire::ShouldTeleportOffIslandWhenEventInactive(false, DarkmoonFaire::IslandMapId),
            "Darkmoon Faire should teleport island players if they log in after the event ended");
        passed &= Expect(!DarkmoonFaire::ShouldTeleportOffIslandWhenEventInactive(true, DarkmoonFaire::IslandMapId),
            "Darkmoon Faire should allow island players while the event is active");
        passed &= Expect(!DarkmoonFaire::ShouldTeleportOffIslandWhenEventInactive(false, 1),
            "Darkmoon Faire inactive guard should ignore players outside Darkmoon Island");

        return passed;
    }

    bool TestEventEndReturnPositions()
    {
        bool passed = true;

        DarkmoonFaire::EventReturnPosition const& alliance = DarkmoonFaire::GetEventEndReturnPosition(false);
        DarkmoonFaire::EventReturnPosition const& horde = DarkmoonFaire::GetEventEndReturnPosition(true);

        passed &= Expect(alliance.MapId == 0,
            "Alliance players should return to the Elwynn Faire camp");
        passed &= Expect(horde.MapId == 1,
            "Horde players should return to the Mulgore Faire camp");
        passed &= Expect(NearlyEqual(alliance.X, -9547.84f) && NearlyEqual(alliance.Y, 85.0556f) && NearlyEqual(alliance.Z, 60.1021f),
            "Alliance return should land on the Goldshire portal spawn height");
        passed &= Expect(alliance.Z >= 60.0f,
            "Alliance return should be above the Goldshire terrain height");
        passed &= Expect(NearlyEqual(horde.X, -1460.82f) && NearlyEqual(horde.Y, 170.258f) && NearlyEqual(horde.Z, -7.44726f),
            "Horde return should land at the Mulgore portal cluster");

        return passed;
    }
}

int main()
{
    bool passed = true;

    passed &= TestConcertWindows();
    passed &= TestMysticMageTravel();
    passed &= TestEventEndTeleportGate();
    passed &= TestEventEndReturnPositions();

    return passed ? 0 : 1;
}
