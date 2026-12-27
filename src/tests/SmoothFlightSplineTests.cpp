/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Common.h"
#include "DatabaseEnv.h"
#include "MoveSpline.h"
#include "WaypointManager.h"
#include "Creature.h"
#include "MovementPacketBuilder.h"
#include "WorldPacket.h"
#include <cmath>
#include <iostream>

// Process globals normally supplied by worldserver/Main.cpp. No DB is opened.
uint32 realmID = 0;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32, std::string> realmNameStore;

namespace
{
CreatureTemplate const testTemplate={};
class FlightCreature : public Creature
{
public:
    FlightCreature() { Object::_Create(1,55649,HIGHGUID_UNIT);m_creatureInfo=&testTemplate; }
};
bool CheckFlightPacket(bool omitStart)
{
    Movement::MoveSplineInitArgs args;
    args.flags.EnableFlying();args.flags.EnableCatmullRom();args.flags.uncompressedPath=true;
    args.velocity=7.0f;args.durationOverride=44491;args.omitInitialPoint=omitStart;
    args.path={{915.559f,4563.6665f,231.23793f},{934.23956f,4571.0444f,233.65158f},
        {1015.7153f,4604.329f,216.54951f},{1056.4479f,4658.655f,187.73737f},{1081.4185f,4796.375f,157.66225f}};
    Movement::MoveSpline spline;spline.Initialize(args);FlightCreature unit;WorldPacket packet;
    Movement::PacketBuilder::WriteMonsterMove(spline,packet,&unit);
    packet.rpos(28);uint8 guid[8]={};
    packet.ReadBit();guid[0]=packet.ReadBit();if(packet.ReadBits(3)!=0)return false;
    packet.ReadBit();packet.ReadBit();packet.ReadBit();uint32 count=packet.ReadBits(20);
    packet.ReadBit();guid[3]=packet.ReadBit();for(int i=0;i<4;++i)packet.ReadBit();
    guid[7]=packet.ReadBit();guid[4]=packet.ReadBit();packet.ReadBit();guid[5]=packet.ReadBit();
    if(packet.ReadBits(22)!=0)return false;guid[6]=packet.ReadBit();packet.ReadBit();
    for(int i=0;i<10;++i)if(packet.ReadBit())return false;
    guid[2]=packet.ReadBit();guid[1]=packet.ReadBit();packet.ReadByteSeq(guid[1]);
    if(count!=args.path.size()-(omitStart ? 1 : 0))return false;
    for(uint32 i=0;i<count;++i)
    {
        float y=packet.read<float>(),x=packet.read<float>(),z=packet.read<float>();
        G3D::Vector3 const& expected=args.path[i+(omitStart ? 1 : 0)];
        if((G3D::Vector3(x,y,z)-expected).length()>0.001f)return false;
    }
    return spline.Duration()==44491;
}
}

int main()
{
    if(!CheckFlightPacket(false) || !CheckFlightPacket(true))
    { std::cerr<<"Noncyclic flight must preserve the opt-in waypoint count and endpoints\n";return 1; }
    Movement::MoveSplineInitArgs args;
    args.flags.EnableFlying();
    args.flags.EnableCatmullRom();
    args.flags.cyclic = true;
    args.velocity = 8.0f;
    args.durationOverride = 12000;
    for (int i = 0; i < 16; ++i)
    {
        float angle = 2.0f * float(M_PI) * i / 16.0f;
        args.path.push_back(G3D::Vector3(50.0f * std::cos(angle), 30.0f * std::sin(angle), 150.0f));
    }
    Movement::MoveSpline leader;
    leader.Initialize(args);
    G3D::Vector3 offset(12.0f, -8.0f, 2.0f);
    for (auto& point : args.path)
        point += offset;
    Movement::MoveSpline follower;
    follower.Initialize(args);
    if (leader.Duration() != 12000 || follower.Duration() != 12000)
        return 1;
    for (int lap = 0; lap < 100; ++lap)
    {
        for (int tick = 0; tick < 120; ++tick)
        {
            auto previous = leader.ComputePosition();
            leader.updateState(100);
            follower.updateState(100);
            auto current = leader.ComputePosition();
            G3D::Vector3 delta = follower.ComputePosition() - current;
            if (leader.Finalized() || follower.Finalized() || (delta - offset).length() > 0.02f ||
                (current - previous).length() > 5.0f)
            {
                std::cerr << "Cyclic flight discontinuity or formation drift\n";
                return 1;
            }
        }
    }
    auto initial = leader.ComputePosition();
    leader.updateState(12000);
    if ((leader.ComputePosition() - initial).length() > 0.01f || leader.Finalized())
        return 1;

    WaypointData nodes[4] = {};
    WaypointPath path;
    for (int i = 0; i < 4; ++i)
    {
        nodes[i].x = float(i);
        nodes[i].SetMoveFlags(65);
        path.push_back(&nodes[i]);
    }
    if (!IsSmoothCyclicWaypointPath(path) || !nodes[0].run)
        return 1;
    nodes[2].delay = 100;
    if (IsSmoothCyclicWaypointPath(path))
        return 1;
    nodes[2].delay = 0;
    nodes[1].event_id = 42;
    if (IsSmoothCyclicWaypointPath(path))
        return 1;
    nodes[1].event_id = 0;
    nodes[0].SetMoveFlags(1);
    if (IsSmoothCyclicWaypointPath(path) || nodes[0].smoothCyclic || !nodes[0].run)
        return 1;
    nodes[0].SetMoveFlags(2);
    if (nodes[0].smoothCyclic || !nodes[0].run)
        return 1;
    nodes[0].SetMoveFlags(64);
    if (!nodes[0].smoothCyclic || nodes[0].run)
        return 1;
    std::cout << "Smooth cyclic seam, 100-lap formation timing, and explicit opt-in checks passed\n";
    return 0;
}
