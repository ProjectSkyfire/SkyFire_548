/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information.
 * Rescue actors, dialogue and movement are from the user's build 18019 capture.
 */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "CreatureTextMgr.h"
#include "WorldSession.h"
#include "Chat.h"
#include "fus_pond_route.h"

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
        me->SetReactState(REACT_PASSIVE);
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
