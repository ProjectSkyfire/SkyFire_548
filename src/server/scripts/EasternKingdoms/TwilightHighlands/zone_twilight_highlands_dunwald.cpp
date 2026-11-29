/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "QuestDef.h"
#include "SpellScript.h"
#include "CombatAI.h"
#include "CreatureTextMgr.h"
#include "Group.h"
#include <set>

namespace Dunwald
{
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsAlive() && player->GetTeam() == ALLIANCE &&
            player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }

    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        Unit* unit = summon ? summon->GetSummoner() : nullptr;
        return unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    }

    bool PartyMember(Player const* owner, Player const* viewer)
    {
        return owner && viewer && (owner == viewer || owner->IsInSameGroupWith(viewer));
    }

    Creature* Companion(Player const* player, uint32 entry)
    {
        auto find = [player, entry](Player const* member) -> Creature*
        {
            if (!member || !member->IsInWorld() || member->GetMap() != player->GetMap())
                return nullptr;
            for (TempSummon* summon : member->GetSummons())
                if (summon->IsInWorld() && summon->IsAlive() && summon->GetEntry() == entry &&
                    player->IsWithinDistInMap(summon, 150.0f) && (!summon->IsAIEnabled || !summon->AI()->GetData(1)))
                    return summon;
            return nullptr;
        };
        if (Creature* owned = find(player))
            return owned;
        if (Group const* group = player->GetGroup())
            for (GroupReference const* reference = group->GetFirstMember(); reference; reference = reference->next())
                if (Creature* shared = find(reference->GetSource()))
                    return shared;
        return nullptr;
    }

    void RefreshParty(Player* player)
    {
        if (!player)
            return;
        player->UpdateObjectVisibility();
        if (Group* group = player->GetGroup())
            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
                if (Player* member = reference->GetSource())
                    if (member != player && member->IsInWorld() && member->GetMap() == player->GetMap())
                        member->UpdateObjectVisibility();
    }

    void PrivateTalk(Creature* source, uint8 group, Player* player)
    {
        auto send = [source, group](Player* member)
        {
            if (member && member->IsInWorld() && source->IsWithinDistInMap(member, 100.0f) && source->IsPhased(member))
                sCreatureTextMgr->SendChat(source, group, member, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
        };
        if (Group* party = player->GetGroup())
            for (GroupReference* reference = party->GetFirstMember(); reference; reference = reference->next())
                send(reference->GetSource());
        else
            send(player);
    }
    void EscortCredit(Player* player, Creature* source)
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
                if (Player* member = reference->GetSource())
                    if (Active(member, 27648) && source->IsWithinDistInMap(member, 100.0f) && source->IsPhased(member))
                        member->KilledMonsterCredit(46174);
        }
        else
            player->KilledMonsterCredit(46174);
    }

    void EscortFailure(Player* player, Creature* source)
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
                if (Player* member = reference->GetSource())
                    if (member->GetQuestStatus(27648) == QUEST_STATUS_INCOMPLETE && source->IsWithinDistInMap(member, 120.0f))
                        member->FailQuest(27648);
        }
        else if (player->GetQuestStatus(27648) == QUEST_STATUS_INCOMPLETE)
            player->FailQuest(27648);
    }

    void RecoverDonnelly(Player* player)
    {
        if (!player || !player->IsAlive() || player->GetTeam() != ALLIANCE || player->GetMapId() != 0 || player->GetZoneId() != 4922 ||
            player->GetQuestRewardStatus(27646) || (player->GetQuestStatus(27646) != QUEST_STATUS_INCOMPLETE &&
            player->GetQuestStatus(27646) != QUEST_STATUS_COMPLETE))
            return;
        if (!Companion(player, 46176))
            player->SummonCreature(46176, player->GetPositionX() + 1.0f, player->GetPositionY(), player->GetPositionZ(),
                player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1800000);
        if (player->GetQuestStatus(27646) == QUEST_STATUS_COMPLETE && !Companion(player, 46607))
            player->SummonCreature(46607, player->GetPositionX(), player->GetPositionY() + 1.0f, player->GetPositionZ(),
                player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1800000);
        RefreshParty(player);
    }
}

class player_dunwald_companions : public PlayerScript
{
public:
    player_dunwald_companions() : PlayerScript("player_dunwald_companions") { }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 27646)
            Dunwald::RecoverDonnelly(player);
    }
    void OnLogin(Player* player, bool /*first*/) OVERRIDE { Dunwald::RecoverDonnelly(player); }
    void OnUpdateZone(Player* player, uint32 /*zone*/, uint32 /*area*/) OVERRIDE { Dunwald::RecoverDonnelly(player); }
};

class npc_dunwald_victim : public CreatureScript
{
public:
    npc_dunwald_victim() : CreatureScript("npc_dunwald_victim") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetStandState(UNIT_STAND_STATE_DEAD);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->CLOSE_GOSSIP_MENU();
        if (Dunwald::Active(player, 27642) && creature->IsPhased(player) && creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) &&
            creature->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP))
        {
            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            player->KilledMonsterCredit(46609);
            creature->DespawnOrUnsummon(2000);
        }
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dunwald_donnelly : public CreatureScript
{
public:
    npc_dunwald_donnelly() : CreatureScript("npc_dunwald_donnelly") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        uint32 goodbye = 120000;
        bool leaving = false;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 1 && leaving ? 1 : 0; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->ToTempSummon())
                return !leaving && Dunwald::PartyMember(Dunwald::Owner(me), player);
            Creature* companion = Dunwald::Companion(player, 46176);
            if (!companion)
                return true;
            QuestStatus status = player->GetQuestStatus(27646);
            return status != QUEST_STATUS_INCOMPLETE &&
                (status != QUEST_STATUS_COMPLETE || !companion->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER));
        }
        void Leave(Player* player)
        {
            leaving = true;
            me->DespawnOrUnsummon(1);
            Dunwald::RefreshParty(player);
        }
        void Reset() OVERRIDE { me->SetReactState(REACT_PASSIVE); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player) { me->DespawnOrUnsummon(1); return; }
            me->SetOwnerGUID(player->GetGUID());
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->GetMotionMaster()->MoveFollow(player, me->GetEntry() == 46607 ? 1.5f : 2.0f, me->GetEntry() == 46607 ? 2.0f : 1.0f);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon())
                return;
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = Dunwald::Owner(me);
            if (!player || !player->IsAlive() || player->GetZoneId() != 4922 || !me->IsWithinDistInMap(player, 150.0f) ||
                player->GetQuestStatus(27646) == QUEST_STATUS_NONE || player->GetQuestStatus(27646) == QUEST_STATUS_FAILED ||
                player->GetQuestStatus(27650) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(27650))
            {
                Leave(player);
                return;
            }
            if (me->GetEntry() == 46176 && (player->GetQuestStatus(27646) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(27646)))
                me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            if (!player->IsFlying() && !me->IsWithinDistInMap(player, 30.0f))
                me->NearTeleportTo(player->GetPositionX() + 1.0f, player->GetPositionY(), player->GetPositionZ(), player->GetOrientation());
            if (player->GetQuestRewardStatus(27646))
            {
                if (goodbye <= 1000 || player->FindNearestCreature(46615, 12.0f, true))
                    Leave(player);
                else
                    goodbye -= 1000;
            }
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (creature->ToTempSummon() && !Dunwald::PartyMember(Dunwald::Owner(creature), player))
            return true;
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        player->SendPreparedGossip(creature);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dunwald_ale_helper : public CreatureScript
{
public:
    npc_dunwald_ale_helper() : CreatureScript("npc_dunwald_ale_helper") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        uint32 check = 1000;
        bool leaving = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            Player* owner = Dunwald::Owner(me);
            return !leaving && Dunwald::Active(owner, 27647) && Dunwald::PartyMember(owner, player);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Dunwald::Active(player, 27647)) { me->DespawnOrUnsummon(1); return; }
            me->SetOwnerGUID(player->GetGUID());
            me->SetReactState(REACT_DEFENSIVE);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->GetMotionMaster()->MoveFollow(player, 2.0f, 1.0f);
            for (uint8 i = 0; i < 4; ++i)
                if (Creature* attacker = me->SummonCreature(i < 2 ? 46526 : 46527, me->GetPositionX() + (i % 2 ? 3.0f : -3.0f),
                    me->GetPositionY() + (i < 2 ? 3.0f : -3.0f), me->GetPositionZ(), 0,
                    TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                    attacker->AI()->AttackStart(player);
        }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE { summons.Despawn(summon); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (leaving)
                return;
            Player* player = Dunwald::Owner(me);
            if (check <= diff)
            {
                check = 1000;
                if (!player || !player->IsAlive() || player->GetZoneId() != 4922 || !me->IsWithinDistInMap(player, 120.0f) ||
                    player->GetQuestRewardStatus(27647) || player->GetQuestStatus(27647) != QUEST_STATUS_INCOMPLETE)
                {
                    leaving = true;
                    summons.DespawnAll();
                    me->DespawnOrUnsummon(1);
                    return;
                }
                if (!me->IsInCombat() && player->GetVictim() && me->IsValidAttackTarget(player->GetVictim()))
                    AttackStart(player->GetVictim());
                else if (!me->IsInCombat() && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                    me->GetMotionMaster()->MoveFollow(player, 2.0f, 1.0f);
            }
            else check -= diff;
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class at_dunwald_search : public AreaTriggerScript
{
public:
    at_dunwald_search() : AreaTriggerScript("at_dunwald_search") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) OVERRIDE
    {
        if (trigger->id == 6332)
        {
            if (Dunwald::Active(player, 27647) && !Dunwald::Companion(player, 46553))
                player->SummonCreature(46553, player->GetPositionX() + 1.0f, player->GetPositionY(), player->GetPositionZ(),
                    player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 600000);
            return true;
        }
        uint32 credit = trigger->id == 6334 ? 46599 : trigger->id == 6335 ? 46600 : trigger->id == 6336 ? 46601 : 0;
        if (!credit || !Dunwald::Active(player, 27646) || player->GetReqKillOrCastCurrentCount(27646, credit))
            return true;
        Dunwald::RecoverDonnelly(player);
        player->KilledMonsterCredit(credit);
        if (Creature* donnelly = Dunwald::Companion(player, 46176))
        {
            Dunwald::PrivateTalk(donnelly, player->GetQuestStatus(27646) == QUEST_STATUS_COMPLETE ? 0 : 1, player);
            if (player->GetQuestStatus(27646) == QUEST_STATUS_COMPLETE)
                donnelly->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
        }
        Dunwald::RecoverDonnelly(player);
        return true;
    }
};

class npc_dunwald_cayden : public CreatureScript
{
public:
    npc_dunwald_cayden() : CreatureScript("npc_dunwald_cayden") { }
    struct AI : public npc_escortAI
    {
        AI(Creature* creature) : npc_escortAI(creature), summons(me) { }
        SummonList summons;
        std::set<uint64> wave;
        bool finished = false;
        bool leaving = false;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 1 && leaving ? 1 : 0; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->ToTempSummon())
                return !leaving && Dunwald::PartyMember(Dunwald::Owner(me), player);
            Creature* companion = Dunwald::Companion(player, 46174);
            if (!companion)
                return true;
            QuestStatus status = player->GetQuestStatus(27648);
            return status != QUEST_STATUS_INCOMPLETE &&
                (status != QUEST_STATUS_COMPLETE || !companion->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER));
        }
        uint32 timeout = 600000;
        uint32 goodbye = 120000;
        uint32 strike = 3000;
        void Reset() OVERRIDE
        {
            if (!me->ToTempSummon())
                me->SetReactState(REACT_PASSIVE);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Dunwald::Active(player, 27648)) { me->DespawnOrUnsummon(1); return; }
            Position const path[] =
            {
                {-4772.12f,-4957.18f,159.844f,0}, {-4765.85f,-4951.76f,159.171f,0}, {-4762.28f,-4944.79f,158.703f,0},
                {-4757.18f,-4940.91f,158.423f,0}, {-4754.27f,-4936.05f,158.101f,0}, {-4747.68f,-4931.81f,157.071f,0},
                {-4741.23f,-4927.91f,156.281f,0}, {-4735.61f,-4921.57f,155.864f,0}, {-4730.64f,-4915.53f,155.891f,0},
                {-4725.98f,-4909.84f,156.053f,0}, {-4721.02f,-4905.43f,155.951f,0}, {-4716.02f,-4901.05f,155.906f,0},
                {-4714.07f,-4894.13f,155.793f,0}, {-4711.96f,-4888.09f,156.063f,0}, {-4709.42f,-4883.18f,156.471f,0},
                {-4705.33f,-4877.79f,157.245f,0}, {-4701.56f,-4870.56f,158.531f,0}, {-4696.14f,-4866.56f,159.782f,0},
                {-4690.26f,-4861.78f,160.922f,0}, {-4684.28f,-4857.11f,161.826f,0}, {-4677.49f,-4851.23f,162.458f,0}
            };
            for (uint32 i = 0; i < std::size(path); ++i)
                AddWaypoint(i + 1, path[i].GetPositionX(), path[i].GetPositionY(), path[i].GetPositionZ());
            me->SetOwnerGUID(player->GetGUID());
            me->SetReactState(REACT_DEFENSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            SetDespawnAtEnd(false);
            SetDespawnAtFar(false);
            SetMaxPlayerDistance(120.0f);
            Start(true, false, player->GetGUID());
            Dunwald::PrivateTalk(me, 0, player);
        }
        void Abort()
        {
            if (finished)
                return;
            finished = true;
            leaving = true;
            if (Player* player = Dunwald::Owner(me))
                Dunwald::EscortFailure(player, me);
            summons.DespawnAll();
            me->DespawnOrUnsummon(1);
            Dunwald::RefreshParty(Dunwald::Owner(me));
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { Abort(); }
        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            wave.insert(summon->GetGUID());
            summon->AI()->AttackStart(me);
        }
        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE { wave.erase(summon->GetGUID()); }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE
        {
            summons.Despawn(summon);
            if (wave.erase(summon->GetGUID()) && !finished)
                Abort();
        }
        void WaypointReached(uint32 point) OVERRIDE
        {
            Player* player = Dunwald::Owner(me);
            if (!player || finished)
                return;
            if (point == 4 || point == 9 || point == 14)
            {
                SetEscortPaused(true);
                Dunwald::PrivateTalk(me, point == 4 ? 1 : point == 9 ? 2 : 3, player);
                for (uint8 i = 0; i < 4; ++i)
                {
                    float x = me->GetPositionX() + (i % 2 ? 6.0f : -6.0f);
                    float y = me->GetPositionY() + (i < 2 ? 5.0f : -5.0f);
                    float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, me->GetPositionZ() + 10.0f, true, 30.0f);
                    if (z <= INVALID_HEIGHT || !me->SummonCreature(i < 2 ? 46526 : 46527, x, y, z, 0,
                        TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                    {
                        Abort();
                        return;
                    }
                }
            }
            else if (point == 21 && wave.empty() && Dunwald::Active(player, 27648))
            {
                finished = true;
                Dunwald::EscortCredit(player, me);
                me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
                summons.DespawnAll();
                Dunwald::RefreshParty(player);
            }
        }
        void UpdateEscortAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon())
                return;
            Player* player = Dunwald::Owner(me);
            if (finished)
            {
                if (!player || player->GetQuestStatus(27650) != QUEST_STATUS_NONE || !me->IsWithinDistInMap(player, 120.0f) || goodbye <= diff)
                {
                    leaving = true;
                    me->DespawnOrUnsummon(1);
                    Dunwald::RefreshParty(player);
                }
                else
                    goodbye -= diff;
                return;
            }
            if (!Dunwald::Active(player, 27648) || !me->IsWithinDistInMap(player, 120.0f) || timeout <= diff)
            {
                Abort();
                return;
            }
            timeout -= diff;
            if (wave.empty() && HasEscortState(STATE_ESCORT_PAUSED))
                SetEscortPaused(false);
            if (UpdateVictim())
            {
                if (strike <= diff) { DoCastVictim(93826); strike = 4000; }
                else strike -= diff;
                DoMeleeAttackIfReady();
            }
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (creature->ToTempSummon() && !Dunwald::PartyMember(Dunwald::Owner(creature), player))
            return true;
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (!creature->ToTempSummon() && Dunwald::Active(player, 27648) && !Dunwald::Companion(player, 46174))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready. Let's face the ambush together.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && !creature->ToTempSummon() &&
            Dunwald::Active(player, 27648) && creature->IsPhased(player) && creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) &&
            !Dunwald::Companion(player, 46174))
            player->SummonCreature(46174, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(),
                creature->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 720000);
        Dunwald::RefreshParty(player);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dunwald_ambusher : public CreatureScript
{
public:
    npc_dunwald_ambusher() : CreatureScript("npc_dunwald_ambusher") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool Personal() const
        {
            TempSummon* summon = me->ToTempSummon();
            uint32 entry = summon ? GUID_ENPART(summon->GetSummonerGUID()) : 0;
            return entry == 46174 || entry == 46553;
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            if (!Personal())
                return true;
            Player const* participant = target ? target->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            return Dunwald::PartyMember(Dunwald::Owner(me), participant);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!CanAIAttack(attacker))
                damage = 0;
        }
        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/) OVERRIDE
        {
            if (!CanAIAttack(victim))
                damage = 0;
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (!Personal())
                return true;
            Player* owner = Dunwald::Owner(me);
            Unit* summoner = me->ToTempSummon()->GetSummoner();
            return Dunwald::PartyMember(owner, player) && summoner &&
                (summoner->GetEntry() != 46553 || Dunwald::Active(owner, 27647));
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dunwald_family : public CreatureScript
{
public:
    npc_dunwald_family() : CreatureScript("npc_dunwald_family") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint64 boss = 0;
        uint32 strike = 3000;
        void Reset() OVERRIDE
        {
            owner = boss = 0;
            me->SetOwnerGUID(0);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->RemoveAurasDueToSpell(93503);
        }
        void SetGUID(uint64 guid, int32 type) OVERRIDE
        {
            if (type == 0)
            {
                owner = guid;
                me->SetOwnerGUID(guid);
            }
            else if (type == 1)
                boss = guid;
        }
        void SetData(uint32 type, uint32 /*value*/) OVERRIDE
        {
            if (type != 1)
                return;
            if (Creature* enemy = ObjectAccessor::GetCreature(*me, boss))
                AttackStart(enemy);
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE { return boss && target && target->GetGUID() == boss; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!owner)
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            Creature* enemy = ObjectAccessor::GetCreature(*me, boss);
            if (!Dunwald::Active(player, 27651) || !enemy || !enemy->IsAlive() || !enemy->IsInCombat() ||
                !me->IsWithinDistInMap(player, 120.0f))
            {
                me->CombatStop(true);
                Reset();
                if (me->ToTempSummon())
                    me->DespawnOrUnsummon(1);
                else
                    me->GetMotionMaster()->MoveTargetedHome();
                return;
            }
            if (!me->GetVictim())
                AttackStart(enemy);
            if (UpdateVictim())
            {
                if (me->GetEntry() == 46625)
                {
                    if (strike <= diff) { DoCastVictim(93826); strike = 4000; }
                    else strike -= diff;
                }
                DoMeleeAttackIfReady();
            }
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (creature->GetEntry() == 46628 && Dunwald::Active(player, 27651))
            if (Creature* boss = creature->FindNearestCreature(46624, 80.0f, true))
                if (!boss->AI()->GetGUID(0))
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to take on Darunga with your family.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && creature->GetEntry() == 46628 &&
            Dunwald::Active(player, 27651) && creature->IsPhased(player) && creature->IsWithinDistInMap(player, INTERACTION_DISTANCE))
            if (Creature* boss = creature->FindNearestCreature(46624, 80.0f, true))
                boss->AI()->SetGUID(player->GetGUID(), 1);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dunwald_darunga : public CreatureScript
{
public:
    npc_dunwald_darunga() : CreatureScript("npc_dunwald_darunga") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        std::vector<uint64> family;
        uint64 owner = 0;
        uint32 stomp = 8000;
        uint32 mug = 12000;
        void Cleanup()
        {
            for (uint64 guid : family)
                if (Creature* helper = ObjectAccessor::GetCreature(*me, guid))
                {
                    helper->CombatStop(true);
                    helper->AI()->Reset();
                    if (!helper->ToTempSummon())
                        helper->GetMotionMaster()->MoveTargetedHome();
                }
            family.clear();
            summons.DespawnAll();
            owner = 0;
        }
        void Reset() OVERRIDE
        {
            Cleanup();
            stomp = 8000;
            mug = 12000;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        uint64 GetGUID(int32 type) const OVERRIDE { return type == 0 ? owner : 0; }
        void SetGUID(uint64 guid, int32 type) OVERRIDE
        {
            if (type != 1 || owner || !me->IsAlive())
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!Dunwald::Active(player, 27651) || !me->IsPhased(player) || !me->IsWithinDistInMap(player, 100.0f))
                return;
            owner = guid;
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetLootRecipient(player);
            me->LowerPlayerDamageReq(me->GetMaxHealth());
            AttackStart(player);
            for (uint32 entry : {46626u, 46627u, 46628u})
                if (Creature* helper = me->FindNearestCreature(entry, 80.0f, true))
                    Join(helper);
            if (Creature* cayden = me->SummonCreature(46625, me->GetPositionX() + 4.0f, me->GetPositionY(), me->GetPositionZ(), 0,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                Join(cayden);
        }
        void Join(Creature* helper)
        {
            family.push_back(helper->GetGUID());
            helper->AI()->SetGUID(owner, 0);
            helper->AI()->SetGUID(me->GetGUID(), 1);
            helper->AI()->SetData(1, 1);
        }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE { summons.Despawn(summon); }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!Dunwald::Active(player, 27651) || !attacker || !me->IsPhased(attacker))
                damage = 0;
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { Cleanup(); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!owner)
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!Dunwald::Active(player, 27651) || !me->IsPhased(player) || !me->IsWithinDistInMap(player, 120.0f))
            {
                EnterEvadeMode();
                return;
            }
            if (!UpdateVictim())
                AttackStart(player);
            if (me->GetVictim() != player)
                AttackStart(player);
            if (stomp <= diff)
            {
                if (!me->HasUnitState(UNIT_STATE_CASTING))
                {
                    Dunwald::PrivateTalk(me, 0, player);
                    DoCastAOE(93738);
                }
                stomp = 10000;
            }
            else stomp -= diff;
            if (mug <= diff)
            {
                mug = 15000;
                if (Creature* eoin = me->FindNearestCreature(46627, 100.0f, true))
                {
                    eoin->AI()->Talk(0, player);
                    eoin->CastSpell(eoin, 93503, true);
                    if (Creature* drink = eoin->SummonCreature(50610, eoin->GetPositionX(), eoin->GetPositionY(),
                        eoin->GetPositionZ() + 1.0f, 0, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 30000))
                        summons.Summon(drink);
                }
            }
            else mug -= diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dunwald_imbued_mug : public CreatureScript
{
public:
    npc_dunwald_imbued_mug() : CreatureScript("npc_dunwald_imbued_mug") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Dunwald::PartyMember(Dunwald::Owner(me), player); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!Dunwald::Active(player, 27651)) { me->DespawnOrUnsummon(1); return; }
            me->SetOwnerGUID(player->GetGUID());
            me->SetLevel(player->getLevel());
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            me->GetMotionMaster()->MoveJump(player->GetPositionX() + 1.0f, player->GetPositionY(), player->GetPositionZ(), 18.0f, 12.0f, 1);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
            if (!Dunwald::Active(player, 27651))
                me->DespawnOrUnsummon(1);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_dunwald_blessed_mead : public SpellScriptLoader
{
public:
    spell_dunwald_blessed_mead() : SpellScriptLoader("spell_dunwald_blessed_mead") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetExplTargetUnit() ? GetExplTargetUnit()->ToPlayer() : nullptr;
            if (GetCaster()->GetEntry() != 50610)
                return SpellCastResult::SPELL_CAST_OK;
            Player* owner = ObjectAccessor::GetPlayer(*GetCaster(), GetCaster()->GetOwnerGUID());
            if (!Dunwald::Active(player, 27651) || !Dunwald::PartyMember(owner, player) ||
                !GetCaster()->IsPhased(player) || !GetCaster()->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void After()
        {
            if (Creature* mug = GetCaster()->ToCreature())
                if (mug->GetEntry() == 50610 && GetHitPlayer() && GetHitPlayer()->HasAura(93794))
                    mug->DespawnOrUnsummon(1);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            AfterHit += SpellHitFn(Script::After);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_twilight_highlands_dunwald()
{
    new player_dunwald_companions();
    new npc_dunwald_victim();
    new npc_dunwald_donnelly();
    new npc_dunwald_ale_helper();
    new at_dunwald_search();
    new npc_dunwald_cayden();
    new npc_dunwald_ambusher();
    new npc_dunwald_family();
    new npc_dunwald_darunga();
    new npc_dunwald_imbued_mug();
    new spell_dunwald_blessed_mead();
}
