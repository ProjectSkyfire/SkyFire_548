/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

/* ScriptData
SDName: Boss_Brutallus
SD%Complete: 80
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "MotionMaster.h"
#include "sunwell_plateau.h"

enum Quotes
{
    YELL_INTRO                          = 0,
    YELL_INTRO_BREAK_ICE                = 1,
    YELL_INTRO_CHARGE                   = 2,
    YELL_INTRO_KILL_MADRIGOSA           = 3,
    YELL_INTRO_TAUNT                    = 4,

    YELL_AGGRO                          = 5,
    YELL_KILL                           = 6,
    YELL_LOVE                           = 7,
    YELL_BERSERK                        = 8,
    YELL_DEATH                          = 9,

    YELL_MADR_ICE_BARRIER               = 0,
    YELL_MADR_INTRO                     = 1,
    YELL_MADR_ICE_BLOCK                 = 2,
    YELL_MADR_TRAP                      = 3,
    YELL_MADR_DEATH                     = 4,
};

enum Spells
{
    SPELL_METEOR_SLASH                  = 45150,
    SPELL_BURN                          = 46394,
    SPELL_STOMP                         = 45185,
    SPELL_BERSERK                       = 26662,
    SPELL_DUAL_WIELD                    = 42459,

    SPELL_MADRIGOSA_FREEZE              = 46609,
    SPELL_MADRIGOSA_FROST_BREATH        = 45065,
    SPELL_MADRIGOSA_FROST_BLAST         = 44872,
    SPELL_MADRIGOSA_FROSTBOLT           = 44843,
    SPELL_MADRIGOSA_ENCAPSULATE         = 44883,
    SPELL_BRUTALLUS_CHARGE              = 44884,
    SPELL_BRUTALLUS_FEL_FIREBALL        = 44844,
    SPELL_BRUTALLUS_FLAME_RING          = 44873,
    SPELL_BRUTALLUS_BREAK_ICE           = 46637
};

#define FELMYST 25038

enum IntroActions
{
    ACTION_START_INTRO = 1,
    ACTION_SPAWN_FELMYST = 2
};

class boss_brutallus : public CreatureScript
{
public:
    boss_brutallus() : CreatureScript("boss_brutallus") { }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new boss_brutallusAI(creature);
    }

    struct boss_brutallusAI : public ScriptedAI
    {
        boss_brutallusAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        InstanceScript* instance;

        uint32 SlashTimer;
        uint32 BurnTimer;
        uint32 StompTimer;
        uint32 BerserkTimer;

        bool Enraged;

        void Reset() OVERRIDE
        {
            SlashTimer = 11000;
            StompTimer = 30000;
            BurnTimer = 60000;
            BerserkTimer = 360000;

            Enraged = false;

            DoCast(me, SPELL_DUAL_WIELD, true);

            if (instance && instance->GetData(DATA_BRUTALLUS_EVENT) != DONE)
            {
                instance->SetData(DATA_BRUTALLUS_EVENT, NOT_STARTED);
                if (instance->GetData(DATA_BRUTALLUS_INTRO) != DONE)
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                else
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            }
        }

        void EnterCombat(Unit* /*who*/) OVERRIDE
        {
            Talk(YELL_AGGRO);

            if (instance)
                instance->SetData(DATA_BRUTALLUS_EVENT, IN_PROGRESS);
        }

        void KilledUnit(Unit* /*victim*/) OVERRIDE
        {
            Talk(YELL_KILL);
        }

        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            Talk(YELL_DEATH);

            if (instance)
            {
                instance->SetData(DATA_BRUTALLUS_EVENT, DONE);
                if (Creature* madrigosa = Unit::GetCreature(*me, instance->GetData64(DATA_MADRIGOSA)))
                    madrigosa->AI()->DoAction(ACTION_SPAWN_FELMYST);
                else
                    me->SummonCreature(FELMYST, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 30.0f, me->GetOrientation(), TempSummonType::TEMPSUMMON_MANUAL_DESPAWN, 0);
            }
        }

        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            if (instance && instance->GetData(DATA_BRUTALLUS_INTRO) != DONE)
            {
                if (who && who->GetTypeId() == TypeID::TYPEID_PLAYER && who->IsAlive() && me->IsWithinDistInMap(who, 75.0f))
                {
                    if (Creature* madrigosa = Unit::GetCreature(*me, instance->GetData64(DATA_MADRIGOSA)))
                        madrigosa->AI()->DoAction(ACTION_START_INTRO);
                    else
                    {
                        // Without Madrigosa the intro cannot play; release Brutallus instead of leaving him immune
                        instance->SetData(DATA_BRUTALLUS_INTRO, DONE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                    }
                }
                return;
            }
            ScriptedAI::MoveInLineOfSight(who);
        }

        void AttackStart(Unit* who) OVERRIDE
        {
            if (instance && instance->GetData(DATA_BRUTALLUS_INTRO) != DONE)
                return;
            ScriptedAI::AttackStart(who);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
                return;

            if (SlashTimer <= diff)
            {
                DoCastVictim(SPELL_METEOR_SLASH);
                SlashTimer = 11000;
            } else SlashTimer -= diff;

            if (StompTimer <= diff)
            {
                Talk(YELL_LOVE);
                DoCastVictim(SPELL_STOMP);
                StompTimer = 30000;
            } else StompTimer -= diff;

            if (BurnTimer <= diff)
            {
                std::list<Unit*> targets;
                SelectTargetList(targets, 10, SELECT_TARGET_RANDOM, 100, true);
                for (std::list<Unit*>::const_iterator i = targets.begin(); i != targets.end(); ++i)
                    if (!(*i)->HasAura(SPELL_BURN))
                    {
                        (*i)->CastSpell((*i), SPELL_BURN, true);
                        break;
                    }
                BurnTimer = urand(60000, 180000);
            } else BurnTimer -= diff;

            if (BerserkTimer < diff && !Enraged)
            {
                Talk(YELL_BERSERK);
                DoCast(me, SPELL_BERSERK);
                Enraged = true;
            } else BerserkTimer -= diff;

            DoMeleeAttackIfReady();
        }
    };
};

class npc_madrigosa : public CreatureScript
{
public:
    npc_madrigosa() : CreatureScript("npc_madrigosa") { }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_madrigosaAI(creature);
    }

    struct npc_madrigosaAI : public ScriptedAI
    {
        npc_madrigosaAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()), started(false) { }

        InstanceScript* instance;
        EventMap events;
        bool started;

        void Reset() OVERRIDE
        {
            events.Reset();
            started = instance && instance->GetData(DATA_BRUTALLUS_INTRO) == DONE;
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            if (started)
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetStandState(UNIT_STAND_STATE_DEAD);
            // Hidden until her intro starts, and her body is gone once Brutallus is dead
            if (!started || (instance && instance->GetData(DATA_BRUTALLUS_EVENT) == DONE))
                me->SetVisible(false);
            if (instance && instance->GetData(DATA_BRUTALLUS_EVENT) == DONE && instance->GetData(DATA_FELMYST_EVENT) != DONE)
                events.ScheduleEvent(30, 60000);
        }

        void AttackStart(Unit* /*who*/) OVERRIDE { }
        void MoveInLineOfSight(Unit* /*who*/) OVERRIDE { }

        void DoAction(int32 action) OVERRIDE
        {
            if (!instance)
                return;
            if (action == ACTION_START_INTRO && !started && instance->GetData(DATA_BRUTALLUS_EVENT) != DONE)
            {
                started = true;
                me->setActive(true);
                me->NearTeleportTo(1570.97f, 725.51f, 79.77f, 3.82f);
                me->SetDisableGravity(true);
                me->SetStandState(UNIT_STAND_STATE_STAND);
                events.ScheduleEvent(1, 2000);
            }
            else if (action == ACTION_SPAWN_FELMYST)
            {
                events.CancelEvent(30);
                events.ScheduleEvent(30, 60000);
                me->setActive(true);
            }
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            events.Update(diff);
            while (uint32 eventId = events.ExecuteEvent())
            {
                Creature* brutallus = instance ? Unit::GetCreature(*me, instance->GetData64(DATA_BRUTALLUS)) : NULL;
                switch (eventId)
                {
                    case 1:
                        me->SetVisible(true);
                        if (brutallus)
                        {
                            me->SetTarget(brutallus->GetGUID());
                            brutallus->setActive(true);
                        }
                        me->GetMotionMaster()->MovePoint(1, 1477.94f, 643.22f, 21.21f, false);
                        events.ScheduleEvent(2, 4000);
                        break;
                    case 2:
                        Talk(YELL_MADR_ICE_BARRIER);
                        instance->SetData(DATA_BRUTALLUS_INTRO, IN_PROGRESS);
                        me->CastSpell(me, SPELL_MADRIGOSA_FREEZE, false);
                        events.ScheduleEvent(3, 1000);
                        break;
                    case 3:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                        me->SetDisableGravity(false);
                        me->CastSpell(me, SPELL_MADRIGOSA_FROST_BREATH, false);
                        events.ScheduleEvent(4, 7000);
                        break;
                    case 4: Talk(YELL_MADR_INTRO); events.ScheduleEvent(5, 7000); break;
                    case 5:
                        if (brutallus) brutallus->AI()->Talk(YELL_INTRO);
                        events.ScheduleEvent(6, 5000);
                        break;
                    case 6:
                        if (brutallus) brutallus->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_ONESHOT_ATTACK1H);
                        me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_ONESHOT_ATTACK1H);
                        events.ScheduleEvent(7, 10000);
                        break;
                    case 7:
                        if (brutallus) brutallus->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                        me->SetDisableGravity(true);
                        events.ScheduleEvent(8, 4000);
                        break;
                    case 8:
                        Talk(YELL_MADR_ICE_BLOCK);
                        me->CastSpell(me, SPELL_MADRIGOSA_FROST_BLAST, false);
                        for (uint32 delay = 3000; delay <= 14000; delay += 2000)
                            events.ScheduleEvent(9, delay);
                        events.ScheduleEvent(10, 6000);
                        events.ScheduleEvent(11, 11000);
                        break;
                    case 9: if (brutallus) me->CastSpell(brutallus, SPELL_MADRIGOSA_FROSTBOLT, false); break;
                    case 10: if (brutallus) brutallus->CastSpell(brutallus, SPELL_BRUTALLUS_FLAME_RING, false); break;
                    case 11:
                        if (brutallus)
                        {
                            brutallus->RemoveAllAuras();
                            brutallus->CastSpell(brutallus, SPELL_BRUTALLUS_FEL_FIREBALL, false);
                            brutallus->AI()->Talk(YELL_INTRO_BREAK_ICE);
                        }
                        events.ScheduleEvent(12, 6000);
                        break;
                    case 12:
                        me->SetDisableGravity(false);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                        events.ScheduleEvent(13, 2500);
                        break;
                    case 13:
                        Talk(YELL_MADR_TRAP);
                        me->RemoveAllAuras();
                        me->CastSpell(me, SPELL_MADRIGOSA_ENCAPSULATE, false);
                        events.ScheduleEvent(14, 2000);
                        break;
                    case 14:
                        if (brutallus)
                        {
                            brutallus->SetDisableGravity(true);
                            brutallus->GetMotionMaster()->MovePoint(0, brutallus->GetPositionX(), brutallus->GetPositionY() - 30.0f, brutallus->GetPositionZ() + 15.0f, false);
                        }
                        events.ScheduleEvent(15, 10000);
                        break;
                    case 15:
                        if (brutallus)
                        {
                            brutallus->RemoveAllAuras();
                            brutallus->SetDisableGravity(false);
                            brutallus->GetMotionMaster()->MoveFall();
                            brutallus->AI()->Talk(YELL_INTRO_CHARGE);
                        }
                        events.ScheduleEvent(16, 1400);
                        break;
                    case 16:
                        if (brutallus) brutallus->CastSpell(me, SPELL_BRUTALLUS_CHARGE, true);
                        events.ScheduleEvent(17, 1200);
                        break;
                    case 17:
                        if (brutallus) brutallus->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
                        events.ScheduleEvent(18, 500);
                        break;
                    case 18:
                        Talk(YELL_MADR_DEATH);
                        me->SetStandState(UNIT_STAND_STATE_DEAD);
                        events.ScheduleEvent(19, 6000);
                        break;
                    case 19:
                        if (brutallus) brutallus->AI()->Talk(YELL_INTRO_KILL_MADRIGOSA);
                        events.ScheduleEvent(20, 7000);
                        break;
                    case 20:
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        if (brutallus)
                        {
                            brutallus->AI()->Talk(YELL_INTRO_TAUNT);
                            brutallus->CastSpell(brutallus, SPELL_BRUTALLUS_BREAK_ICE, false);
                        }
                        events.ScheduleEvent(21, 4000);
                        break;
                    case 21:
                        instance->SetData(DATA_BRUTALLUS_INTRO, DONE);
                        if (brutallus)
                        {
                            brutallus->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            brutallus->SetFullHealth();
                            brutallus->AI()->EnterEvadeMode();
                            brutallus->setActive(false);
                        }
                        me->setActive(false);
                        break;
                    case 30:
                        if (instance && instance->GetData(DATA_FELMYST_EVENT) != DONE && !Unit::GetCreature(*me, instance->GetData64(DATA_FELMYST)))
                            me->SummonCreature(FELMYST, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 30.0f, me->GetOrientation(), TempSummonType::TEMPSUMMON_MANUAL_DESPAWN, 0);
                        me->setActive(false);
                        break;
                }
            }
        }
    };
};

void AddSC_boss_brutallus()
{
    new boss_brutallus();
    new npc_madrigosa();
}
