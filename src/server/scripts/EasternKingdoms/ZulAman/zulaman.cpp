/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "CreatureTextMgr.h"
#include "SpellScript.h"
#include "zulaman.h"

enum ZulAmanTrashSpells
{
    SPELL_THUNDERCLAP       = 44033,
    SPELL_CHAIN_LIGHTNING   = 97496,
    SPELL_FERAL_SWIPE       = 43357,
    SPELL_STEALTH           = 42866
};

enum ZulAmanTrashEvents
{
    EVENT_THUNDERCLAP       = 1,
    EVENT_CHAIN_LIGHTNING,
    EVENT_FERAL_SWIPE
};

// Amani Lynx: stealthed out of combat, Feral Swipe in combat. Based on Legends of Azeroth 5.4.8.
class npc_amani_lynx : public CreatureScript
{
    public:
        npc_amani_lynx() : CreatureScript("npc_amani_lynx") { }

        struct npc_amani_lynxAI : public ScriptedAI
        {
            npc_amani_lynxAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() OVERRIDE
            {
                events.Reset();
                DoCast(me, SPELL_STEALTH, true);
            }

            void EnterEvadeMode() OVERRIDE
            {
                ScriptedAI::EnterEvadeMode();
                DoCast(me, SPELL_STEALTH, true);
            }

            void EnterCombat(Unit* /*who*/) OVERRIDE
            {
                me->RemoveAurasDueToSpell(SPELL_STEALTH);
                events.ScheduleEvent(EVENT_FERAL_SWIPE, urand(2000, 4500));
            }

            void UpdateAI(uint32 diff) OVERRIDE
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                    if (eventId == EVENT_FERAL_SWIPE)
                    {
                        DoCast(me->GetVictim(), SPELL_FERAL_SWIPE);
                        events.ScheduleEvent(EVENT_FERAL_SWIPE, urand(12000, 14000));
                    }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const OVERRIDE
        {
            return GetZulAmanAI<npc_amani_lynxAI>(creature);
        }
};

// Amani'shi Tempest: Thunderclap and Chain Lightning. Based on Legends of Azeroth 5.4.8.
class npc_amanishi_tempest : public CreatureScript
{
    public:
        npc_amanishi_tempest() : CreatureScript("npc_amanishi_tempest") { }

        struct npc_amanishi_tempestAI : public ScriptedAI
        {
            npc_amanishi_tempestAI(Creature* creature) : ScriptedAI(creature)
            {
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_ATTACKABLE_1 | UNIT_FLAG_IMMUNE_TO_PC);
            }

            EventMap events;

            void Reset() OVERRIDE { events.Reset(); }

            void EnterCombat(Unit* /*who*/) OVERRIDE
            {
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(5000, 10000));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(6000, 12000));
            }

            void UpdateAI(uint32 diff) OVERRIDE
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    if (eventId == EVENT_THUNDERCLAP)
                    {
                        DoCastAOE(SPELL_THUNDERCLAP);
                        events.ScheduleEvent(eventId, urand(14000, 18000));
                    }
                    else if (eventId == EVENT_CHAIN_LIGHTNING)
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            DoCast(target, SPELL_CHAIN_LIGHTNING);
                        events.ScheduleEvent(eventId, urand(10000, 12000));
                    }
                }
                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const OVERRIDE
        {
            return GetZulAmanAI<npc_amanishi_tempestAI>(creature);
        }
};

// Striking the gong opens the Massive Gate and starts the speed run timer
class go_strange_gong : public GameObjectScript
{
    public:
        go_strange_gong() : GameObjectScript("go_strange_gong") { }

        bool OnGossipHello(Player* /*player*/, GameObject* go) OVERRIDE
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                if (instance->GetData(DATA_ZULAMAN_STATE) == NOT_STARTED)
                    instance->SetData(DATA_ZULAMAN_STATE, IN_PROGRESS);

            return false;
        }
};

void AddSC_zulaman()
{
    new go_strange_gong();
    new npc_amani_lynx();
    new npc_amanishi_tempest();
}
