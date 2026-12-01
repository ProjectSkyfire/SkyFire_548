/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"

namespace TraitorsBait
{
    enum Ids
    {
        Quest = 26830,
        Peon = 44160,
        Sauranok = 44120,
        RevealCredit = 44132,
        EnvelopingDarkness = 82531,
        TwilightImpunity = 82548,
        VengefulStrike = 82611,
        ExecutionVisual = 82405
    };

    bool Active(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetTeam() == HORDE &&
            player->GetMapId() == 1 && player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }

    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        Unit* summoner = summon ? summon->GetSummoner() : nullptr;
        return summoner ? summoner->ToPlayer() : nullptr;
    }

    bool Participant(Creature* creature, Player const* player)
    {
        Player* owner = Owner(creature);
        return Active(player) && owner && (player == owner || owner->IsInSameGroupWith(player)) &&
            creature->IsPhased(player) && creature->IsWithinDistInMap(player, 60.0f);
    }

    void CreditParty(Creature* creature, uint32 entry)
    {
        Player* owner = Owner(creature);
        if (!owner)
            return;
        if (Participant(creature, owner))
            owner->KilledMonsterCredit(entry);
        if (Group* group = owner->GetGroup())
            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
                if (Player* member = reference->GetSource())
                    if (member != owner && Participant(creature, member))
                        member->KilledMonsterCredit(entry);
    }

    bool Busy(Creature* peon)
    {
        std::list<Creature*> encounters;
        GetCreatureListWithEntryInGrid(encounters, peon, Sauranok, 60.0f);
        for (Creature* encounter : encounters)
            if (encounter->IsAlive() && encounter->IsPhased(peon))
                return true;
        return false;
    }

    bool CanQuestion(Player const* player, Creature* peon)
    {
        return Active(player) && !player->IsInCombat() && !player->GetVehicleBase() && peon->IsAlive() &&
            peon->IsPhased(player) && peon->IsWithinDistInMap(player, INTERACTION_DISTANCE) &&
            peon->IsWithinLOSInMap(player) && !Busy(peon);
    }

    void ShowQuestion(Player* player, Creature* peon, uint32 menu)
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(menu);
        player->ADD_GOSSIP_ITEM_DB(menu, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + menu - 11803);
        player->SEND_GOSSIP_MENU(16554 + menu - 11804, peon->GetGUID());
    }
}

class npc_twilight_suspicious_peon : public CreatureScript
{
public:
    npc_twilight_suspicious_peon() : CreatureScript("npc_twilight_suspicious_peon") { }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        if (TraitorsBait::CanQuestion(player, creature))
            TraitorsBait::ShowQuestion(player, creature, 11804);
        else
            player->SEND_GOSSIP_MENU(16554, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        uint32 menu = player->PlayerTalkClass->GetGossipMenu().GetMenuId();
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender != GOSSIP_SENDER_MAIN || menu < 11804 || menu > 11807 ||
            action != GOSSIP_ACTION_INFO_DEF + menu - 11803 || !TraitorsBait::CanQuestion(player, creature))
            return true;
        if (menu < 11807)
        {
            TraitorsBait::ShowQuestion(player, creature, menu + 1);
            return true;
        }

        Position arrival;
        creature->GetFirstCollisionPosition(arrival, 4.0f, 0.0f);
        if (Creature* saur = player->SummonCreature(TraitorsBait::Sauranok, arrival,
            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 300000))
        {
            saur->AI()->SetGUID(creature->GetGUID());
            creature->AI()->Talk(0, player);
        }
        return true;
    }
};

class npc_twilight_sauranok : public CreatureScript
{
public:
    npc_twilight_sauranok() : CreatureScript("npc_twilight_sauranok") { }

    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }

        uint64 peon = 0;
        uint32 stage = 0, timer = 2000, check = 1000, strike = 5000, heal = 15000;
        bool warned = false;

        void SetGUID(uint64 guid, int32 /*type*/) OVERRIDE { peon = guid; }

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (!TraitorsBait::Active(summoner ? summoner->ToPlayer() : nullptr))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            me->setActive(true);
            me->SetReactState(REACT_PASSIVE);
            me->setFaction(14);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            DoCast(me, TraitorsBait::TwilightImpunity, true);
        }

        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return stage == 2 && target &&
                TraitorsBait::Participant(me, target->GetCharmerOrOwnerPlayerOrPlayerItself());
        }

        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (stage != 2 || !attacker ||
                !TraitorsBait::Participant(me, attacker->GetCharmerOrOwnerPlayerOrPlayerItself()))
            {
                damage = 0;
                return;
            }
            if (!warned && damage < me->GetHealth() && me->HealthBelowPctDamaged(50, damage))
            {
                warned = true;
                Talk(2, TraitorsBait::Owner(me));
            }
            if (damage >= me->GetHealth())
            {
                damage = me->GetHealth() - 1;
                stage = 3;
                timer = 4000;
                me->AttackStop();
                me->CombatStop(true);
                me->RemoveAllAuras();
                me->GetMotionMaster()->Clear();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                Talk(3, TraitorsBait::Owner(me));
            }
        }

        void EnterEvadeMode() OVERRIDE { me->DespawnOrUnsummon(1); }

        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            if (stage == 6)
                TraitorsBait::CreditParty(me, TraitorsBait::Sauranok);
            me->DespawnOrUnsummon(10000);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = TraitorsBait::Owner(me);
            if (check <= diff)
            {
                check = 1000;
                if (!TraitorsBait::Participant(me, player))
                {
                    me->DespawnOrUnsummon(1);
                    return;
                }
            }
            else
                check -= diff;

            if (stage != 2)
            {
                if (timer > diff) { timer -= diff; return; }
                timer = 4000;
                switch (stage)
                {
                    case 0:
                    {
                        Creature* witness = ObjectAccessor::GetCreature(*me, peon);
                        if (!witness || !witness->IsAlive() || !TraitorsBait::Participant(me, player))
                        {
                            me->DespawnOrUnsummon(1);
                            return;
                        }
                        Talk(0, player);
                        DoCast(witness, TraitorsBait::ExecutionVisual, true);
                        me->Kill(witness);
                        TraitorsBait::CreditParty(me, TraitorsBait::RevealCredit);
                        stage = 1;
                        break;
                    }
                    case 1:
                        if (!TraitorsBait::Participant(me, player))
                        {
                            me->DespawnOrUnsummon(1);
                            return;
                        }
                        Talk(1, player);
                        me->RemoveAurasDueToSpell(TraitorsBait::TwilightImpunity);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NON_ATTACKABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        stage = 2;
                        AttackStart(player);
                        break;
                    case 3: Talk(4, player); stage = 4; break;
                    case 4: Talk(5, player); stage = 5; break;
                    case 5:
                        if (TraitorsBait::Participant(me, player))
                        {
                            stage = 6;
                            player->Kill(me);
                        }
                        else
                            me->DespawnOrUnsummon(1);
                        break;
                    default: break;
                }
                return;
            }

            if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
                return;
            if (heal <= diff)
            {
                heal = 20000;
                if (me->HealthBelowPct(60))
                    DoCast(me, TraitorsBait::EnvelopingDarkness);
            }
            else
                heal -= diff;
            if (strike <= diff)
            {
                strike = 8000;
                DoCastVictim(TraitorsBait::VengefulStrike);
            }
            else
                strike -= diff;
            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_traitors_bait()
{
    new npc_twilight_suspicious_peon();
    new npc_twilight_sauranok();
}
