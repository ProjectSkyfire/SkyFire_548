/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "QuestDef.h"

namespace TwilightIntro
{
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }

    bool Revolutionary(Player const* player)
    {
        if (!player || player->GetQuestRewardStatus(26622))
            return false;
        return Active(player, 26621) || player->GetQuestStatus(26621) == QUEST_STATUS_COMPLETE ||
            player->GetQuestRewardStatus(26621) || Active(player, 26622) ||
            player->GetQuestStatus(26622) == QUEST_STATUS_COMPLETE;
    }

    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        Unit* unit = summon ? summon->GetSummoner() : nullptr;
        return unit ? unit->ToPlayer() : nullptr;
    }

    uint32 Followers(Player* player)
    {
        uint32 count = 0;
        for (uint32 entry : {43626u, 43627u, 43628u, 43629u})
        {
            std::list<Creature*> followers;
            GetCreatureListWithEntryInGrid(followers, player, entry, 120.0f);
            for (Creature* follower : followers)
                if (follower->IsAlive() && follower->GetOwnerGUID() == player->GetGUID())
                    ++count;
        }
        return count;
    }

    void RecoverNegotiator(Player* player)
    {
        if (!player->IsAlive() || player->GetMapId() != 0 || player->GetZoneId() != 4922 || !Active(player, 26549))
            return;
        std::list<Creature*> negotiators;
        GetCreatureListWithEntryInGrid(negotiators, player, 43238, 150.0f);
        for (Creature* negotiator : negotiators)
            if (Owner(negotiator) == player)
                return;
        player->CastSpell(player, 80786, true);
    }
}

class player_twilight_intro_progression : public PlayerScript
{
public:
    player_twilight_intro_progression() : PlayerScript("player_twilight_intro_progression") { }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == 26549)
            TwilightIntro::RecoverNegotiator(player);
    }
    void OnLogin(Player* player, bool /*first*/) OVERRIDE { TwilightIntro::RecoverNegotiator(player); }
    void OnUpdateZone(Player* player, uint32 /*zone*/, uint32 /*area*/) OVERRIDE { TwilightIntro::RecoverNegotiator(player); }
};

class npc_dragonmaw_gregor : public CreatureScript
{
public:
    npc_dragonmaw_gregor() : CreatureScript("npc_dragonmaw_gregor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 timer = 0;
        uint8 step = 0;
        void Start(Player* player)
        {
            if (owner || !TwilightIntro::Active(player, 26538) || !player->IsAlive() ||
                !me->IsPhased(player) || !me->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                return;
            owner = player->GetGUID();
            step = 1;
            timer = 4000;
            Talk(0, player);
        }
        void Reset() OVERRIDE { owner = 0; step = 0; timer = 0; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!owner)
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!TwilightIntro::Active(player, 26538) || !player->IsAlive() || !me->IsPhased(player) || !me->IsWithinDistInMap(player, 30.0f))
            {
                Reset();
                return;
            }
            if (timer > diff) { timer -= diff; return; }
            if (step == 1)
            {
                Talk(1, player);
                step = 2;
                timer = 4000;
            }
            else
            {
                player->KilledMonsterCredit(43212);
                Reset();
            }
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (TwilightIntro::Active(player, 26538))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Our wounded warriors need medical supplies.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            if (AI* ai = CAST_AI(AI, creature->AI()))
                ai->Start(player);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dragonmaw_morghor : public CreatureScript
{
public:
    npc_dragonmaw_morghor() : CreatureScript("npc_dragonmaw_morghor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 negotiatorOwner = 0;
        uint64 challenger = 0;
        uint32 slam = 10000;
        uint32 strike = 6000;
        void Reset() OVERRIDE
        {
            negotiatorOwner = challenger = 0;
            slam = 10000;
            strike = 6000;
            me->SetReactState(REACT_DEFENSIVE);
        }
        void SetGUID(uint64 guid, int32 type) OVERRIDE { if (type == 1) negotiatorOwner = guid; }
        uint64 GetGUID(int32 type) const OVERRIDE { return type == 1 ? negotiatorOwner : 0; }
        void EnterCombat(Unit* attacker) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!TwilightIntro::Active(player, 26622))
            {
                EnterEvadeMode();
                return;
            }
            challenger = player->GetGUID();
            Talk(0, player);
            DoCast(me, 82033, true);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            Player* owner = ObjectAccessor::GetPlayer(*me, challenger);
            if (TwilightIntro::Active(player, 26622))
                challenger = player->GetGUID();
            else if (!TwilightIntro::Active(owner, 26622))
                damage = 0;
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { Talk(2, ObjectAccessor::GetPlayer(*me, challenger)); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (negotiatorOwner && !TwilightIntro::Active(ObjectAccessor::GetPlayer(*me, negotiatorOwner), 26549))
                negotiatorOwner = 0;
            if (!UpdateVictim())
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, challenger);
            if (!TwilightIntro::Active(player, 26622))
            {
                EnterEvadeMode();
                return;
            }
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
            if (slam <= diff)
            {
                Talk(1);
                DoCastVictim(82048);
                slam = 14000;
            }
            else slam -= diff;
            if (strike <= diff)
            {
                DoCastVictim(82040);
                strike = 8000;
            }
            else strike -= diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dragonmaw_negotiator : public CreatureScript
{
public:
    npc_dragonmaw_negotiator() : CreatureScript("npc_dragonmaw_negotiator") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 ruler = 0;
        uint32 timer = 1000;
        uint8 step = 0;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!TwilightIntro::Active(player, 26549))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->GetMotionMaster()->MoveFollow(player, 2.0f, 1.0f);
            Talk(0, player);
        }
        void Release()
        {
            if (Creature* boss = ObjectAccessor::GetCreature(*me, ruler))
                if (Player* player = TwilightIntro::Owner(me))
                    if (boss->AI()->GetGUID(1) == player->GetGUID())
                        boss->AI()->SetGUID(0, 1);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (timer > diff) { timer -= diff; return; }
            timer = 1000;
            Player* player = TwilightIntro::Owner(me);
            if (!TwilightIntro::Active(player, 26549) || !player->IsAlive() || !me->IsPhased(player) || !me->IsWithinDistInMap(player, 100.0f))
            {
                Release();
                me->DespawnOrUnsummon();
                return;
            }
            Creature* boss = ruler ? ObjectAccessor::GetCreature(*me, ruler) : me->FindNearestCreature(43189, 25.0f, true);
            if (!boss || !boss->IsPhased(player) || boss->IsInCombat())
                return;
            if (!step)
            {
                if (boss->AI()->GetGUID(1) && boss->AI()->GetGUID(1) != player->GetGUID())
                    return;
                boss->AI()->SetGUID(player->GetGUID(), 1);
                ruler = boss->GetGUID();
                me->GetMotionMaster()->Clear();
                Talk(4, player);
                step = 1;
                timer = 4000;
                return;
            }
            timer = 4000;
            switch (step++)
            {
                case 1: Talk(5, player); break;
                case 2: boss->AI()->Talk(10, player); break;
                case 3: Talk(6, player); break;
                case 4: boss->AI()->Talk(11, player); break;
                case 5: Talk(7, player); break;
                case 6: boss->AI()->Talk(12, player); break;
                case 7: Talk(8, player); boss->AI()->Talk(13, player); break;
                default:
                    boss->AI()->Talk(14, player);
                    Release();
                    // Groggy supplies its own quest credit, stun, and capture teleport.
                    player->CastSpell(player, 81153, true);
                    boss->Kill(me);
                    me->DespawnOrUnsummon(5000);
                    break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dragonmaw_revolutionary : public CreatureScript
{
public:
    npc_dragonmaw_revolutionary() : CreatureScript("npc_dragonmaw_revolutionary") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (TwilightIntro::Revolutionary(player) && TwilightIntro::Followers(player) < 3)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Take a weapon and join the fight!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1 || !player->IsAlive() ||
            !TwilightIntro::Revolutionary(player) || TwilightIntro::Followers(player) >= 3 ||
            !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !creature->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP))
            return true;
        if (Creature* follower = player->SummonCreature(creature->GetEntry() == 43578 ? 43628 : 43626,
            creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), creature->GetOrientation(),
            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 900000))
        {
            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            if (TwilightIntro::Active(player, 26621))
                player->KilledMonsterCredit(43654);
            creature->DespawnOrUnsummon(1);
        }
        return true;
    }
};

class npc_dragonmaw_follower : public CreatureScript
{
public:
    npc_dragonmaw_follower() : CreatureScript("npc_dragonmaw_follower") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        uint32 healTimer = 6000;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!TwilightIntro::Revolutionary(player)) { me->DespawnOrUnsummon(1); return; }
            me->SetOwnerGUID(player->GetGUID());
            me->setFaction(player->getFaction());
            me->SetLevel(player->getLevel());
            me->SetMaxHealth(std::max<uint32>(1, player->GetMaxHealth() / 2));
            me->SetHealth(me->GetMaxHealth());
            me->SetBaseWeaponDamage(WeaponAttackType::BASE_ATTACK, WeaponDamageRange::MINDAMAGE, player->getLevel() * 16.0f);
            me->SetBaseWeaponDamage(WeaponAttackType::BASE_ATTACK, WeaponDamageRange::MAXDAMAGE, player->getLevel() * 20.0f);
            me->UpdateDamagePhysical(WeaponAttackType::BASE_ATTACK);
            me->SetReactState(REACT_DEFENSIVE);
            me->GetMotionMaster()->MoveFollow(player, 2.0f + frand(0.0f, 2.0f), frand(0.0f, 6.0f));
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = TwilightIntro::Owner(me);
            if (check <= diff)
            {
                check = 1000;
                if (!TwilightIntro::Revolutionary(player) || !player->IsAlive() || player->GetZoneId() != 4922 ||
                    !me->IsWithinDistInMap(player, 120.0f) || !me->IsPhased(player))
                {
                    me->DespawnOrUnsummon();
                    return;
                }
                if (!me->IsInCombat())
                {
                    Unit* target = player->GetVictim();
                    if (target && me->IsValidAttackTarget(target))
                        AttackStart(target);
                    else if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                        me->GetMotionMaster()->MoveFollow(player, 3.0f, 1.0f);
                }
            }
            else check -= diff;
            if ((me->GetEntry() == 43628 || me->GetEntry() == 43629) && player)
            {
                if (healTimer <= diff)
                {
                    healTimer = 6000;
                    if (player->HealthBelowPct(75))
                    {
                        int32 heal = int32(player->CountPctFromMaxHealth(15));
                        me->CastCustomSpell(player, 8004, &heal, nullptr, nullptr, true);
                    }
                }
                else healTimer -= diff;
            }
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_dragonmaw_portal : public CreatureScript
{
public:
    npc_dragonmaw_portal() : CreatureScript("npc_dragonmaw_portal") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void MoveInLineOfSight(Unit* unit) OVERRIDE
        {
            Player* player = unit ? unit->ToPlayer() : nullptr;
            // Do not interrupt Artesh's next-quest offer before the player accepts it.
            if (player && player->IsAlive() && player->GetTeam() == HORDE && !player->GetVehicleBase() &&
                me->IsPhased(player) && me->IsWithinDistInMap(player, 2.0f) && me->IsWithinLOSInMap(player) &&
                (player->GetQuestRewardStatus(26840) ||
                (player->GetQuestRewardStatus(26784) && player->GetQuestRewardStatus(26788) &&
                (player->GetQuestStatus(26798) == QUEST_STATUS_INCOMPLETE ||
                player->GetQuestStatus(26798) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(26798)))))
                player->CastSpell(player, 82450, true);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_intro()
{
    new player_twilight_intro_progression();
    new npc_dragonmaw_gregor();
    new npc_dragonmaw_morghor();
    new npc_dragonmaw_negotiator();
    new npc_dragonmaw_revolutionary();
    new npc_dragonmaw_follower();
    new npc_dragonmaw_portal();
}
