/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information.
 */

// https://www.wowhead.com/mop-classic/quest=26205/a-job-for-the-multi-bot
// https://www.wowhead.com/mop-classic/quest=25932/its-raid-night-every-night
// https://www.wowhead.com/mop-classic/quest=26364/down-with-crushcog
// https://www.wowhead.com/mop-classic/npc=46391/crazed-leper-gnome
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "Player.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "MotionMaster.h"
#include "TemporarySummon.h"
#include <set>
#include <cmath>

namespace
{
enum DunMorogh
{
    QUEST_MULTI_BOT = 26205,
    QUEST_DEFEND_RANCH = 25932,
    QUEST_CRUSHCOG = 26364,
    NPC_MULTI_BOT = 42598,
    NPC_TOXIC_POOL = 42563,
    NPC_RAIDER = 41603,
    NPC_MOUNTAINEER = 41611,
    NPC_CRUSHCOG = 42839,
    NPC_MEKKATORQUE = 42849,
    NPC_STONEGRIND = 42852,
    NPC_GUARDIAN = 42294,
    DATA_PLAYER = 1,
    DATA_CONTROLLER = 2,
    DATA_GUARDIAN = 3,
    DATA_VICTORY = 4
};

bool HasQuest(Player* player, uint32 quest, WorldObject* source, float range = 100.0f)
{
    return player && player->IsInWorld() && player->GetMap() == source->GetMap()
        && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE
        && player->IsWithinDistInMap(source, range);
}

bool CanHelp(Player* player, Player* owner)
{
    return player && owner && (player == owner || player->IsInSameGroupWith(owner));
}
}

class npc_dun_morogh_multibot : public CreatureScript
{
public:
    npc_dun_morogh_multibot() : CreatureScript("npc_dun_morogh_multibot") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 checkTimer = 500;
        std::set<uint64> cleaned;

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!HasQuest(player, QUEST_MULTI_BOT, me))
            {
                me->DespawnOrUnsummon();
                return;
            }
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->GetMotionMaster()->MoveFollow(player, 2.0f, 1.0f);
        }

        uint64 GetGUID(int32 /*id*/) const OVERRIDE { return owner; }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (checkTimer > diff) { checkTimer -= diff; return; }
            checkTimer = 500;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!HasQuest(player, QUEST_MULTI_BOT, me, 100.0f) || !player->IsAlive())
            {
                me->DespawnOrUnsummon();
                return;
            }
            std::list<Creature*> pools;
            GetCreatureListWithEntryInGrid(pools, me, NPC_TOXIC_POOL, 7.0f);
            for (Creature* pool : pools)
            {
                if (!pool->IsAlive() || !pool->IsWithinDistInMap(player, 12.0f)
                    || !me->IsWithinLOSInMap(pool) || !cleaned.insert(pool->GetGUID()).second)
                    continue;
                // The cleanup visual and owner credit are separate: pets must not credit another player.
                me->CastSpell(pool, 79424, true);
                player->KilledMonsterCredit(NPC_TOXIC_POOL);
                pool->DespawnOrUnsummon(1000);
                break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dun_morogh_grindspark : public CreatureScript
{
public:
    npc_dun_morogh_grindspark() : CreatureScript("npc_dun_morogh_grindspark") { }

    static void SummonBot(Player* player, Creature* creature)
    {
        if (!HasQuest(player, QUEST_MULTI_BOT, creature, 10.0f))
            return;
        std::list<Creature*> bots;
        GetCreatureListWithEntryInGrid(bots, player, NPC_MULTI_BOT, 100.0f);
        for (Creature* bot : bots)
            if (bot->AI()->GetGUID() == player->GetGUID())
                bot->DespawnOrUnsummon();
        player->CastSpell(player, 79412, true);
    }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QUEST_MULTI_BOT)
            SummonBot(player, creature);
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (HasQuest(player, QUEST_MULTI_BOT, creature, 10.0f))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I need another Multi-Bot.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->SendCloseGossip();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            SummonBot(player, creature);
        return true;
    }
};

class npc_dun_morogh_flinthammer : public CreatureScript
{
public:
    npc_dun_morogh_flinthammer() : CreatureScript("npc_dun_morogh_flinthammer") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(creature) { }
        SummonList summons;
        std::set<uint64> participants;
        std::set<uint64> raiders;
        uint32 lifetime = 0;
        uint32 checkTimer = 1000;
        bool active = false;
        bool spawning = false;

        void Reset() OVERRIDE
        {
            active = false;
            spawning = false;
            raiders.clear();
            participants.clear();
            summons.DespawnAll();
            lifetime = 0;
        }

        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }

        void SummonedCreatureDespawn(Creature* summon) OVERRIDE
        {
            summons.Despawn(summon);
            // A timed-out living raider must not count as a successful defense.
            if (active && raiders.count(summon->GetGUID()))
                Reset();
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE
        {
            if (!active || !raiders.erase(summon->GetGUID()) || !raiders.empty() || spawning)
                return;
            active = false;
            for (uint64 guid : participants)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (HasQuest(player, QUEST_DEFEND_RANCH, me, 80.0f))
                        player->RewardPlayerAndGroupAtEvent(42169, me);
            Reset();
        }

        void SetGUID(uint64 guid, int32 /*id*/) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!HasQuest(player, QUEST_DEFEND_RANCH, me, 10.0f))
                return;
            participants.insert(guid);
            if (active)
                return;
            active = true;
            spawning = true;
            lifetime = 180000;
            Creature* defenders[4] = {};
            Position const defenderPositions[4] = {
                { -5546.29f, -1304.64f, 399.016f, 3.0f },
                { -5547.21f, -1309.21f, 398.072f, 3.0f },
                { -5549.98f, -1314.47f, 398.508f, 3.0f },
                { -5553.76f, -1316.54f, 398.663f, 3.0f }
            };
            Position const raiderPositions[4] = {
                { -5554.65f, -1313.99f, 398.673f, 0.0f },
                { -5554.62f, -1308.67f, 398.539f, 0.0f },
                { -5551.63f, -1303.61f, 398.613f, 0.0f },
                { -5548.73f, -1301.51f, 399.473f, 0.0f }
            };
            for (uint32 i = 0; i < 4; ++i)
            {
                defenders[i] = me->SummonCreature(NPC_MOUNTAINEER, defenderPositions[i],
                    TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000);
                Creature* raider = me->SummonCreature(NPC_RAIDER, raiderPositions[i],
                    TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000);
                if (!defenders[i] || !raider)
                    continue;
                raiders.insert(raider->GetGUID());
                raider->setFaction(14);
                raider->SetReactState(REACT_AGGRESSIVE);
                raider->AI()->AttackStart(defenders[i]);
                defenders[i]->AI()->AttackStart(raider);
            }
            spawning = false;
            if (raiders.size() != 4)
                Reset();
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!active) return;
            if (lifetime <= diff) { Reset(); return; }
            lifetime -= diff;
            if (checkTimer > diff) { checkTimer -= diff; return; }
            checkTimer = 1000;
            for (uint64 guid : participants)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (HasQuest(player, QUEST_DEFEND_RANCH, me) && player->IsAlive())
                        return;
            Reset();
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QUEST_DEFEND_RANCH)
            creature->AI()->SetGUID(player->GetGUID());
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (HasQuest(player, QUEST_DEFEND_RANCH, creature, 10.0f))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to help defend the ranch.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->SendCloseGossip();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            creature->AI()->SetGUID(player->GetGUID());
        return true;
    }
};

class npc_dun_morogh_crushcog : public CreatureScript
{
public:
    npc_dun_morogh_crushcog() : CreatureScript("npc_dun_morogh_crushcog") { }
    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 controller = 0;
        uint32 shotTimer = 4000;
        void Reset() OVERRIDE
        {
            controller = 0;
            shotTimer = 4000;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetReactState(REACT_PASSIVE);
        }
        void SetGUID(uint64 guid, int32 /*id*/) OVERRIDE { controller = guid; }
        uint64 GetGUID(int32 /*id*/) const OVERRIDE { return controller; }
        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            if (Creature* actor = ObjectAccessor::GetCreature(*me, controller))
                actor->AI()->SetData(DATA_VICTORY, 1);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim()) return;
            if (shotTimer <= diff)
            {
                DoCastVictim(79897);
                shotTimer = 6000;
            }
            else shotTimer -= diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dun_morogh_mekkatorque : public CreatureScript
{
public:
    npc_dun_morogh_mekkatorque() : CreatureScript("npc_dun_morogh_mekkatorque") { }
    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint64 bossGuid = 0;
        uint64 stoneGuid = 0;
        std::set<uint64> guardians;
        std::set<uint64> destroyed;
        uint32 stage = 0;
        uint32 timer = 0;
        uint32 lifetime = 0;
        uint32 shotTimer = 4000;
        uint32 playerCheck = 1000;

        Creature* Boss() const { return ObjectAccessor::GetCreature(*me, bossGuid); }
        Creature* Stone() const { return ObjectAccessor::GetCreature(*me, stoneGuid); }
        Player* Owner() const { return ObjectAccessor::GetPlayer(*me, owner); }
        uint64 GetGUID(int32 /*id*/) const OVERRIDE { return owner; }
        uint32 GetData(uint32 /*id*/) const OVERRIDE { return stage; }

        void Reset() OVERRIDE
        {
            stage = 0;
            owner = 0;
            lifetime = timer = 0;
            me->CombatStop(true);
            me->DeleteThreatList();
            me->SetHealth(me->GetMaxHealth());
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->GetMotionMaster()->MoveTargetedHome();
            if (Creature* stone = Stone())
            {
                stone->CombatStop(true);
                stone->DeleteThreatList();
                stone->SetHealth(stone->GetMaxHealth());
                stone->GetMotionMaster()->MoveTargetedHome();
            }
            if (Creature* boss = Boss())
            {
                if (!boss->IsAlive()) boss->Respawn();
                boss->CombatStop(true);
                boss->DeleteThreatList();
                boss->SetHealth(boss->GetMaxHealth());
                boss->AI()->Reset();
                boss->GetMotionMaster()->MoveTargetedHome();
            }
            for (uint64 guid : guardians)
                if (Creature* guardian = ObjectAccessor::GetCreature(*me, guid))
                    guardian->SetVisible(true);
            guardians.clear();
            destroyed.clear();
        }

        bool HasActivePlayer()
        {
            Player* player = Owner();
            if (HasQuest(player, QUEST_CRUSHCOG, me) && player->IsAlive()) return true;
            if (player && player->GetGroup())
                for (GroupReference* member = player->GetGroup()->GetFirstMember(); member; member = member->next())
                    if (HasQuest(member->GetSource(), QUEST_CRUSHCOG, me) && member->GetSource()->IsAlive())
                        return true;
            return false;
        }

        void SetGUID(uint64 guid, int32 id) OVERRIDE
        {
            if (id == DATA_GUARDIAN)
            {
                if (stage != 8 || !guardians.count(guid) || !destroyed.insert(guid).second)
                    return;
                if (Creature* guardian = ObjectAccessor::GetCreature(*me, guid))
                    guardian->SetVisible(false);
                if (destroyed.size() != guardians.size()) return;
                Creature* boss = Boss();
                Player* player = Owner();
                if (!boss || !player) { Reset(); return; }
                boss->AI()->Talk(2, player);
                boss->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                boss->SetReactState(REACT_AGGRESSIVE);
                boss->AI()->AttackStart(player);
                if (Creature* stone = Stone()) stone->AI()->AttackStart(boss);
                AttackStart(boss);
                stage = 9;
                return;
            }
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (id != DATA_PLAYER || stage || !HasQuest(player, QUEST_CRUSHCOG, me, 10.0f)) return;
            Creature* boss = me->FindNearestCreature(NPC_CRUSHCOG, 120.0f, true);
            Creature* stone = me->FindNearestCreature(NPC_STONEGRIND, 30.0f, true);
            if (!boss || !stone) return;
            std::list<Creature*> list;
            GetCreatureListWithEntryInGrid(list, boss, NPC_GUARDIAN, 30.0f);
            for (Creature* guardian : list)
                if (guardian->IsAlive()) guardians.insert(guardian->GetGUID());
            if (guardians.size() != 4) { guardians.clear(); return; }
            owner = guid;
            bossGuid = boss->GetGUID();
            stoneGuid = stone->GetGUID();
            boss->AI()->SetGUID(me->GetGUID(), DATA_CONTROLLER);
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            stage = 1;
            timer = 1000;
            lifetime = 240000;
        }

        void SetData(uint32 id, uint32 value) OVERRIDE
        {
            if (id != DATA_VICTORY || value != 1 || stage != 9) return;
            Player* player = Owner();
            if (HasQuest(player, QUEST_CRUSHCOG, me))
                player->RewardPlayerAndGroupAtEvent(42860, me);
            me->CombatStop(true);
            me->DeleteThreatList();
            if (Creature* stone = Stone()) { stone->CombatStop(true); stone->AI()->Talk(1); }
            Talk(3, player);
            stage = 10;
            timer = 5000;
        }

        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE || stage != 4) return;
            if (id == 1) me->GetMotionMaster()->MovePoint(2, -5280.62f, 124.816f, 390.736f);
            else if (id == 2) me->GetMotionMaster()->MovePoint(3, -5261.72f, 119.5f, 393.865f);
            else if (id == 3) { stage = 5; timer = 1000; }
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!stage) return;
            if (lifetime <= diff) { Reset(); return; }
            lifetime -= diff;
            if (stage < 10)
            {
                if (playerCheck <= diff)
                {
                    playerCheck = 1000;
                    if (!HasActivePlayer()) { Reset(); return; }
                }
                else playerCheck -= diff;
            }
            if (stage == 8) return; // Wait for four distinct orbital targets, never for a timer.
            if (stage == 9)
            {
                if (!UpdateVictim()) return;
                if (shotTimer <= diff) { DoCastVictim(80110); shotTimer = 6000; }
                else shotTimer -= diff;
                DoMeleeAttackIfReady();
                return;
            }
            if (timer > diff) { timer -= diff; return; }
            Player* player = Owner();
            Creature* boss = Boss();
            switch (stage)
            {
                case 1: Talk(0, player); stage = 2; timer = 13000; break;
                case 2: Talk(1, player); stage = 3; timer = 11000; break;
                case 3:
                    Talk(2, player);
                    if (Creature* stone = Stone())
                    {
                        stone->AI()->Talk(0, player);
                        stone->GetMotionMaster()->MovePoint(1, -5260.35f, 124.175f, 393.962f);
                    }
                    me->GetMotionMaster()->MovePoint(1, -5292.57f, 132.09f, 386.318f);
                    stage = 4; timer = 30000; break;
                case 4: Reset(); break; // Movement never arrived: fail without awarding credit.
                case 5:
                    if (!boss) { Reset(); break; }
                    boss->AI()->Talk(0, player); stage = 6; timer = 8000; break;
                case 6:
                    if (!boss) { Reset(); break; }
                    boss->AI()->Talk(1, player); stage = 7; timer = 5000; break;
                case 7: stage = 8; break;
                case 10: Talk(4, player); stage = 11; timer = 25000; break;
                case 11: Reset(); break;
                default: break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        if (HasQuest(player, QUEST_CRUSHCOG, creature, 10.0f) && !creature->AI()->GetData(0))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to start the assault.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(16305, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->SendCloseGossip();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            creature->AI()->SetGUID(player->GetGUID(), DATA_PLAYER);
        return true;
    }
};

class spell_dun_morogh_orbital_targeting : public SpellScriptLoader
{
public:
    spell_dun_morogh_orbital_targeting() : SpellScriptLoader("spell_dun_morogh_orbital_targeting") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Target()
        {
            Player* player = GetCaster()->ToPlayer();
            WorldLocation const* dest = GetExplTargetDest();
            if (!player || !dest || player->GetQuestStatus(QUEST_CRUSHCOG) != QUEST_STATUS_INCOMPLETE) return;
            Creature* actor = player->FindNearestCreature(NPC_MEKKATORQUE, 100.0f, true);
            if (!actor || actor->AI()->GetData(0) != 8) return;
            Player* owner = ObjectAccessor::GetPlayer(*actor, actor->AI()->GetGUID());
            if (!CanHelp(player, owner)) return;
            std::list<Creature*> guardians;
            GetCreatureListWithEntryInGrid(guardians, actor, NPC_GUARDIAN, 100.0f);
            Creature* target = nullptr;
            float range = 8.0f;
            for (Creature* guardian : guardians)
            {
                float distance = guardian->GetExactDist2d(dest->GetPositionX(), dest->GetPositionY());
                if (guardian->IsVisible() && distance < range && guardian->IsWithinLOSInMap(player)
                    && std::abs(guardian->GetPositionZ() - dest->GetPositionZ()) < 8.0f)
                { target = guardian; range = distance; }
            }
            if (target)
            {
                actor->CastSpell(target, 80110, true);
                actor->AI()->SetGUID(target->GetGUID(), DATA_GUARDIAN);
            }
        }
        void Register() OVERRIDE { AfterCast += SpellCastFn(Script::Target); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_dun_morogh_crazed_leper_gnome : public CreatureScript
{
public:
    npc_dun_morogh_crazed_leper_gnome() : CreatureScript("npc_dun_morogh_crazed_leper_gnome") { }

    struct AI : ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }

        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (attacker && attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            {
                if (damage)
                {
                    // A player can take over a staged guard fight and earn its reward.
                    me->LowerPlayerDamageReq(me->GetMaxHealth());
                    Unit* victim = me->GetVictim();
                    if (!victim || !victim->GetCharmerOrOwnerPlayerOrPlayerItself())
                    {
                        me->getThreatManager().resetAllAggro();
                        me->AddThreat(attacker, 1.0f);
                        AttackStart(attacker);
                    }
                }
                return;
            }

            // A single high-level guard hit must not kill the level-one quest target.
            uint32 floor = me->GetMaxHealth() / 2;
            if (!floor)
                floor = 1;
            uint32 available = me->GetHealth() > floor ? me->GetHealth() - floor : 0;
            if (damage > available)
                damage = available;
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/) OVERRIDE
        {
            // Staged combat leaves the surrounding rescue NPCs alive and usable.
            if (victim && !victim->GetCharmerOrOwnerPlayerOrPlayerItself())
                damage = 0;
        }

        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_dun_morogh()
{
    new npc_dun_morogh_multibot();
    new npc_dun_morogh_grindspark();
    new npc_dun_morogh_flinthammer();
    new npc_dun_morogh_crushcog();
    new npc_dun_morogh_mekkatorque();
    new spell_dun_morogh_orbital_targeting();
    new npc_dun_morogh_crazed_leper_gnome();
}
