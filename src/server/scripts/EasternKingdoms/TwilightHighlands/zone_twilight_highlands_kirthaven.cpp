/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "CombatAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "CreatureTextMgr.h"
#include "PathGenerator.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Map.h"
#include "Group.h"
#include "Chat.h"
#include "SpellScript.h"
#include "SpellMgr.h"
#include <set>

namespace Kirthaven
{
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsAlive() && player->GetTeam() == ALLIANCE && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }
    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        Unit* owner = summon ? summon->GetSummoner() : nullptr;
        for (uint8 depth = 0; owner && depth < 4; ++depth)
        {
            if (Player* player = owner->GetCharmerOrOwnerPlayerOrPlayerItself()) return player;
            TempSummon* parent = owner->ToCreature() ? owner->ToCreature()->ToTempSummon() : nullptr;
            owner = parent ? parent->GetSummoner() : nullptr;
        }
        return nullptr;
    }
    Creature* Owned(Player const* player, uint32 entry)
    {
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && summon->IsAlive() && summon->GetEntry() == entry)
                return summon;
        return nullptr;
    }
    void Tell(Creature* source, uint8 group, Player* player)
    {
        sCreatureTextMgr->SendChat(source, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
    }
    void RecoverKeegan(Player* player)
    {
        if (Active(player, 28378) && player->IsInWorld() && player->GetMapId() == 0 && player->GetAreaId() == 5639 &&
            !player->IsFlying() && !player->GetVehicleBase() && !Owned(player, 48500))
            player->SummonCreature(48500, player->GetPositionX() + 1.0f, player->GetPositionY(), player->GetPositionZ(),
                player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1800000);
    }
    void StartFanny(Player* player, Creature* source)
    {
        if (!Active(player, 28378) || player->IsInCombat() || player->GetVehicleBase() || !source->IsPhased(player) ||
            !source->IsWithinDistInMap(player, 8.0f) || !source->IsWithinLOSInMap(player) || Owned(player, 48499))
            return;
        RecoverKeegan(player);
        player->SummonCreature(48499, source->GetPositionX(), source->GetPositionY(), source->GetPositionZ(), source->GetOrientation(),
            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 60000);
        player->UpdateObjectVisibility();
    }
}

class npc_kirthaven_brower : public CreatureScript
{
public:
    npc_kirthaven_brower() : CreatureScript("npc_kirthaven_brower") { }
    void Question(Player* player, Creature* creature, uint32 stage) const
    {
        static char const* const choices[][3] =
        {
            {"[Romantic:] \"Wise.\"", "[Silly:] \"Pint-Sized.\"", "[Bawdy:] \"Thighs!\""},
            {"[Romantic:] \"Blessed.\"", "[Silly:] \"Arrest.\"", "[Bawdy:] \"...Chest?\""},
            {"[Romantic:] \"Alight.\"", "[Silly:] \"Knifefight.\"", "[Bawdy:] \"Tight!\""}
        };
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(12454 + stage);
        for (uint32 i = 0; i < 3; ++i)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, choices[stage - 1][i], GOSSIP_SENDER_MAIN + stage, GOSSIP_ACTION_INFO_DEF + 1 + i);
        player->SEND_GOSSIP_MENU(17515 + stage, creature->GetGUID());
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PrepareQuestMenu(creature->GetGUID());
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(12451);
        if (Kirthaven::Active(player, 28413))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready, Russell. Let's write a song!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(Kirthaven::Active(player, 28413) ? 17515 : 17513, creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        uint32 menu = player->PlayerTalkClass->GetGossipMenu().GetMenuId();
        if (!Kirthaven::Active(player, 28413) || !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE))
            return true;
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && menu == 12451)
            Question(player, creature, 1);
        else if (sender > GOSSIP_SENDER_MAIN && sender <= GOSSIP_SENDER_MAIN + 3 && action >= GOSSIP_ACTION_INFO_DEF + 1 && action <= GOSSIP_ACTION_INFO_DEF + 3)
        {
            uint32 stage = sender - GOSSIP_SENDER_MAIN;
            if (menu != 12454 + stage)
                return true;
            if (stage < 3)
                Question(player, creature, stage + 1);
            else
            {
                player->CLOSE_GOSSIP_MENU();
                player->KilledMonsterCredit(48712);
            }
        }
        return true;
    }
};

class npc_kirthaven_keegan : public CreatureScript
{
public:
    npc_kirthaven_keegan() : CreatureScript("npc_kirthaven_keegan") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { me->SetReactState(REACT_DEFENSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Kirthaven::Owner(me) == player; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            me->SetOwnerGUID(summoner->GetGUID());
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->GetMotionMaster()->MoveFollow(summoner, 2.0f, 3.0f);
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Player* player = Kirthaven::Owner(me);
            return player && target && Kirthaven::Active(player, 28378) && target->ToCreature() && target->IsHostileTo(player) &&
                target->GetAreaId() == 5639 && target->IsWithinDistInMap(player, 40.0f);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Kirthaven::Owner(me);
            if (!Kirthaven::Active(player, 28378) || player->GetZoneId() != 4922 || !me->IsWithinDistInMap(player, 100.0f))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            if (player->IsFlying())
            {
                if (!me->IsInCombat())
                    me->GetMotionMaster()->MoveIdle();
                return;
            }
            if (!me->GetVictim())
                if (Unit* target = player->getAttackerForHelper())
                    if (CanAIAttack(target))
                        AttackStart(target);
            CombatAI::UpdateAI(diff);
            if (!me->IsInCombat() && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                me->GetMotionMaster()->MoveFollow(player, 2.0f, 3.0f);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kirthaven_fanny : public CreatureScript
{
public:
    npc_kirthaven_fanny() : CreatureScript("npc_kirthaven_fanny") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), step(0), timer(1000), finished(false) { me->SetReactState(REACT_PASSIVE); }
        uint8 step;
        uint32 timer;
        bool finished;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->ToTempSummon())
                return Kirthaven::Owner(me) == player && (Kirthaven::Active(player, 28378) || player->GetQuestStatus(28378) == QUEST_STATUS_COMPLETE);
            return Kirthaven::Active(player, 28378) && !Kirthaven::Owned(player, 48499);
        }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            if (!me->ToTempSummon())
                if (Player* player = who->ToPlayer())
                    Kirthaven::StartFanny(player, me);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon())
                return;
            Player* player = Kirthaven::Owner(me);
            if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 35.0f) ||
                (!Kirthaven::Active(player, 28378) && !finished))
            {
                me->DespawnOrUnsummon(1);
                if (player)
                    player->UpdateObjectVisibility();
                return;
            }
            if (timer > diff) { timer -= diff; return; }
            timer = 4000;
            if (finished)
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            Creature* keegan = Kirthaven::Owned(player, 48500);
            switch (step++)
            {
                case 0: Kirthaven::Tell(me, 0, player); break;
                case 1: if (keegan) Kirthaven::Tell(keegan, 0, player); break;
                case 2: Kirthaven::Tell(me, 1, player); break;
                case 3: if (keegan) Kirthaven::Tell(keegan, 1, player); break;
                case 4: Kirthaven::Tell(me, 2, player); break;
                case 5: if (keegan) Kirthaven::Tell(keegan, 2, player); break;
                case 6:
                    finished = true;
                    player->KilledMonsterCredit(48489);
                    player->UpdateObjectVisibility();
                    break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (!creature->ToTempSummon())
            Kirthaven::StartFanny(player, creature);
        return true;
    }
};

class player_kirthaven_rescue : public PlayerScript
{
public:
    player_kirthaven_rescue() : PlayerScript("player_kirthaven_rescue") { }
    void OnLogin(Player* player, bool /*first*/) OVERRIDE { Kirthaven::RecoverKeegan(player); }
    void OnUpdateZone(Player* player, uint32 /*zone*/, uint32 /*area*/) OVERRIDE { Kirthaven::RecoverKeegan(player); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 28378)
            Kirthaven::RecoverKeegan(player);
    }
    void OnUpdate(Player* player, uint32 /*diff*/) OVERRIDE
    {
        if (player->GetAreaId() == 5639)
            Kirthaven::RecoverKeegan(player);
    }
};

class npc_kirthaven_air_patrol : public CreatureScript
{
public:
    npc_kirthaven_air_patrol() : CreatureScript("npc_kirthaven_air_patrol") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetAnimTier(ANIM_TIER_FLY);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

namespace Kirthaven
{
    bool CaravanQuest(Player const* player)
    {
        return Active(player, 28409) || Active(player, 28864);
    }
}

class npc_kirthaven_caravan : public CreatureScript
{
public:
    npc_kirthaven_caravan() : CreatureScript("npc_kirthaven_caravan") { }
    struct AI : public npc_escortAI
    {
        AI(Creature* creature) : npc_escortAI(creature), summons(me) { }
        SummonList summons;
        std::set<uint64> attackers;
        uint32 lastPoint = 0;
        uint32 firstAmbush = 0;
        uint32 secondAmbush = 0;
        uint32 remaining = 600000;
        bool leaving = false;
        bool finished = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->ToTempSummon())
                return !leaving && Kirthaven::Owner(me) == player;
            return !Kirthaven::Owned(player, 48758);
        }
        void Reset() OVERRIDE
        {
            if (!me->ToTempSummon())
                me->SetReactState(REACT_PASSIVE);
        }
        bool AddSegment(Position const& start, Position const& end)
        {
            PathGenerator path(me);
            path.SetPathLengthLimit(1000.0f);
            path.SetUseStraightPath(true);
            if (!path.CalculatePath(start.GetPositionX(), start.GetPositionY(), start.GetPositionZ(),
                    end.GetPositionX(), end.GetPositionY(), end.GetPositionZ()) ||
                path.GetPathType() != PATHFIND_NORMAL || path.GetPath().size() < 2 ||
                (path.GetActualEndPosition() - G3D::Vector3(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ())).squaredLength() > 16.0f)
                return false;
            for (auto const& point : path.GetPath())
                AddWaypoint(++lastPoint, point.x, point.y, point.z);
            return true;
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Kirthaven::CaravanQuest(player)) { me->DespawnOrUnsummon(1); return; }
            Position start; me->GetPosition(&start);
            Position middle = {-2954.49f, -5618.65f, 171.568f, 0};
            Position end = {-2787.24f, -5322.87f, 173.726f, 0};
            if (!AddSegment(start, middle)) { me->DespawnOrUnsummon(1); return; }
            firstAmbush = std::max<uint32>(2, lastPoint / 2);
            uint32 junction = lastPoint;
            Position bend = {-2879.9998f, -5482.6665f, 171.5290f, 0};
            if (!AddSegment(middle, bend) || !AddSegment(bend, end)) { me->DespawnOrUnsummon(1); return; }
            secondAmbush = junction + std::max<uint32>(1, (lastPoint - junction) / 2);
            me->SetReactState(REACT_DEFENSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            SetDespawnAtEnd(false);
            SetDespawnAtFar(false);
            SetMaxPlayerDistance(100.0f);
            Start(true, false, player->GetGUID());
            for (uint8 i = 0; i < 2; ++i)
                if (Creature* courier = me->SummonCreature(48759, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0,
                    TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                    courier->GetMotionMaster()->MoveFollow(me, 3.0f, i ? 2.5f : -2.5f);
            player->UpdateObjectVisibility();
        }
        void Finish(bool success)
        {
            if (leaving)
                return;
            leaving = true;
            Player* player = Kirthaven::Owner(me);
            if (player && success)
            {
                if (Kirthaven::Active(player, 28409)) player->KilledMonsterCredit(48762);
                else if (Kirthaven::Active(player, 28864)) player->KilledMonsterCredit(48762);
            }
            summons.DespawnAll();
            me->DespawnOrUnsummon(1);
            if (player) player->UpdateObjectVisibility();
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { Finish(false); }
        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            if (summon->GetEntry() == 46310)
            {
                attackers.insert(summon->GetGUID());
                summon->setFaction(14);
                summon->AI()->AttackStart(me);
            }
        }
        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE { attackers.erase(summon->GetGUID()); }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE
        {
            summons.Despawn(summon);
            if (attackers.erase(summon->GetGUID()) && !leaving)
                Finish(false);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!me->ToTempSummon() || !attacker || !attackers.count(attacker->GetGUID()))
                damage = 0;
        }
        void WaypointReached(uint32 point) OVERRIDE
        {
            if (leaving)
                return;
            if (point == firstAmbush || point == secondAmbush)
            {
                SetEscortPaused(true);
                if (Player* player = Kirthaven::Owner(me)) Kirthaven::Tell(me, 0, player);
                for (uint8 i = 0; i < 2; ++i)
                {
                    float x = me->GetPositionX() + (i ? 8.0f : -8.0f);
                    float y = me->GetPositionY() + 6.0f;
                    float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, me->GetPositionZ() + 10.0f, true, 30.0f);
                    if (z <= INVALID_HEIGHT || !me->SummonCreature(46310, x, y, z, 0,
                        TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000))
                    { Finish(false); return; }
                }
            }
            else if (point == lastPoint && attackers.empty())
            {
                finished = true;
                Finish(true);
            }
        }
        void UpdateEscortAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon() || leaving)
                return;
            Player* player = Kirthaven::Owner(me);
            if (!Kirthaven::CaravanQuest(player) || !me->IsWithinDistInMap(player, 100.0f) || remaining <= diff)
            { Finish(false); return; }
            remaining -= diff;
            if (attackers.empty() && HasEscortState(STATE_ESCORT_PAUSED)) SetEscortPaused(false);
            if (UpdateVictim()) DoMeleeAttackIfReady();
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (!creature->ToTempSummon() && Kirthaven::CaravanQuest(player) && !Kirthaven::Owned(player, 48758))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to escort the supplies to Kirthaven.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && !creature->ToTempSummon() &&
            Kirthaven::CaravanQuest(player) && !player->IsInCombat() && !player->GetVehicleBase() && creature->IsPhased(player) &&
            creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) && !Kirthaven::Owned(player, 48758))
            player->SummonCreature(48758, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), creature->GetOrientation(),
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 660000);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kirthaven_caravan_helper : public CreatureScript
{
public:
    npc_kirthaven_caravan_helper() : CreatureScript("npc_kirthaven_caravan_helper") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return me->ToTempSummon() ? Kirthaven::Owner(me) == player : !Kirthaven::Owned(player, 48758);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kirthaven_caravan_raider : public CreatureScript
{
public:
    npc_kirthaven_caravan_raider() : CreatureScript("npc_kirthaven_caravan_raider") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool DailySupport() const
        {
            return me->ToTempSummon() && GUID_ENPART(me->ToTempSummon()->GetSummonerGUID()) == 46885;
        }
        bool Personal() const
        {
            TempSummon* summon = me->ToTempSummon();
            return summon && GUID_ENPART(summon->GetSummonerGUID()) == 48758;
        }
        bool Eligible(Unit const* target) const
        {
            if (DailySupport()) return target && target->GetGUID() == me->ToTempSummon()->GetSummonerGUID();
            if (!Personal()) return true;
            TempSummon* summon = me->ToTempSummon();
            return target && (target->GetGUID() == summon->GetSummonerGUID() ||
                target->GetCharmerOrOwnerPlayerOrPlayerItself() == Kirthaven::Owner(me));
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return DailySupport() ? me->GetOwnerGUID() == player->GetGUID() : !Personal() || Kirthaven::Owner(me) == player; }
        bool CanAIAttack(Unit const* target) const OVERRIDE { return Eligible(target); }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE { if (!Eligible(attacker)) damage = 0; }
        void DamageDealt(Unit* target, uint32& damage, DamageEffectType /*type*/) OVERRIDE { if (!Eligible(target)) damage = 0; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (DailySupport())
            {
                Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
                Creature* boss = ObjectAccessor::GetCreature(*me, me->ToTempSummon()->GetSummonerGUID());
                if (!player || !player->IsAlive() || player->GetQuestStatus(28875) != QUEST_STATUS_INCOMPLETE ||
                    !boss || !boss->IsAlive() || !boss->IsInCombat() || !me->IsWithinDistInMap(player, 100.0f))
                { me->DespawnOrUnsummon(); return; }
            }
            CombatAI::UpdateAI(diff);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kirthaven_wedding : public CreatureScript
{
public:
    npc_kirthaven_wedding() : CreatureScript("npc_kirthaven_wedding") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        uint64 grundy = 0, keegan = 0, fanny = 0, kurdran = 0, bard = 0, boss = 0;
        uint32 stage = 0, timer = 1000, timeout = 600000;
        bool done = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->ToTempSummon()) return !done && Kirthaven::Owner(me) == player;
            return !Kirthaven::Owned(player, 49163);
        }
        Creature* Actor(uint64 guid) { return ObjectAccessor::GetCreature(*me, guid); }
        uint64 Summon(uint32 entry, float x, float y, float z, float orientation = 0)
        {
            float ground = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, z + 5.0f, true, 15.0f);
            if (ground <= INVALID_HEIGHT) return 0;
            if (Creature* actor = me->SummonCreature(entry, x, y, ground, orientation, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                return actor->GetGUID();
            return 0;
        }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE
        {
            summons.Despawn(summon);
            if (!done && summon->GetGUID() == boss && summon->IsAlive()) Cleanup();
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Kirthaven::Active(player, 28655)) { me->DespawnOrUnsummon(1); return; }
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            // The ceremony takes place at Thunderstrike, outside the crowded inn.
            grundy = Summon(49034, -2708.61f, -5363.51f, 180.153f, 2.6f);
            keegan = Summon(49027, -2713.0f, -5360.0f, 180.153f, 5.7f);
            fanny = Summon(49032, -2787.24f, -5322.87f, 173.726f, 5.9516f);
            kurdran = Summon(49026, -2718.0f, -5358.0f, 180.153f, 5.7f);
            bard = Summon(49016, -2723.0f, -5362.0f, 180.153f, 0);
            if (!grundy || !keegan || !fanny || !kurdran || !bard) { Cleanup(); return; }
            if (Creature* bride = Actor(fanny))
            {
                PathGenerator path(bride); path.SetUseStraightPath(true);
                if (!path.CalculatePath(-2714.5f, -5362.0f, 180.153f) || path.GetPathType() != PATHFIND_NORMAL ||
                    path.GetPath().size() < 2 || (path.GetActualEndPosition() - G3D::Vector3(-2714.5f, -5362.0f, 180.153f)).squaredLength() > 16.0f)
                { Cleanup(); return; }
                Movement::MoveSplineInit procession(bride); procession.Path() = path.GetPath(); procession.SetWalk(true); procession.SetVelocity(2.5f); procession.Launch();
            }
            if (Creature* musician = Actor(bard)) musician->CastSpell(musician, 93653, true);
            player->UpdateObjectVisibility();
        }
        void Cleanup()
        {
            if (done) return;
            done = true;
            summons.DespawnAll();
            Player* player = Kirthaven::Owner(me);
            me->DespawnOrUnsummon(1);
            if (player)
            {
                player->RemoveAurasDueToSpell(93715);
                player->UpdateObjectVisibility();
            }
        }
        void Say(uint64 guid, uint8 group)
        {
            if (Player* player = Kirthaven::Owner(me))
                if (Creature* actor = Actor(guid)) Kirthaven::Tell(actor, group, player);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon() || done) return;
            Player* player = Kirthaven::Owner(me);
            if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 180.0f) || timeout <= diff ||
                player->GetQuestStatus(28655) == QUEST_STATUS_NONE || player->GetQuestRewardStatus(28655))
            { Cleanup(); return; }
            timeout -= diff;
            if (player->GetQuestStatus(28655) == QUEST_STATUS_COMPLETE)
            { Cleanup(); return; }
            if (timer > diff) { timer -= diff; return; }
            timer = 5000;
            switch (stage)
            {
                case 0:
                    // Wait for the player to follow the wedding party to the altar.
                    if (player->GetDistance2d(-2708.61f, -5363.51f) > 35.0f) return;
                    if (Creature* bride = Actor(fanny)) { if (!bride->movespline->Finalized()) return; }
                    else { Cleanup(); return; }
                    Say(kurdran, 0); break;
                case 1: Say(kurdran, 1); break;
                case 2: Say(kurdran, 2); break;
                case 3: Say(kurdran, 3); break;
                case 4: Say(kurdran, 4); break;
                case 5: Say(kurdran, 5); break;
                case 6: Say(grundy, 0); timer = 8000; break;
                case 7: Say(grundy, 1); break;
                case 8: Say(grundy, 2); timer = 7000; break;
                case 9: Say(fanny, 0); break;
                case 10: Say(keegan, 3); break;
                case 11: Say(grundy, 3); break;
                case 12: Say(grundy, 4); timer = 2000; break;
                case 13:
                {
                    if (Creature* priest = Actor(grundy)) priest->DespawnOrUnsummon(1);
                    boss = Summon(49234, -2708.61f, -5363.51f, 180.153f, 2.6f);
                    if (Creature* beast = Actor(boss))
                    {
                        Kirthaven::Tell(beast, 1, player);
                        beast->AI()->AttackStart(player);
                    }
                    else { Cleanup(); return; }
                    break;
                }
                default: return;
            }
            ++stage;
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (Kirthaven::Active(player, 28655) && !Kirthaven::Owned(player, 49163))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready. Let's begin the wedding ceremony.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && !creature->ToTempSummon() &&
            Kirthaven::Active(player, 28655) && !player->IsInCombat() && !player->GetVehicleBase() && creature->IsPhased(player) &&
            creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) && !Kirthaven::Owned(player, 49163))
            player->SummonCreature(49163, -2708.61f, -5363.51f, 180.153f, 0, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 660000);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kirthaven_wedding_actor : public CreatureScript
{
public:
    npc_kirthaven_wedding_actor() : CreatureScript("npc_kirthaven_wedding_actor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return me->ToTempSummon() ? Kirthaven::Owner(me) == player : !Kirthaven::Owned(player, 49163);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kirthaven_wedding_enemy : public CreatureScript
{
public:
    npc_kirthaven_wedding_enemy() : CreatureScript("npc_kirthaven_wedding_enemy") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 volley = 5000, crash = 8000, jitters = 14000, adds = 20000;
        bool Eligible(Unit const* unit) const
        {
            Player* owner = Kirthaven::Owner(me);
            return owner && Kirthaven::Active(owner, 28655) && unit && unit->GetCharmerOrOwnerPlayerOrPlayerItself() == owner;
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Kirthaven::Owner(me) == player; }
        bool CanAIAttack(Unit const* unit) const OVERRIDE { return Eligible(unit); }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE { if (!Eligible(attacker)) damage = 0; }
        void DamageDealt(Unit* target, uint32& damage, DamageEffectType /*type*/) OVERRIDE { if (!Eligible(target)) damage = 0; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setFaction(14);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            if (me->GetEntry() == 49234) DoCast(me, 93717, true);
            else me->SetControlled(true, UNIT_STATE_ROOT);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Kirthaven::Owner(me);
            if (!Kirthaven::Active(player, 28655) || !Kirthaven::Owned(player, 49163)) { me->DespawnOrUnsummon(1); return; }
            if (!UpdateVictim()) return;
            if (me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (me->GetEntry() == 49259)
            {
                if (volley <= diff) { DoCastVictim(93708); volley = 6000; } else volley -= diff;
            }
            else
            {
                if (volley <= diff) { DoCastVictim(9081); volley = 9000; } else volley -= diff;
                if (crash <= diff) { DoCastVictim(91977); crash = 12000; } else crash -= diff;
                if (jitters <= diff) { DoCastVictim(91979); jitters = 20000; } else jitters -= diff;
                if (adds <= diff)
                {
                    Creature* controller = me->ToTempSummon() ? me->ToTempSummon()->GetSummoner()->ToCreature() : nullptr;
                    if (controller)
                        if (Creature* tentacle = controller->SummonCreature(49259, player->GetPositionX() + 5.0f, player->GetPositionY(), player->GetPositionZ(), 0,
                            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 25000)) tentacle->AI()->AttackStart(player);
                    adds = 30000;
                }
            }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_kirthaven_wedding_targets : public SpellScriptLoader
{
public:
    spell_kirthaven_wedding_targets() : SpellScriptLoader("spell_kirthaven_wedding_targets") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE
        {
            Creature* caster = GetCaster()->ToCreature();
            Player* owner = caster ? Kirthaven::Owner(caster) : nullptr;
            return owner && Kirthaven::Owned(owner, 49163);
        }
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* caster = GetCaster()->ToCreature();
            Player* owner = caster ? Kirthaven::Owner(caster) : nullptr;
            if (!owner || !Kirthaven::Owned(owner, 49163)) { targets.clear(); return; }
            targets.remove_if([owner](WorldObject* target)
            {
                Unit* unit = target->ToUnit();
                return !unit || unit->GetCharmerOrOwnerPlayerOrPlayerItself() != owner;
            });
        }
        void Register() OVERRIDE
        {
            // Registration also runs during startup, before a live Spell exists.
            SpellInfo const* spell = sSpellMgr->GetSpellInfo(m_scriptSpellId);
            if (!spell) return;
            for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
                for (Targets target : {TARGET_UNIT_SRC_AREA_ENTRY, TARGET_UNIT_SRC_AREA_ENEMY, TARGET_UNIT_DEST_AREA_ENEMY})
                    if (spell->Effects[index].TargetA.GetTarget() == target || spell->Effects[index].TargetB.GetTarget() == target)
                        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, SpellEffIndex(index), target);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_twilight_highlands_kirthaven()
{
    new npc_kirthaven_wedding();
    new npc_kirthaven_wedding_actor();
    new npc_kirthaven_wedding_enemy();
    new spell_kirthaven_wedding_targets();
    new npc_kirthaven_brower();
    new npc_kirthaven_keegan();
    new npc_kirthaven_fanny();
    new player_kirthaven_rescue();
    new npc_kirthaven_air_patrol();
    new npc_kirthaven_caravan();
    new npc_kirthaven_caravan_helper();
    new npc_kirthaven_caravan_raider();
}
