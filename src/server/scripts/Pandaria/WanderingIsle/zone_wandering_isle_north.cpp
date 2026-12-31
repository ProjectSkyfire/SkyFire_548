/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Chat.h"
#include "CreatureTextMgr.h"
#include "GossipDef.h"
#include "MapManager.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "PandarenFactionChoice.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SmartAI.h"
#include "Spell.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "zone_wandering_isle.h"
#include "zone_wandering_isle_north.h"
#include <algorithm>
#include <map>
#include <set>
#include <unordered_map>

// FusPond
namespace WanderingIsleNorth
{
namespace FusPond
{
namespace FusPond
{
struct Move { uint32 at, duration; Position const* points; uint32 count; };
static Position const Route0[] = {
    { 1411.8186000f, 3536.3884000f, 87.3765100f },
    { 1410.8186000f, 3538.1384000f, 87.8765100f },
    { 1408.5686000f, 3541.1384000f, 88.3765100f },
    { 1407.8186000f, 3542.1384000f, 88.3765100f },
    { 1405.3186000f, 3543.6384000f, 89.1265100f },
    { 1402.8186000f, 3545.1384000f, 89.8765100f },
    { 1400.3186000f, 3546.6384000f, 90.6265100f },
    { 1398.4653000f, 3547.4905000f, 90.6059500f },
};
static Position const Route1[] = {
    { 1388.8984000f, 3557.3310000f, 90.3414000f },
    { 1383.1484000f, 3563.0810000f, 91.0914000f },
    { 1380.3984000f, 3565.8310000f, 91.5914000f },
    { 1379.3317000f, 3566.6719000f, 91.5768500f },
};
static Position const Route2[] = {
    { 1383.0322000f, 3563.3080000f, 91.0938400f },
    { 1380.2822000f, 3566.0580000f, 91.5938400f },
    { 1379.5322000f, 3566.8080000f, 91.8438400f },
    { 1375.6250000f, 3574.5635000f, 92.2086900f },
};
static Position const Route3[] = {
    { 1380.1489000f, 3566.0796000f, 91.6716160f },
    { 1379.3989000f, 3566.8296000f, 91.6716160f },
    { 1375.8989000f, 3574.5796000f, 92.4216160f },
    { 1375.1489000f, 3582.5796000f, 91.6716160f },
    { 1374.8541000f, 3583.0981000f, 91.4369600f },
};
static Position const Route4[] = {
    { 1366.9358000f, 3583.0073000f, 90.9852600f },
    { 1363.9358000f, 3583.0073000f, 90.7352600f },
    { 1360.1858000f, 3583.0073000f, 89.9852600f },
    { 1352.1858000f, 3583.0073000f, 90.4852600f },
    { 1350.0173000f, 3582.9167000f, 90.5335600f },
};
static Position const Route5[] = {
    { 1359.9475000f, 3582.9760000f, 89.9778200f },
    { 1352.1975000f, 3582.9760000f, 90.4778200f },
    { 1350.1975000f, 3582.9760000f, 90.9778200f },
    { 1347.6975000f, 3581.2260000f, 91.2278200f },
    { 1344.4475000f, 3579.2260000f, 91.9778200f },
    { 1343.7067000f, 3578.4410000f, 91.9803400f },
};
static Position const Route6[] = {
    { 1351.9587000f, 3582.9038000f, 90.5853700f },
    { 1349.9587000f, 3582.9038000f, 90.8353700f },
    { 1347.4587000f, 3581.1538000f, 91.3353700f },
    { 1344.4587000f, 3578.9038000f, 92.0853700f },
    { 1343.9587000f, 3578.4038000f, 92.0853700f },
    { 1337.2087000f, 3571.1538000f, 92.8353700f },
    { 1335.0365000f, 3568.8394000f, 92.8226240f },
};
static Position const Route7[] = {
    { 1343.6330000f, 3578.3380000f, 92.2874450f },
    { 1336.8830000f, 3571.0880000f, 93.0374450f },
    { 1335.3830000f, 3568.8380000f, 93.2874450f },
    { 1333.1330000f, 3565.8380000f, 93.7874450f },
    { 1331.3830000f, 3563.3380000f, 94.5374450f },
    { 1330.3830000f, 3561.5880000f, 95.0374450f },
    { 1327.9791000f, 3558.3213000f, 95.6596700f },
};
static Position const Route8[] = {
    { 1334.9409000f, 3568.9263000f, 93.1291500f },
    { 1332.6909000f, 3565.4263000f, 93.8791500f },
    { 1331.1909000f, 3562.9263000f, 94.6291500f },
    { 1329.9409000f, 3561.4263000f, 95.3791500f },
    { 1328.1909000f, 3558.4263000f, 95.8791500f },
    { 1326.9409000f, 3554.6763000f, 96.6291500f },
    { 1325.9409000f, 3551.9263000f, 97.1291500f },
    { 1324.9409000f, 3549.1763000f, 97.8791500f },
    { 1323.6909000f, 3545.4263000f, 98.3791500f },
    { 1323.0416000f, 3544.1243000f, 98.5008540f },
};
static Position const Route9[] = {
    { 1325.7258000f, 3551.7947000f, 97.5647660f },
    { 1324.7258000f, 3548.7947000f, 98.0647660f },
    { 1323.4758000f, 3545.0447000f, 98.5647660f },
    { 1322.9758000f, 3544.2947000f, 98.5647660f },
    { 1320.4758000f, 3541.5447000f, 99.3147660f },
    { 1316.2258000f, 3537.2947000f, 100.0647660f },
    { 1315.5851000f, 3536.4097000f, 100.0030500f },
};
static Position const Route10[] = {
    { 1320.1504000f, 3541.2048000f, 99.2667400f },
    { 1316.1504000f, 3536.9548000f, 100.0167400f },
    { 1315.6504000f, 3536.4548000f, 100.2667400f },
    { 1306.4879000f, 3529.5730000f, 99.6068200f },
};
static Position const Route11[] = {
    { 1316.1382000f, 3536.9300000f, 100.0802200f },
    { 1315.6382000f, 3536.4300000f, 100.0802200f },
    { 1306.6382000f, 3529.9300000f, 99.8302200f },
    { 1300.1382000f, 3527.4300000f, 99.3302200f },
    { 1298.5435000f, 3526.7578000f, 98.8404160f },
};
static Position const Route12[] = {
    { 1297.0173000f, 3522.3604000f, 99.7509400f },
    { 1296.2673000f, 3520.3604000f, 100.2509400f },
    { 1295.4913000f, 3518.4626000f, 100.6614600f },
};
static Position const Route13[] = {
    { 1296.0623000f, 3520.2886000f, 100.2733460f },
    { 1295.5623000f, 3518.7886000f, 100.7733460f },
    { 1291.6233000f, 3517.3620000f, 100.2542340f },
};
static Position const Route14[] = {
    { 1291.6104000f, 3517.5806000f, 100.4177800f },
    { 1290.1104000f, 3518.3306000f, 99.6677800f },
    { 1288.0798000f, 3518.9402000f, 98.7636300f },
};
static Position const Route15[] = {
    { 1289.7219000f, 3518.3877000f, 99.6225400f },
    { 1288.2219000f, 3519.1377000f, 98.8725400f },
    { 1287.4719000f, 3520.6377000f, 98.3725400f },
    { 1286.5591000f, 3522.0842000f, 97.7643660f },
};
static Move const ReturnMoves[] = {
    { 12157, 2687, Route0, sizeof(Route0)/sizeof(Position) },
    { 16977, 3404, Route1, sizeof(Route1)/sizeof(Position) },
    { 19380, 2097, Route2, sizeof(Route2)/sizeof(Position) },
    { 20176, 2369, Route3, sizeof(Route3)/sizeof(Position) },
    { 25012, 3133, Route4, sizeof(Route4)/sizeof(Position) },
    { 26618, 2521, Route5, sizeof(Route5)/sizeof(Position) },
    { 27414, 3346, Route6, sizeof(Route6)/sizeof(Position) },
    { 29036, 3337, Route7, sizeof(Route7)/sizeof(Position) },
    { 30643, 3690, Route8, sizeof(Route8)/sizeof(Position) },
    { 32968, 2644, Route9, sizeof(Route9)/sizeof(Position) },
    { 34652, 2464, Route10, sizeof(Route10)/sizeof(Position) },
    { 35448, 2692, Route11, sizeof(Route11)/sizeof(Position) },
    { 40284, 3629, Route12, sizeof(Route12)/sizeof(Position) },
    { 42686, 2843, Route13, sizeof(Route13)/sizeof(Position) },
    { 44293, 2927, Route14, sizeof(Route14)/sizeof(Position) },
    { 45900, 2780, Route15, sizeof(Route15)/sizeof(Position) },
};
}

namespace FusPond
{
constexpr uint32 Quest = 29419;
constexpr uint32 ReturningEntry = 56503;

bool Eligible(Player const* player)
{
    return player && player->IsAlive() && player->GetMapId() == 860 &&
        player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
}

Creature* ReturningMin(Player const* player)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->IsInWorld() && actor->GetEntry() == ReturningEntry)
            return actor;
    return nullptr;
}

void SayTo(Creature* actor, Player* player, uint8 group, ChatMsg type)
{
    if (!player) return;
    std::string text = sCreatureTextMgr->GetLocalizedChatString(actor->GetEntry(), group, 0,
        player->GetSession()->GetSessionDbLocaleIndex());
    if (text.empty()) return;
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, type, Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
}

// The static scamps remain available to other players and for supply looting.
// A rescue uses five short-lived personal flee actors instead of moving the
// shared spawns away from another player's objective.
struct ScampAI : ScriptedAI
{
    explicit ScampAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner = 0;
    uint32 age = 0;
    bool secondYell = false;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        if (Player* player = summoner->ToPlayer())
        {
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->UpdateObjectVisibility();
        }
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        if (owner) return owner == player->GetGUID();
        if (me->GetExactDist2d(1413.6719f, 3533.7864f) > 15.0f) return true;
        Creature* returning = ReturningMin(player);
        return !returning || returning->AI()->GetData(1) >= 8000;
    }
    void SetGUID(uint64 guid, int32 id) OVERRIDE
    {
        if (id == 1)
            if (Creature* min = ObjectAccessor::GetCreature(*me, guid))
                me->GetMotionMaster()->MoveFleeing(min, 7000);
    }
    void SetData(uint32 id, uint32 value) OVERRIDE
    {
        if (id != 1) return;
        if (value == 0) SayTo(me, ObjectAccessor::GetPlayer(*me, owner), 0, ChatMsg::CHAT_MSG_MONSTER_YELL);
        if (value == 1) secondYell = true;
    }
    void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
    {
        if (owner || (attacker && attacker->GetEntry() == 54785 && me->GetHealthPct() <= 90.0f)) damage = 0;
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!owner) { if (UpdateVictim()) DoMeleeAttackIfReady(); return; }
        age += diff;
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!player || !player->IsAlive() || age >= 8000) { me->DespawnOrUnsummon(); return; }
        if (secondYell && age >= 2600)
        {
            secondYell = false;
            SayTo(me, player, 1, ChatMsg::CHAT_MSG_MONSTER_YELL);
        }
    }
};

struct ThreatenedMinAI : ScriptedAI
{
    explicit ThreatenedMinAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 visibilityTimer = 500;
    void Reset() OVERRIDE
    {
        // The core only dispatches proximity callbacks to aggressive creatures.
        // His friendly faction and immunity flags still prevent an actual fight.
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, 512); // Captured threatened pose.
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        return player->GetQuestStatus(Quest) != QUEST_STATUS_COMPLETE && !player->GetQuestRewardStatus(Quest);
    }
    void Rescue(Player* player)
    {
        if (!Eligible(player) || ReturningMin(player) || !me->IsWithinDistInMap(player, 20.0f) ||
            !player->CanSeeOrDetect(me) || !me->IsWithinLOSInMap(player)) return;
        Creature* returning = player->SummonCreature(ReturningEntry, me->GetHomePosition(),
            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 65000);
        if (!returning) return;
        // These five placements are the actual surrounding actors in the sniff.
        static Position const scamps[] = {
            {1407.9653f,3534.25f,86.927f}, {1411.1754f,3538.356f,87.535f},
            {1407.6458f,3539.0044f,88.014f}, {1416.5382f,3536.7727f,86.184f},
            {1413.6788f,3540.3655f,87.303f}
        };
        uint32 index = 0;
        for (Position const& pos : scamps)
            if (Creature* scamp = player->SummonCreature(54130, pos,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 8000))
            {
                scamp->AI()->SetGUID(me->GetGUID(), 1);
                scamp->AI()->SetData(1, index++);
            }
        player->KilledMonsterCredit(54855);
        me->UpdateObjectVisibility();
        std::list<Creature*> nearby;
        GetCreatureListWithEntryInGrid(nearby, me, 54130, 16.0f);
        for (Creature* scamp : nearby) scamp->UpdateObjectVisibility();
    }
    void SetGUID(uint64 guid, int32 id) OVERRIDE
    {
        if (id == 1) Rescue(ObjectAccessor::GetPlayer(*me, guid));
    }
    void MoveInLineOfSight(Unit* unit) OVERRIDE
    {
        Player* player = unit->ToPlayer();
        if (Eligible(player) && me->IsWithinDistInMap(player, 15.0f)) Rescue(player);
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (visibilityTimer > diff) { visibilityTimer -= diff; return; }
        visibilityTimer = 500; me->UpdateObjectVisibility();
    }
};

struct ReturningMinAI : ScriptedAI
{
    explicit ReturningMinAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner = 0;
    uint32 age = 0, nextMove = 0, nextLine = 0;
    bool fled = false;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        owner = summoner->GetGUID(); me->SetReactState(REACT_PASSIVE);
        me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, 0);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->UpdateObjectVisibility();
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner == player->GetGUID(); }
    uint32 GetData(uint32 id) const OVERRIDE { return id == 1 ? age : 0; }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        age += diff;
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!player || !player->IsAlive() || (player->GetQuestStatus(Quest) == QUEST_STATUS_NONE &&
            !player->GetQuestRewardStatus(Quest))) { me->DespawnOrUnsummon(); return; }
        if (!fled && age >= 8000)
        {
            fled = true;
            std::list<Creature*> scamps; GetCreatureListWithEntryInGrid(scamps, me, 54130, 30.0f);
            for (Creature* scamp : scamps) scamp->UpdateObjectVisibility();
        }
        static uint32 const lineTimes[] = {4232,9068,15059,22703,38365};
        while (nextLine < 5 && age >= lineTimes[nextLine])
        {
            SayTo(me, player, nextLine, nextLine == 2 || nextLine == 3 ?
                ChatMsg::CHAT_MSG_MONSTER_YELL : ChatMsg::CHAT_MSG_MONSTER_SAY);
            ++nextLine;
        }
        while (nextMove < sizeof(ReturnMoves)/sizeof(Move) && age >= ReturnMoves[nextMove].at)
        {
            Move const& captured = ReturnMoves[nextMove++];
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ());
            float length = 0.0f;
            Position previous = *me;
            for (uint32 i = 0; i < captured.count; ++i)
            {
                Position const& point = captured.points[i];
                length += previous.GetExactDist(&point); previous = point;
                path.emplace_back(point.GetPositionX(),point.GetPositionY(),point.GetPositionZ());
            }
            Movement::MoveSplineInit movement(me);
            movement.MovebyPath(path); movement.SetUncompressed(); movement.SetWalk(false);
            movement.SetVelocity(std::max(0.5f,length * 1000.0f / captured.duration));
            movement.Launch();
        }
        if (age >= 50315) me->DespawnOrUnsummon();
    }
};

struct CartMinAI : ScriptedAI
{
    explicit CartMinAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 timer = 500;
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        return (player->GetQuestStatus(Quest) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(Quest)) &&
            !ReturningMin(player);
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (timer > diff) { timer -= diff; return; } timer = 500; me->UpdateObjectVisibility();
    }
};

class SceneActor : public CreatureScript
{
public:
    explicit SceneActor(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        switch (creature->GetEntry())
        {
            case 54130: return new ScampAI(creature);
            case 54855: return new ThreatenedMinAI(creature);
            case ReturningEntry: return new ReturningMinAI(creature);
            case 54785: return new CartMinAI(creature);
            default: return nullptr;
        }
    }
};

class RescueTrigger : public AreaTriggerScript
{
public:
    RescueTrigger() : AreaTriggerScript("at_fus_pond_rescue") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const*) OVERRIDE
    {
        if (Eligible(player))
            if (Creature* min = player->FindNearestCreature(54855, 20.0f, true))
                min->AI()->SetGUID(player->GetGUID(), 1);
        return true;
    }
};
}

void AddSC_fus_pond_rescue()
{
    new FusPond::SceneActor("mob_attacker_dimwind");
    new FusPond::SceneActor("mob_min_dimwind");
    new FusPond::SceneActor("npc_fus_pond_min_return");
    new FusPond::SceneActor("npc_fus_pond_min_cart");
    new FusPond::RescueTrigger();
}
}
}

// Tushui
namespace WanderingIsleNorth
{
namespace Tushui
{
namespace Tushui { using namespace ::Tushui; }
namespace Tushui {
struct Route { unsigned time; unsigned duration; bool jump; std::initializer_list<G3D::Vector3> points; };
static Route const ApproachRoutes[] = {
    {4025, 1513, true, {{1206.3091f,3507.4636f,86.07356f}, {1196.72f,3492.85f,90.9836f}}},
    {5631, 1932, true, {{1196.72f,3492.85f,90.9836f}, {1192.29f,3478.69f,108.788f}}},
    {7644, 1650, true, {{1192.29f,3478.69f,108.788f}, {1197.99f,3460.63f,103.04f}}},
    {9656, 2248, false, {{1197.99f,3460.63f,103.04f}, {1185.6707f,3451.0269f,102.92496f}, {1179.9207f,3446.5269f,102.92496f}, {1178.4207f,3446.0269f,103.17496f}, {1176.3514f,3444.9238f,103.309906f}}},
    {10452, 3755, false, {{1190.4071f,3454.71f,102.727356f}, {1185.4285f,3450.69f,102.849976f}, {1179.6785f,3446.44f,102.849976f}, {1178.1785f,3445.94f,103.099976f}, {1176.4285f,3445.19f,103.849976f}, {1172.1785f,3443.94f,104.349976f}, {1166.4285f,3442.19f,105.099976f}, {1164.4285f,3441.69f,105.099976f}, {1162.6785f,3441.19f,105.099976f}, {1156.9285f,3439.44f,105.099976f}, {1154.1785f,3438.69f,105.099976f}, {1149.9497f,3437.1702f,104.972595f}}},
};
static Route const SpiritRoutes[] = {
    {12137, 3251, false, {{1130.4567f,3435.9297f,105.57252f}, {1129.4445f,3433.7993f,105.734985f}, {1128.6945f,3432.5493f,105.984985f}, {1127.4445f,3429.5493f,105.984985f}, {1126.9323f,3428.6692f,105.897446f}}},
    {22199, 3971, false, {{1126.9323f,3428.6692f,105.897446f}, {1129.1301f,3432.8423f,106.178535f}, {1129.3801f,3433.8423f,105.678535f}, {1131.1301f,3436.8423f,105.678535f}, {1131.3281f,3437.5156f,105.459625f}}},
    {44335, 3732, false, {{1131.3281f,3437.5156f,105.459625f}, {1131.6085f,3433.361f,105.743515f}, {1131.8585f,3431.111f,105.743515f}, {1131.8585f,3428.861f,105.743515f}, {1131.8889f,3428.2065f,105.52741f}}},
    {46738, 2552, false, {{1131.69f,3431.5093f,105.525955f}, {1131.8589f,3430.7559f,105.708855f}, {1131.8589f,3428.7559f,105.708855f}, {1131.8589f,3428.5059f,105.708855f}, {1131.3589f,3427.5059f,105.958855f}, {1130.5278f,3425.5027f,105.891754f}}},
    {78063, 3148, false, {{1130.5278f,3425.5027f,105.891754f}, {1130.1511f,3428.6523f,105.96353f}, {1130.1511f,3429.9023f,105.71353f}, {1129.7743f,3433.302f,105.53531f}}},
    {79623, 2708, false, {{1130.1458f,3429.457f,105.69361f}, {1130.3516f,3430.022f,105.83949f}, {1130.1016f,3433.272f,105.58949f}, {1130.5573f,3436.087f,105.48537f}}},
    {90558, 5662, false, {{1130.5573f,3436.087f,105.48537f}, {1133.606f,3436.0889f,105.72898f}, {1135.106f,3436.0889f,105.72898f}, {1138.106f,3436.0889f,105.72898f}, {1139.606f,3436.0889f,105.72898f}, {1142.356f,3436.0889f,105.47898f}, {1144.106f,3436.0889f,105.22898f}, {1144.6545f,3436.091f,104.972595f}}},
};
struct Wave { unsigned time; Position first; Position second; };
static Wave const Waves[] = {
    {2121, {1180.1442f,3448.6729f,102.73778f}, {1184.158f,3448.5808f,102.51019f}},
    {14149, {1184.158f,3448.5808f,102.51019f}, {1186.4254f,3446.265f,102.49233f}},
    {25007, {1185.1163f,3451.2935f,102.59666f}, {1181.6615f,3451.1711f,102.93854f}},
    {37097, {1181.6615f,3451.1711f,102.93854f}, {1181.8802f,3446.1953f,102.49818f}},
    {49156, {1182.191f,3444.3958f,102.49239f}, {1184.158f,3448.5808f,102.51019f}},
    {59951, {1181.8923f,3437.5764f,102.69106f}, {1180.1442f,3448.6729f,102.73778f}},
    {72057, {1186.4254f,3446.265f,102.49233f}, {1186.4254f,3446.265f,102.49233f}},
    {82930, {1185.1163f,3451.2935f,102.59666f}, {1184.158f,3448.5808f,102.51019f}},
};
struct AmbientSpawn { unsigned time; Position position; unsigned defender; };
static AmbientSpawn const AmbientSpawns[] = {
    {0, {1187.0625f,3439.9993f,102.69114f}, 1},
    {0, {1185.7726f,3448.7395f,102.51423f}, 0},
    {6926, {1185.7726f,3448.7395f,102.51423f}, 0},
    {28657, {1187.0625f,3439.9993f,102.69114f}, 1},
    {68469, {1186.154f,3439.5698f,102.46828f}, 1},
    {79311, {1185.8607f,3439.4312f,102.4039f}, 1},
};
}

namespace Tushui
{
constexpr uint32 QuestId = 29414;
constexpr uint32 Phase = 838;
constexpr uint32 Cave = 5848;
constexpr uint32 Bar = 116421;
Position const MeditationPosition = {1135.151f, 3432.941f, 105.615105f, 3.554861f};

bool Active(Player const* player)
{
    return player && player->IsAlive() && player->GetMapId() == 860 &&
        player->GetQuestStatus(QuestId) == QUEST_STATUS_INCOMPLETE;
}

bool InCave(Player const* player)
{
    return player && player->GetMapId() == 860 && player->GetAreaId() == Cave;
}

bool Finished(Player const* player)
{
    return player->GetQuestStatus(QuestId) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(QuestId);
}

bool TurnInAvailable(Player const* player)
{
    return KeepTurnInDetection(player->GetMapId() == 860, Finished(player),
        player->GetQuestStatus(29522) != QUEST_STATUS_NONE);
}

void SayTo(Creature* actor, Player* player, uint8 group, ChatMsg type, uint32 sound = 0)
{
    if (!actor || !player) return;
    std::string text = sCreatureTextMgr->GetLocalizedChatString(actor->GetEntry(), group, 0,
        player->GetSession()->GetSessionDbLocaleIndex());
    if (text.empty()) return;
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, type, Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
    if (sound) actor->PlayDirectSound(sound, player);
}

void Move(Creature* actor, Route const& route)
{
    Movement::PointsArray points(route.points);
    // Launch replaces the first point with the current position. Retain all
    // intermediate points and interrupt/replan at the captured times.
    points.front() = G3D::Vector3(actor->GetPositionX(), actor->GetPositionY(), actor->GetPositionZ());
    float length = 0.0f;
    for (size_t i = 1; i < points.size(); ++i) length += (points[i] - points[i - 1]).length();
    Movement::MoveSplineInit init(actor);
    init.MovebyPath(points);
    init.SetUncompressed();
    init.SetWalk(false);
    init.SetVelocity(route.jump ? 12.0f : std::max(0.1f, length * 1000.0f / route.duration));
    if (route.jump) init.SetParabolic(5.0f, 0.0f);
    init.Launch();
}

bool SceneEntry(uint32 entry)
{
    return entry == 59652 || entry == 59642 || entry == 54856 || entry == 59637 || entry == 61801 || entry == 59649;
}

void Cleanup(Player* player, bool includeGuide = true)
{
    // Despawning changes the player's summon list; traverse a snapshot.
    std::vector<TempSummon*> actors;
    bool resetPower = player->HasAura(Bar);
    for (TempSummon* actor : player->GetSummons())
        if (actor && SceneEntry(actor->GetEntry()) && (includeGuide || actor->GetEntry() != 59652))
        {
            actors.push_back(actor);
            resetPower |= actor->GetEntry() == 59642;
        }
    for (TempSummon* actor : actors) actor->DespawnOrUnsummon();
    if (player->GetMapId() != 860 && !resetPower && !player->IsPhased(Phase) && actors.empty()) return;
    player->RemoveAurasDueToSpell(Bar);
    player->RemoveAurasDueToSpell(102445);
    player->RemoveAurasDueToSpell(128598);
    if (!TurnInAvailable(player))
        player->RemoveAurasDueToSpell(102396);
    if (resetPower) player->SetPower(POWER_ALTERNATE_POWER, 0);
}

void SyncPhase(Player* player)
{
    bool attack = Active(player) && InCave(player);
    bool changed = player->SetPhased(Phase, false, attack);
    if (attack) changed |= player->SetPhased(169, false, false);
    else if (changed || (player->GetMapId() == 860 && player->GetPhases().empty()))
        changed |= player->SetPhased(169, false, true);
    if (changed)
    {
        player->GetSession()->SendSetPhaseShift(player->GetPhases(), player->GetTerrainSwaps(), player->GetWorldMapSwaps());
        player->UpdateObjectVisibility();
    }
}

struct PersonalAI : ScriptedAI
{
    explicit PersonalAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner = 0;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        if (Player* player = summoner->ToPlayer())
        {
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetPhased(Phase, false, true);
            me->SetPhased(169, false, true); // Li Fei's brief fade follows completion.
            me->UpdateObjectVisibility();
        }
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
    uint64 GetGUID(int32) const OVERRIDE { return owner; }
};

struct GuideAI : PersonalAI
{
    explicit GuideAI(Creature* creature) : PersonalAI(creature) { }
    uint32 age = 0;
    size_t route = 0;
    bool spoken = false;
    void UpdateAI(uint32 diff) OVERRIDE
    {
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!Active(player) || age >= 18000) { me->DespawnOrUnsummon(); return; }
        age += diff;
        if (!spoken && age >= 905)
        {
            spoken = true;
            SayTo(me, player, 0, ChatMsg::CHAT_MSG_MONSTER_SAY, 27397);
        }
        while (route < sizeof(ApproachRoutes) / sizeof(Route) && age >= ApproachRoutes[route].time)
            Move(me, ApproachRoutes[route++]);
    }
};

struct TroublemakerAI : PersonalAI
{
    explicit TroublemakerAI(Creature* creature) : PersonalAI(creature) { }
    uint64 opponent = 0;
    void SetGUID(uint64 guid, int32 id) OVERRIDE
    {
        if (id != 1) return;
        opponent = guid;
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = ObjectAccessor::GetUnit(*me, opponent)) AttackStart(target);
    }
    bool CanAIAttack(Unit const* who) const OVERRIDE
    {
        if (!who) return false;
        uint64 controller = who->GetCharmerOrOwnerGUID();
        // Both personal defenders can help each other; their AI ownership is
        // independent of Unit ownership/faction and the original target pair.
        if (Creature const* defender = who->ToCreature())
            if (defender->GetEntry() == 59649 && defender->IsAIEnabled && defender->AI()->GetGUID() == owner)
                controller = owner;
        return CanDamageTroublemaker(owner, opponent, who->GetGUID(), controller);
    }
    void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
    {
        if (!attacker || !CanAIAttack(attacker)) damage = 0;
    }
    void UpdateAI(uint32) OVERRIDE
    {
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!Active(player) || !InCave(player)) { me->DespawnOrUnsummon(); return; }
        if (UpdateVictim()) DoMeleeAttackIfReady();
    }
};

struct MonkAI : PersonalAI
{
    explicit MonkAI(Creature* creature) : PersonalAI(creature) { }
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        PersonalAI::IsSummonedBy(summoner);
        if (!owner) return;
        me->SetReactState(REACT_DEFENSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, 0);
        SetCombatMovement(true);
    }
    bool CanAIAttack(Unit const* target) const OVERRIDE
    {
        Creature const* enemy = target ? target->ToCreature() : nullptr;
        return owner && enemy && enemy->GetEntry() == 61801 && enemy->IsAIEnabled && enemy->AI()->GetGUID() == owner;
    }
    void AttackStart(Unit* target) OVERRIDE
    {
        if (!CanAIAttack(target)) return;
        me->SetReactState(REACT_DEFENSIVE);
        if (me->GetVictim() != target) me->AddThreat(target, 1.0f);
        target->SetInCombatWith(me);
        ScriptedAI::AttackStart(target);
    }
    void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
    {
        if (!CanAIAttack(attacker)) { damage = 0; return; }
        // The background defenders hold the entrance throughout the scene.
        // They do not replace the sixteen attackers assigned to the player.
        if (damage >= me->GetHealth()) damage = me->GetHealth() ? me->GetHealth() - 1 : 0;
    }
    void UpdateAI(uint32) OVERRIDE
    {
        if (!owner) return;
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!Active(player) || !InCave(player)) { me->DespawnOrUnsummon(); return; }
        if (!me->GetVictim() || !me->GetVictim()->IsAlive())
        {
            std::list<Creature*> enemies;
            me->GetCreatureListWithEntryInGrid(enemies, 61801, 55.0f);
            for (Creature* enemy : enemies)
                if (enemy->IsAlive() && CanAIAttack(enemy)) { AttackStart(enemy); break; }
        }
        if (UpdateVictim()) DoMeleeAttackIfReady();
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return !owner || owner == player->GetGUID(); }
};

struct MeditationAI : PersonalAI
{
    explicit MeditationAI(Creature* creature) : PersonalAI(creature) { }
    Meditation clock;
    uint32 outroAge = 0;
    uint64 spirit = 0;
    uint64 monks[2] = {};
    std::vector<uint64> children;
    size_t wave = 0, route = 0, line = 0, ambient = 0;
    bool intro = false, summoned = false, completed = false, faded = false, outro = false;

    Creature* Summon(Player* player, uint32 entry, Position const& pos)
    {
        Creature* actor = player->SummonCreature(entry, pos, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 100000);
        if (actor) children.push_back(actor->GetGUID());
        return actor;
    }
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        PersonalAI::IsSummonedBy(summoner);
        if (!owner) return; // The persistent placement is only a scene anchor.
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
        me->SetStandState(UNIT_STAND_STATE_SIT);
        Player* player = summoner->ToPlayer();
        player->CastSpell(player, Bar, true);
        player->SetMaxPower(POWER_ALTERNATE_POWER, 90);
        player->SetPower(POWER_ALTERNATE_POWER, 0);
        static Position const positions[] = {{1139.731f,3437.199f,105.46117f,0.053302f}, {1141.776f,3431.434f,105.55848f,0.496668f}};
        for (uint8 i = 0; i < 2; ++i)
            if (Creature* monk = Summon(player, 59649, positions[i])) monks[i] = monk->GetGUID();
    }
    uint32 GetData(uint32) const OVERRIDE { return completed ? 1 : 0; }
    void RemoveChildren(bool all)
    {
        for (uint64 guid : children)
            if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                if (all || actor->GetEntry() != 54856) actor->DespawnOrUnsummon();
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!owner) return;
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!player || !player->IsAlive() || !InCave(player) ||
            (completed ? !Finished(player) : !Active(player)))
        { RemoveChildren(true); me->DespawnOrUnsummon(); return; }

        if (completed) outroAge += diff;
        Meditation::Result result = completed ? Meditation::Result::Running : clock.Advance(diff, true);
        uint32 age = clock.Elapsed() + outroAge;
        if (!completed) player->SetPower(POWER_ALTERNATE_POWER, std::min(90u, (age + 500) / 1000));
        if (!intro && age >= 8393)
        {
            intro = true;
            SayTo(me, player, 0, ChatMsg::CHAT_MSG_MONSTER_SAY, 27398);
        }
        if (!summoned && age >= 8533)
        {
            summoned = true;
            player->CastSpell(1130.4567f, 3435.9297f, 105.57252f, 102445, true);
            for (TempSummon* actor : player->GetSummons())
                if (actor && actor->GetEntry() == 54856 && actor->IsInWorld())
                { spirit = actor->GetGUID(); children.push_back(spirit); break; }
        }
        Creature* ghost = ObjectAccessor::GetCreature(*me, spirit);
        if (ghost)
        {
            if (!ghost->HasAura(22650)) ghost->CastSpell(ghost, 22650, true);
            while (route < sizeof(SpiritRoutes) / sizeof(Route) && age >= SpiritRoutes[route].time)
                Move(ghost, SpiritRoutes[route++]);
            static uint32 const times[] = {33992, 44444, 56488, 67767, 78125, 84630};
            while (line < sizeof(times) / sizeof(uint32) && age >= times[line])
            {
                ghost->SetFacingToObject(player);
                SayTo(ghost, player, uint8(line++), ChatMsg::CHAT_MSG_MONSTER_EMOTE);
            }
            if (!faded && age >= 90652)
            {
                faded = true;
                SayTo(ghost, player, 6, ChatMsg::CHAT_MSG_MONSTER_EMOTE);
                ghost->DespawnOrUnsummon(1000);
            }
        }
        if (!completed)
        {
            while (wave < sizeof(Waves) / sizeof(Wave) && age >= Waves[wave].time)
            {
                for (Position const* pos : {&Waves[wave].first, &Waves[wave].second})
                    if (Creature* enemy = Summon(player, 59637, *pos)) enemy->AI()->SetGUID(owner, 1);
                ++wave;
            }
            while (ambient < sizeof(AmbientSpawns) / sizeof(AmbientSpawn) && age >= AmbientSpawns[ambient].time)
            {
                AmbientSpawn const& spawn = AmbientSpawns[ambient++];
                if (Creature* monk = ObjectAccessor::GetCreature(*me, monks[spawn.defender]))
                    if (Creature* next = Summon(player, 61801, spawn.position))
                    {
                        next->AI()->SetGUID(monk->GetGUID(), 1);
                        monk->AI()->AttackStart(next);
                    }
            }
        }
        if (result == Meditation::Result::Completed)
        {
            completed = true;
            RemoveChildren(false);
            me->SetVisible(false); // The normal standing cave copy takes over.
            player->KilledMonsterCredit(54856, 0);
            player->RemoveAurasDueToSpell(Bar);
            player->SetPower(POWER_ALTERNATE_POWER, 0);
            player->CastSpell(player, 128598, true);
            player->CastSpell(player, 102396, true);
            SyncPhase(player);
        }
        if (completed && !outro && age >= 92664)
        {
            outro = true;
            if (Creature* aysa = me->FindNearestCreature(54567, 8.0f, true))
                SayTo(aysa, player, 1, ChatMsg::CHAT_MSG_MONSTER_SAY, 27399);
        }
        if (completed && age >= 95000)
        {
            RemoveChildren(true);
            player->RemoveAurasDueToSpell(102445);
            me->DespawnOrUnsummon();
        }
    }
};

struct StationaryAI : ScriptedAI
{
    explicit StationaryAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 timer = 500;
    void Reset() OVERRIDE { me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, 0); }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        if (me->GetEntry() == 54608) return TurnInAvailable(player);
        if (me->GetHomePosition().GetExactDist2d(1135.158f,3432.9878f) < 5.0f)
            return Finished(player);
        return !Finished(player) && player->GetQuestStatus(QuestId) != QUEST_STATUS_INCOMPLETE;
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (timer > diff) { timer -= diff; return; }
        timer = 500;
        me->UpdateObjectVisibility();
    }
};

class Questgiver : public CreatureScript
{
public:
    Questgiver() : CreatureScript("npc_aysa_cloudsinger") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new StationaryAI(creature); }
    bool OnQuestAccept(Player* player, Creature*, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() != QuestId) return false;
        Cleanup(player);
        Position const start = {1206.3091f,3507.4636f,86.07356f,6.197825f};
        player->SummonCreature(59652, start, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000);
        player->UpdateObjectVisibility();
        return true;
    }
};

template<class AI> class ActorScript : public CreatureScript
{
public:
    explicit ActorScript(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class MeditationPlayers : public PlayerScript
{
public:
    MeditationPlayers() : PlayerScript("player_tushui_meditation") { }
    std::unordered_map<uint64, uint32> timers;
    void Sync(Player* player)
    {
        bool active = Active(player) && InCave(player);
        bool finishing = false;
        bool running = false;
        for (TempSummon* actor : player->GetSummons())
            if (actor && actor->IsInWorld() && actor->GetEntry() == 59642)
            { running = true; finishing = actor->AI()->GetData(1) != 0; break; }
        if (!active && !(finishing && Finished(player) && InCave(player) && player->IsAlive()))
            Cleanup(player, !Active(player));
        SyncPhase(player);
        if (active && !running)
            player->SummonCreature(59642, MeditationPosition, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 100000);
        // Master has legacy invisibility aura 85096 on his persistent spawn.
        // Retain/reapply its detection after scene cleanup and after relogging.
        if (TurnInAvailable(player) && !player->HasAura(102396))
            player->CastSpell(player, 102396, true);
    }
    void OnLogin(Player* player, bool) OVERRIDE { Cleanup(player); Sync(player); }
    void OnLogout(Player* player) OVERRIDE
    {
        Cleanup(player);
        if (player->GetMapId() == 860) player->RemoveAurasDueToSpell(102396);
        timers.erase(player->GetGUID());
    }
    void OnMapChanged(Player* player) OVERRIDE
    {
        if (player->GetMapId() != 860 && timers.erase(player->GetGUID()))
            player->RemoveAurasDueToSpell(102396);
        Sync(player);
    }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { Sync(player); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QuestId || quest->GetQuestId() == 29522) Sync(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == QuestId || quest->GetQuestId() == 29522) Sync(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860 && !player->IsPhased(Phase) && !player->HasAura(Bar)) return;
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 250;
        // Quest abandonment has no PlayerScript hook in this core. Poll the
        // authoritative status so cleanup works without moving or relogging.
        Sync(player);
    }
};
}

void AddSC_tushui_meditation()
{
    using namespace Tushui;
    new Questgiver();
    new ActorScript<GuideAI>("npc_tushui_aysa_guide");
    new ActorScript<MeditationAI>("npc_aysa_meditation");
    new ActorScript<PersonalAI>("npc_li_fei");
    new ActorScript<TroublemakerAI>("npc_tushui_troublemaker");
    new ActorScript<MonkAI>("npc_tushui_cave_monk");
    new ActorScript<StationaryAI>("npc_tushui_master_shang_xi");
    new MeditationPlayers();
}
}
}

// HuoArrival
namespace WanderingIsleNorth
{
namespace HuoArrival
{
namespace
{
constexpr uint32 QuestId = 29423;
constexpr uint32 FollowerEntry = 54958;
constexpr uint32 SummonSpell = 128700;
constexpr uint32 BlessingSpell = 102630;

Creature* OwnCompanion(Player* player, uint32 entry)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->GetEntry() == entry && actor->IsInWorld() && actor->IsAlive())
            return actor;
    return nullptr;
}

void SummonCompanions(Player* player)
{
    if (!OwnCompanion(player, 61126))
        if (Creature* aysa = player->SummonCreature(61126, 968.2688f, 3602.207f, 196.6442f, 0.0f,
            TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 120000))
            aysa->GetMotionMaster()->MovePoint(0, 966.3715f, 3602.764f, 196.47968f);
    if (!OwnCompanion(player, 61127))
        if (Creature* ji = player->SummonCreature(61127, 971.5566f, 3607.8015f, 195.71495f, 0.0f,
            TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 120000))
            ji->GetMotionMaster()->MovePoint(0, 966.1493f, 3607.0894f, 196.51373f);
}

void SayTo(Creature* actor, Player* player, char const* line, uint32 sound)
{
    std::string text(line);
    for (size_t at = text.find("$n"); at != std::string::npos; at = text.find("$n", at))
        text.replace(at, 2, player->GetName());
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY,
        Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
    actor->PlayDirectSound(sound, player);
}

bool TryArrival(Player* player)
{
    if (!player->IsInWorld() || player->GetMapId() != 860 || !player->IsAlive() ||
        player->GetQuestStatus(QuestId) != QUEST_STATUS_INCOMPLETE)
        return false;

    // Search the owner's summon list, including followers outside the local
    // grid search radius. Another player's Huo must never satisfy this quest.
    bool hasOwnFollower = false;
    TempSummon* follower = nullptr;
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry() == FollowerEntry && summon->IsInWorld() && summon->IsAlive())
        {
            hasOwnFollower = true;
            if (player->InSamePhase(summon) && player->IsWithinDistInMap(summon, 15.0f))
                follower = summon;
        }

    Creature* master = player->FindNearestCreature(54786, 25.0f, true);
    bool atTemple = player->GetAreaId() == 5820;
    bool masterNearby = master && player->CanSeeOrDetect(master) && player->IsWithinLOSInMap(master);
    auto action = WanderingIsle::HuoArrival(true, true, true, hasOwnFollower,
        follower != nullptr, atTemple, masterNearby);
    if (action == WanderingIsle::HuoArrivalAction::Summon)
    {
        // Summon effects are not replayed when a saved aura is loaded at login.
        // Recast only if this player no longer has the quest follower.
        if (!player->HasAura(BlessingSpell))
            player->CastSpell(player, BlessingSpell, true);
        player->CastSpell(player, SummonSpell, true);
        return false;
    }
    if (action != WanderingIsle::HuoArrivalAction::Arrive)
        return false;

    player->KilledMonsterCredit(61128);
    SayTo(master, player, "Welcome, Huo. The people have missed your warmth.", 27788);
    SummonCompanions(player);
    follower->GetMotionMaster()->MovePoint(0, 955.11584f, 3604.04f, 200.71805f);
    follower->DeleteCharmInfo();
    follower->DespawnOrUnsummon(60000);
    return true;
}

class HuoArrivalTrigger : public AreaTriggerScript
{
public:
    HuoArrivalTrigger() : AreaTriggerScript("at_temple_of_five_dawns") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const*) OVERRIDE { return TryArrival(player); }
};

class HuoTempleCompanion : public CreatureScript
{
    struct CompanionAI : ScriptedAI
    {
        explicit CompanionAI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon = me->ToTempSummon();
            return summon && summon->GetSummonerGUID() == player->GetGUID();
        }
        void UpdateAI(uint32) OVERRIDE
        {
            TempSummon* summon = me->ToTempSummon();
            Player* owner = summon ? ObjectAccessor::GetPlayer(*me, summon->GetSummonerGUID()) : nullptr;
            if (!owner || owner->GetMapId() != 860 ||
                (owner->GetQuestStatus(QuestId) == QUEST_STATUS_NONE && !owner->GetQuestRewardStatus(QuestId)))
                me->DespawnOrUnsummon();
        }
    };
public:
    HuoTempleCompanion() : CreatureScript("npc_huo_temple_companion") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new CompanionAI(creature); }
};

class HuoTempleController : public CreatureScript
{
    struct ControllerAI : ScriptedAI
    {
        uint64 ownerGuid = 0, masterGuid = 0;
        WanderingIsle::HuoTempleSceneClock clock;
        explicit ControllerAI(Creature* creature) : ScriptedAI(creature) { }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player) { me->DespawnOrUnsummon(); return; }
            for (TempSummon* actor : player->GetSummons())
                if (actor && actor != me && actor->GetEntry() == 56550 && actor->IsInWorld())
                { me->DespawnOrUnsummon(); return; }
            ownerGuid = player->GetGUID();
            if (Creature* master = player->FindNearestCreature(54786, 60.0f, true))
                masterGuid = master->GetGUID();
            SummonCompanions(player);
            me->DespawnOrUnsummon(65000);
        }
        void Abort(Player* player)
        {
            if (player)
                for (uint32 entry : {61126u, 61127u})
                    if (Creature* actor = OwnCompanion(player, entry)) actor->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, ownerGuid);
            Creature* master = ObjectAccessor::GetCreature(*me, masterGuid);
            if (!player || !master || !player->GetQuestRewardStatus(QuestId) ||
                !player->IsWithinDistInMap(me, 100.0f))
            { Abort(player); return; }
            clock.Update(diff);
            unsigned cue;
            while (clock.Next(cue))
            {
                switch (cue)
                {
                    case 0:
                        SayTo(master, player, "You have conquered every challenge I put before you, $n. You have found Huo and brought him safely to the temple.", 27789);
                        break;
                    case 1:
                        SayTo(master, player, "There is a much larger problem we face now, my students. Shen-zin Su is in pain. If we do not act, the very land on which we stand could die, and all of us with it.", 27790);
                        break;
                    case 2:
                        SayTo(master, player, "We need to speak to Shen-zin Su and discover how to heal it. And to do that, we need the four elemental spirits returned. Huo was the first.", 27791);
                        break;
                    case 3:
                        SayTo(master, player, "Ji, I'd like you to go to the Dai-Lo Farmstead in search of Wugou, the spirit of earth.", 27792);
                        break;
                    case 4:
                        if (Creature* ji = OwnCompanion(player, 61127))
                        {
                            SayTo(ji, player, "On it!", 27306);
                            ji->GetMotionMaster()->MovePoint(1, 950.7555f, 3588.809f, 196.8154f);
                            ji->DespawnOrUnsummon(16000);
                        }
                        break;
                    case 5:
                        SayTo(master, player, "Aysa, I want you to go to the Singing Pools to find Shu, the spirit of water.", 27793);
                        break;
                    case 6:
                        if (Creature* aysa = OwnCompanion(player, 61126))
                        {
                            SayTo(aysa, player, "Yes master.", 27406);
                            aysa->GetMotionMaster()->MovePoint(2, 943.1327f, 3572.154f, 193.6543f);
                            aysa->DespawnOrUnsummon(18000);
                        }
                        break;
                    case 7:
                        SayTo(master, player, "And $n, you shall be the hand that guides us all. Speak with me for a moment before you join Aysa at the Singing Pools to the east.", 27794);
                        break;
                }
            }
        }
    };
public:
    HuoTempleController() : CreatureScript("npc_huo_temple_turnin_controller") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new ControllerAI(creature); }
};

class HuoArrivalPlayers : public PlayerScript
{
    std::unordered_map<uint64, uint32> timers;
public:
    HuoArrivalPlayers() : PlayerScript("player_huo_temple_arrival") { }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860)
        {
            timers.erase(player->GetGUID());
            return;
        }
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 1000;
        if (player->GetQuestStatus(QuestId) == QUEST_STATUS_NONE)
        {
            std::list<TempSummon*> followers;
            player->GetSummons(followers, FollowerEntry);
            for (TempSummon* follower : followers)
                follower->DespawnOrUnsummon();
            player->RemoveAurasDueToSpell(SummonSpell);
            player->RemoveAurasDueToSpell(BlessingSpell);
            return;
        }
        // Retry when Huo catches up, and when logging in already inside the
        // Temple. Crossing the entrance trigger is no longer the only chance.
        TryArrival(player);
    }
};
}

void AddSC_huo_temple_arrival()
{
    new HuoArrivalTrigger();
    new HuoArrivalPlayers();
    new HuoTempleCompanion();
    new HuoTempleController();
}
}
}

// Temple
namespace WanderingIsleNorth
{
namespace Temple
{
namespace
{
WanderingIsle::TempleProgress Progress(Player const* player)
{
    bool farewell = player->GetQuestRewardStatus(29790) || player->GetQuestStatus(29791) != QUEST_STATUS_NONE ||
        player->GetQuestRewardStatus(29791) || player->GetQuestRewardStatus(29792);
    return {
        player->GetQuestStatus(29423) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29423),
        player->GetQuestStatus(29680) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(29680),
        player->GetQuestRewardStatus(29775),
        player->GetQuestStatus(29787) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(29787),
        farewell, player->GetQuestRewardStatus(29799)
    };
}

class TempleStoryPlayers : public PlayerScript
{
    std::unordered_map<uint64, uint32> timers;
    void Sync(Player* player)
    {
        bool onIsland = player->GetMapId() == 860;
        bool changed = false;
        auto progress = Progress(player);
        // Rescue phases are local to the central room in the capture. The
        // statue stage remains active throughout the island, so remote quest
        // markers resolve the same Master placement as loaded world objects.
        for (uint32 phase : {1323u,1324u,1325u,1326u,1327u,1027u,1028u,1029u,1030u,545u})
            changed |= player->SetPhased(phase, false, WanderingIsle::TemplePhaseActive(
                phase, onIsland, player->GetAreaId() == 5820, progress));
        if (onIsland || changed)
            changed |= player->SetPhased(169, false, true);
        if (changed && player->IsInWorld())
        {
            player->GetSession()->SendSetPhaseShift(player->GetPhases(), player->GetTerrainSwaps(), player->GetWorldMapSwaps());
            player->UpdateObjectVisibility();
        }
    }
public:
    TempleStoryPlayers() : PlayerScript("player_wandering_isle_temple_phases") { }
    void OnLogin(Player* player, bool) OVERRIDE { Sync(player); }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnMapChanged(Player* player) OVERRIDE { Sync(player); }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { Sync(player); }
    void OnQuestAdd(Player* player, Quest const*) OVERRIDE { Sync(player); }
    void OnQuestReward(Player* player, Quest const*, Object*) OVERRIDE { Sync(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 500;
        Sync(player); // Also handles abandonment without waiting for a relog.
    }
};

class TempleElder : public CreatureScript
{
    struct ElderAI : ScriptedAI
    {
        explicit ElderAI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            auto progress = Progress(player);
            return progress.masterFarewell || progress.healed;
        }
    };
public:
    TempleElder() : CreatureScript("npc_temple_elder_shaopai") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new ElderAI(creature); }
};
}

void AddSC_temple_story_phases()
{
    new TempleStoryPlayers();
    new TempleElder();
}
}
}

// FactionChoice
namespace WanderingIsleNorth
{
namespace FactionChoice
{
namespace
{
struct Protection
{
    uint32 ownedFlags;
    bool ownedRoot;
};
std::map<uint64, Protection> protections;

void ReleaseProtection(Player* player)
{
    auto it = protections.find(player->GetGUID());
    if (it == protections.end())
        return;
    player->RemoveFlag(UNIT_FIELD_FLAGS, it->second.ownedFlags);
    if (it->second.ownedRoot)
        player->SetControlled(false, UNIT_STATE_ROOT);
    protections.erase(it);
}

bool Transfer(Player* player)
{
    PandarenFate::Destination const* destination=PandarenFate::ForRace(player->getRace());
    if (!destination || player->GetMapId()!=860 ||
        player->GetQuestStatus(PandarenFate::Quest)!=QUEST_STATUS_COMPLETE) return false;
    WorldLocation location(destination->map,destination->x,destination->y,destination->z,destination->o);
    uint32 zone=0,area=0;
    sMapMgr->GetZoneAndAreaId(zone,area,location.GetMapId(),location.GetPositionX(),location.GetPositionY(),location.GetPositionZ());
    if (!player->TeleportTo(location)) return false;
    player->SetHomebind(location,area);
    player->SaveToDB();
    return true;
}

class FactionMaster : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        struct State
        {
            uint32 elapsed=0;
            unsigned line=0;
            bool departure=false,readyToTravel=false;
            PandarenFate::Departure clock;
        };
        std::map<uint64,State> states;
        uint32 GetData(uint32 id) const OVERRIDE { return id==PandarenFate::ControllerReady ? 1 : 0; }
        void SetGUID(uint64 guid,int32 action) OVERRIDE
        {
            if (action==PandarenFate::BeginIntro) states.emplace(guid,State());
            if (action==PandarenFate::BeginDeparture)
            {
                State& state=states[guid];state=State();state.departure=true;
                if (Player* player=ObjectAccessor::FindPlayer(guid))
                {
                    uint32 flags=UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_PACIFIED;
                    protections.emplace(guid, Protection{flags & ~player->GetUInt32Value(UNIT_FIELD_FLAGS),
                        !player->HasUnitState(UNIT_STATE_ROOT)});
                    player->SetFlag(UNIT_FIELD_FLAGS,flags);
                    player->SetControlled(true,UNIT_STATE_ROOT);
                }
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            for (auto it=states.begin();it!=states.end();)
            {
                Player* player=ObjectAccessor::FindPlayer(it->first);
                if (!player || !player->IsInWorld()) { it=states.erase(it);continue; }
                State& state=it->second;
                if (state.departure)
                {
                    if (player->GetMapId()!=860 || !player->IsAlive())
                    {
                        ReleaseProtection(player);
                        it=states.erase(it);
                        continue;
                    }
                    PandarenFate::DepartureEvent event=state.clock.Advance(diff);
                    if (event==PandarenFate::DepartureEvent::Movie) player->SendMovieStart(116);
                    if (event==PandarenFate::DepartureEvent::Travel) state.readyToTravel=true;
                    if (state.readyToTravel)
                    {
                        ReleaseProtection(player);
                        if (Transfer(player)) { it=states.erase(it);continue; }
                    }
                }
                else if (player->getRace()!=RACE_PANDAREN_NEUTRAL || player->GetMapId()!=860 ||
                    player->GetQuestStatus(PandarenFate::Quest)!=QUEST_STATUS_INCOMPLETE)
                { it=states.erase(it);continue; }
                else if (me->IsWithinDistInMap(player,40))
                {
                    // Original build-18019 lead-in, starting with quest acceptance.
                    static uint32 const times[]={0,9641,20904,28142,35365,45802};
                    static uint32 const actors[]={56013,56013,57721,56013,57720,56013};
                    static char const* const lines[]={
                        "You've all accomplished a great thing in saving Shen-zin Su. You do us all proud.",
                        "It seems your journeys are not done. These new allies of ours come from a broken world that could use our help.",
                        "Master Shang Xi, I would like to accompany the Alliance back to their home.",
                        "What of you, Ji? Will you join the Horde in their journey back?",
                        "Yes... perhaps that is for the best. I like what I've seen of them, and it sounds as though their world could use my help.",
                        "And you, my young student? Where will you go?"};
                    while (state.line<6 && state.elapsed>=times[state.line])
                    {
                        Creature* actor=actors[state.line]==56013 ? me : me->FindNearestCreature(actors[state.line],35,true);
                        if (actor)
                        {
                            WorldPacket packet;
                            ChatHandler::BuildChatPacket(packet,ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,actor,player,lines[state.line]);
                            player->SendDirectMessage(&packet);
                        }
                        ++state.line;
                    }
                    state.elapsed+=diff;
                }
                ++it;
            }
        }
    };
public:
    FactionMaster() : CreatureScript("npc_wandering_isle_faction_master") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnQuestAccept(Player* player,Creature* creature,Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==PandarenFate::Quest) creature->AI()->SetGUID(player->GetGUID(),PandarenFate::BeginIntro);
        return false;
    }
    bool OnGossipHello(Player* player,Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(13726);
        if (creature->IsQuestGiver()) player->PrepareQuestMenu(creature->GetGUID());
        if (PandarenFate::Eligible(player->IsAlive(),player->GetMapId(),player->getRace(),
            player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_INCOMPLETE,0))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I'm ready to decide.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->PlayerTalkClass->SendGossipMenu(19723,creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player,Creature* creature,uint32 sender,uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 &&
            PandarenFate::Eligible(player->IsAlive(),player->GetMapId(),player->getRace(),
                player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_INCOMPLETE,0) &&
            player->IsWithinDistInMap(creature,15) && player->IsWithinLOSInMap(creature) && player->CanSeeOrDetect(creature))
            player->ShowNeutralPlayerFactionSelectUI();
        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }
};

class FactionGuide : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            unsigned race=me->GetEntry()==60566 ? RACE_PANDAREN_ALLIANCE : RACE_PANDAREN_HORDE;
            return player->getRace()==race && (player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_COMPLETE ||
                player->GetQuestRewardStatus(PandarenFate::Quest));
        }
    };
public:
    FactionGuide() : CreatureScript("npc_wandering_isle_faction_guide") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class FactionRecovery : public PlayerScript
{
    std::set<uint64> pending;
public:
    FactionRecovery() : PlayerScript("player_wandering_isle_faction_recovery") { }
    void OnLogin(Player* player,bool) OVERRIDE { pending.insert(player->GetGUID()); }
    void OnLogout(Player* player) OVERRIDE
    {
        ReleaseProtection(player);
        pending.erase(player->GetGUID());
    }
    void OnMapChanged(Player* player) OVERRIDE
    {
        if (player->GetMapId()!=860) ReleaseProtection(player);
    }
    void OnUpdate(Player* player,uint32) OVERRIDE
    {
        if (!pending.count(player->GetGUID()) || !player->IsInWorld()) return;
        if (player->GetMapId()==860 && player->IsAlive())
        {
            if (PandarenFate::ForRace(player->getRace()) && player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_COMPLETE)
            { if (!Transfer(player)) return; }
            else if (player->getRace()==RACE_PANDAREN_NEUTRAL && player->GetQuestStatus(PandarenFate::Quest)==QUEST_STATUS_INCOMPLETE)
            {
                Creature* master=player->FindNearestCreature(56013,30,true);
                if (!master) return;
                master->AI()->SetGUID(player->GetGUID(),PandarenFate::BeginIntro);
            }
        }
        pending.erase(player->GetGUID());
    }
};
}
void AddSC_wandering_isle_faction_choice()
{
    new FactionMaster();new FactionGuide();new FactionRecovery();
}
}
}

// Draft
namespace WanderingIsleNorth
{
namespace Draft
{
const Position tornadoPos1 = { 922.9829f, 3602.6472f, 198.44557f };
const Position tornadoPos2 = { 958.7378f, 3610.3413f, 209.64407f };
const Position tornadoPos3 = { 934.45074f, 3609.4578f, 240.62868f };
const Position tornadoEndPos = { 920.4496f, 3604.7705f, 253.17314f };
class npc_uplift_draft : public CreatureScript
{
public:
    npc_uplift_draft() : CreatureScript("npc_uplift_draft") { }

    struct npc_uplift_draftAI : public CreatureAI
    {
        EventMap events;
        enum upliftDraftEvents
        {
            EVENT_MOVE_POS1 = 1,
            EVENT_MOVE_POS2,
            EVENT_MOVE_POS3,
            EVENT_MOVE_END_POS
        };
        npc_uplift_draftAI(Creature* creature) : CreatureAI(creature)
        {
            events.ScheduleEvent(EVENT_MOVE_POS1, 1000);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            events.Update(diff);

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MOVE_POS1:
                    {
                        me->GetMotionMaster()->MovePoint(0, tornadoPos1);
                        events.ScheduleEvent(EVENT_MOVE_POS2, 1000);
                        break;
                    }
                    case EVENT_MOVE_POS2:
                    {
                        me->GetMotionMaster()->MovePoint(1, tornadoPos2);
                        events.ScheduleEvent(EVENT_MOVE_POS3, 5000);
                        break;
                    }
                    case EVENT_MOVE_POS3:
                    {
                        me->GetMotionMaster()->MovePoint(2, tornadoPos3);
                        events.ScheduleEvent(EVENT_MOVE_END_POS, 5000);
                        break;
                    }
                    case EVENT_MOVE_END_POS:
                    {
                        me->GetMotionMaster()->MovePoint(4, tornadoEndPos);
                        break;
                    }
                }
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_uplift_draftAI(creature);
    }
};

#define MASTER_SHANG_XI_TEXT_7 "You've returned with the spirits of water and earth. You make an old master proud."
#define MASTER_SHANG_XI_TEXT_8 "Wugou and Shu are welcome here. We will care for them well."
#define MASTER_SHANG_XI_TEXT_9 "The only remaining spirit is Dafeng, who hides somewhere across the Dawning Span to the west."



void AddSC_wandering_isle_draft() { new npc_uplift_draft(); }
}
}

// TempleMaster
namespace WanderingIsleNorth
{
namespace TempleMaster
{
class npc_master_shang_xi_temple : public CreatureScript
{
    enum EventsMasterShangXi
    {
        EVENT_MASTER_SHANG_XI_TALK_7 = 1,
        EVENT_MASTER_SHANG_XI_TALK_8,
        EVENT_MASTER_SHANG_XI_TALK_9,
    };
public:
    npc_master_shang_xi_temple() : CreatureScript("npc_master_shang_xi_temple") { }

    bool OnQuestAccept(Player* player, Creature* /*creature*/, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 29776) // Morning Breeze Village
        {
            if (Creature* vehicle = player->SummonCreature(55685, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(), player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000))
            {
                player->EnterVehicle(vehicle);
            }
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (player->GetQuestStatus(29776) != QUEST_STATUS_NONE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I would like to go back on the top of the temple", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->PlayerTalkClass->SendGossipMenu(1, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) OVERRIDE
    {
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            if (Creature* vehicle = player->SummonCreature(55685, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(), player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000))
            {
                player->EnterVehicle(vehicle);
            }
        }

        player->PlayerTalkClass->SendCloseGossip();
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_master_shang_xi_templeAI(creature);
    }

    struct npc_master_shang_xi_templeAI : public CreatureAI
    {
        EventMap events;
        bool started = false;

        npc_master_shang_xi_templeAI(Creature* creature) : CreatureAI(creature) { }

        bool CanBeSeenBy(Player const*) const OVERRIDE
        {
            // Retain old class-phase rows, but use one canonical story
            // placement instead of overlapping copies at the same position.
            uint32 guid = me->GetDBTableGUIDLow();
            return !(me->GetMapId() == 860 && guid >= 134482 && guid <= 134488);
        }

        void Reset() OVERRIDE
        {
            started = false;
        }

        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            Player* const player = who->ToPlayer();
            if (!player || !player->CanSeeOrDetect(me))
                return;

            // The first Huo handoff belongs to the player's summoned 56550
            // controller. Keep this persistent actor's later spirits dialogue.
            if (!player->GetQuestRewardStatus(29775) || started)
                return;
            if (me->GetAreaId() == 5820)
            {
                started = true;
                events.ScheduleEvent(EVENT_MASTER_SHANG_XI_TALK_7, 1000);
            }
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            events.Update(diff);

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MASTER_SHANG_XI_TALK_7:
                    {
                        me->MonsterSay(MASTER_SHANG_XI_TEXT_7, Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_TALK_8, 10000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_TALK_8:
                    {
                        me->MonsterSay(MASTER_SHANG_XI_TEXT_8, Language::LANG_UNIVERSAL, me);
                        events.ScheduleEvent(EVENT_MASTER_SHANG_XI_TALK_9, 10000);
                        break;
                    }
                    case EVENT_MASTER_SHANG_XI_TALK_9:
                    {
                        me->MonsterSay(MASTER_SHANG_XI_TEXT_9, Language::LANG_UNIVERSAL, me);
                        break;
                    }
                }
            }
        }
    };
};
void AddSC_wandering_isle_temple_master() { new npc_master_shang_xi_temple(); }
}
}

// Jaomin
namespace WanderingIsleNorth
{
namespace Jaomin
{
class npc_jaomin_ro : public CreatureScript
{
    public:
        npc_jaomin_ro() : CreatureScript("npc_jaomin_ro") { }

        struct npc_jaomin_roAI : public ScriptedAI
        {
            npc_jaomin_roAI(Creature* creature) : ScriptedAI(creature) { }

            enum eEvents
            {
                EVENT_JAOMIN_JUMP   = 1,
                EVENT_JAOMIN_JUMP_DAMAGE = 2,
                EVENT_FALCON        = 3,
                EVENT_FALCON_VEHICLE = 4,
                EVENT_FALCON_VEHICLE_EXIT = 5,
                EVENT_FALCON_STUN = 6,
                EVENT_FALCON_STOP  =7,
                EVENT_END_OF_COMBAT = 8
            };

            EventMap events;
            bool surrendered = false;
            std::set<uint64> participants;

            void EnterCombat(Unit* /*who*/) OVERRIDE
            {
                events.ScheduleEvent(EVENT_JAOMIN_JUMP, 2000);
            }

            void Reset() OVERRIDE
            {
                events.Reset();
                surrendered = false;
                participants.clear();
                me->RestoreFaction();
                // Relocation only dispatches MoveInLineOfSight to aggressive creatures.
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            }

            void MoveInLineOfSight(Unit*  who) OVERRIDE
            {
                Player* const player = who->ToPlayer();
                if (!player || !player->IsAlive() || player->IsGameMaster() || surrendered ||
                    me->IsInCombat() || me->HasUnitState(UNIT_STATE_EVADE))
                    return;

                if (player->GetQuestStatus(29409) != QUEST_STATUS_INCOMPLETE)
                    return;

                if (me->IsWithinDistInMap(player, 15.0f) && me->IsWithinLOSInMap(player))
                {
                    if (me->getStandState() != UNIT_STAND_STATE_STAND)
                    {
                        Talk(0);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                    }
                    // The idle faction is friendly; explicitly begin the sparring match.
                    me->setFaction(14);
                    AttackStart(player);
                }
            }

            void JustReachedHome() OVERRIDE
            {
                me->SetStandState(UNIT_STAND_STATE_SIT);
            }

            void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
            {
                if (surrendered) { damage = 0; return; }
                if (Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr)
                    if (player->GetQuestStatus(29409) == QUEST_STATUS_INCOMPLETE)
                        participants.insert(player->GetGUID());
                if (!WanderingIsleCombat::ReachesSurrender(me->GetHealth(), me->GetMaxHealth(), damage)) return;
                surrendered = true;
                damage = WanderingIsleCombat::SurrenderDamage(me->GetHealth(), me->GetMaxHealth());
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                for (uint64 guid : participants)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                        if (player->IsAlive() && player->GetQuestStatus(29409) == QUEST_STATUS_INCOMPLETE &&
                            me->IsWithinDistInMap(player, 50.0f))
                            player->RewardPlayerAndGroupAtEvent(me->GetEntry(), me);
                me->ExitVehicle();
                me->InterruptNonMeleeSpells(true);
                me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                Talk(1);
                events.Reset();
                events.ScheduleEvent(EVENT_END_OF_COMBAT, 1000);
            }

            void UpdateAI(uint32 diff) OVERRIDE
            {
                if (!surrendered && !UpdateVictim())
                    return;

                events.Update(diff);

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_JAOMIN_JUMP:
                        {
                            me->CastSpell(me->GetVictim(), 108938);
                            events.ScheduleEvent(EVENT_JAOMIN_JUMP_DAMAGE, 2500);
                            break;
                        }
                        case EVENT_JAOMIN_JUMP_DAMAGE:
                        {
                            me->GetMotionMaster()->MoveJump(me->GetVictim()->GetPositionX(),me->GetVictim()->GetPositionY(),me->GetVictim()->GetPositionZ(), 20.0f, 20.0f);
                            me->CastSpell(me->GetVictim(), 108937);
                            std::list<Player*> playerList;
                            GetPlayerListInGrid(playerList, me, 5.0f);
                            for (auto&& player : playerList)
                            {
                                float horizontalSpeed = 10.0f;
                                float verticalSpeed = 8.0f;
                                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), horizontalSpeed, verticalSpeed);
                            }
                            events.ScheduleEvent(EVENT_FALCON, 10000);
                            break;
                        }
                        case EVENT_FALCON:
                        {

                            me->CastSpell(me, 108955);
                            if (Creature* hawk = me->SummonCreature(57750, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0.0f, TempSummonType::TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 3000))
                            {
                                hawk->SetDisplayId(39796);
                                me->EnterVehicle(hawk, 0);
                            }
                            events.ScheduleEvent(EVENT_FALCON_VEHICLE, 1000);
                            break;
                        }
                        case EVENT_FALCON_VEHICLE:
                        {
                            if (Creature* hawk = me->GetVehicleCreatureBase())
                            {
                                float x, y, z;
                                me->GetClosePoint(x, y, z, me->GetObjectSize() / 3, 20.0f);
                                hawk->GetMotionMaster()->MoveCharge(x,y,z);
                            }
                            events.ScheduleEvent(EVENT_FALCON_VEHICLE_EXIT, 1000);
                            break;
                        }
                        case EVENT_FALCON_VEHICLE_EXIT:
                        {
                            me->ExitVehicle();
                            events.ScheduleEvent(EVENT_FALCON_STUN, 1000);
                            break;
                        }
                        case EVENT_FALCON_STUN:
                        {
                            me->CastSpell(me->GetVictim(), 108971);
                            events.ScheduleEvent(EVENT_FALCON_STOP, 2000);
                            break;
                        }
                        case EVENT_FALCON_STOP:
                        {
                            me->RemoveAurasByType(SPELL_AURA_PERIODIC_TRIGGER_SPELL);
                            events.ScheduleEvent(EVENT_JAOMIN_JUMP, 10000);
                            break;
                        }
                        case EVENT_END_OF_COMBAT:
                        {
                            EnterEvadeMode();
                            break;
                        }
                        default:
                            break;
                    }
                }

                if (!surrendered) DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const OVERRIDE
        {
            return new npc_jaomin_roAI(creature);
        }
};
void AddSC_wandering_isle_jaomin() { new npc_jaomin_ro(); }
}
}

// Training
namespace WanderingIsleNorth
{
namespace Training
{
class npc_master_shang_xi_training : public CreatureScript
{
public:
    npc_master_shang_xi_training() : CreatureScript("npc_master_shang_xi_training") { }

    struct AI : SmartAI
    {
        explicit AI(Creature* creature) : SmartAI(creature)
        {
            if (creature->GetMapId() != 860) return;
            if (creature->GetHomePosition().GetExactDist(1445.49f, 3385.15f, 173.886f) < 3.0f)
                visibilityQuest = 29524; // Indoor Stifled Pride turn-in.
            else if (creature->GetHomePosition().GetExactDist(1379.64f, 3217.03f, 141.721f) < 3.0f)
                visibilityQuest = 29409; // Bridge Disciple's Challenge turn-in.
        }

        uint32 visibilityQuest = 0;
        uint32 visibilityTimer = 500;

        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return !visibilityQuest || player->GetQuestStatus(visibilityQuest) == QUEST_STATUS_COMPLETE ||
                player->GetQuestRewardStatus(visibilityQuest);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            SmartAI::UpdateAI(diff);
            if (!visibilityQuest) return;
            // Completion and abandonment can change visibility while both players
            // stand still. Re-evaluate each viewer without despawning a shared NPC.
            if (visibilityTimer > diff) { visibilityTimer -= diff; return; }
            visibilityTimer = 500;
            me->UpdateObjectVisibility();
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
void AddSC_wandering_isle_training() { new npc_master_shang_xi_training(); }
}
}
