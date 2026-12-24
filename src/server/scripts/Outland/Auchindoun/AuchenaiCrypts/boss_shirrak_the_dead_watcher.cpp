/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

/* ScriptData
Name: Boss_Shirrak_the_dead_watcher
%Complete: 80
Comment: InhibitMagic should stack slower far from the boss, proper Visual for Focus Fire, heroic implemented
Category: Auchindoun, Auchenai Crypts
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "SpellScript.h"

enum Spells
{
    SPELL_INHIBITMAGIC          = 32264,
    SPELL_ATTRACTMAGIC          = 32265,
    SPELL_CARNIVOROUSBITE       = 36383,
    SPELL_CARNIVOROUSBITE_H     = 39382,

    SPELL_FIERY_BLAST           = 32302,

    SPELL_FOCUS_FIRE_VISUAL     = 32286,
    SPELL_FOCUS_CAST            = 32300,
    SPELL_POSSESS_INSTANT       = 32830,
    SPELL_POSSESS_CHANNELED     = 33401
};

enum Say
{
    EMOTE_FOCUSED               = 0
};

enum Creatures
{
    NPC_FOCUS_FIRE            = 18374
};

class boss_shirrak_the_dead_watcher : public CreatureScript
{
public:
    boss_shirrak_the_dead_watcher() : CreatureScript("boss_shirrak_the_dead_watcher") { }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new boss_shirrak_the_dead_watcherAI(creature);
    }

    struct boss_shirrak_the_dead_watcherAI : public ScriptedAI
    {
        boss_shirrak_the_dead_watcherAI(Creature* creature) : ScriptedAI(creature)
        {
        }

        uint32 Inhibitmagic_Timer;
        uint32 Attractmagic_Timer;
        uint32 Carnivorousbite_Timer;
        uint32 FocusFire_Timer;

        uint64 FocusFireGUID;
        uint32 FocusCastTimer;
        uint8 FocusCasts;

        void Reset() OVERRIDE
        {
            Inhibitmagic_Timer = 0;
            Attractmagic_Timer = 28000;
            Carnivorousbite_Timer = 10000;
            FocusFire_Timer = 17000;
            FocusFireGUID = 0;
            FocusCastTimer = 0;
            FocusCasts = 0;
        }

        void EnterCombat(Unit* /*who*/) OVERRIDE
        { }

        void JustSummoned(Creature* summoned) OVERRIDE
        {
            if (summoned && summoned->GetEntry() == NPC_FOCUS_FIRE)
            {
                summoned->CastSpell(summoned, SPELL_FOCUS_FIRE_VISUAL, true);
                FocusFireGUID = summoned->GetGUID();
                summoned->setFaction(me->getFaction());
                summoned->SetLevel(me->getLevel());
                summoned->AddUnitState(UNIT_STATE_ROOT);

            }
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spell) OVERRIDE
        {
            if (spell->Id == SPELL_FOCUS_CAST)
                target->CastSpell(target, SPELL_FIERY_BLAST, false);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (FocusCasts)
            {
                if (FocusCastTimer <= diff)
                {
                    if (Unit* focus = Unit::GetUnit(*me, FocusFireGUID))
                        me->CastSpell(focus, SPELL_FOCUS_CAST, true);
                    --FocusCasts;
                    FocusCastTimer = 500;
                }
                else
                    FocusCastTimer -= diff;
            }

            //Inhibitmagic_Timer
            if (Inhibitmagic_Timer <= diff)
            {
                float dist;
                Map* map = me->GetMap();
                Map::PlayerList const &PlayerList = map->GetPlayers();
                for (Map::PlayerList::const_iterator i = PlayerList.begin(); i != PlayerList.end(); ++i)
                    if (Player* i_pl = i->GetSource())
                        if (i_pl->IsAlive() && (dist = i_pl->IsWithinDist(me, 45)))
                        {
                            i_pl->RemoveAurasDueToSpell(SPELL_INHIBITMAGIC);
                            me->AddAura(SPELL_INHIBITMAGIC, i_pl);
                            if (dist < 35)
                                me->AddAura(SPELL_INHIBITMAGIC, i_pl);
                            if (dist < 25)
                                me->AddAura(SPELL_INHIBITMAGIC, i_pl);
                            if (dist < 15)
                                me->AddAura(SPELL_INHIBITMAGIC, i_pl);
                        }
                Inhibitmagic_Timer = 3000+(rand()%1000);
            } else Inhibitmagic_Timer -= diff;

            //Return since we have no target
            if (!UpdateVictim())
                return;

            //Attractmagic_Timer
            if (Attractmagic_Timer <= diff)
            {
                DoCast(me, SPELL_ATTRACTMAGIC);
                Attractmagic_Timer = 30000;
                Carnivorousbite_Timer = 1500;
            } else Attractmagic_Timer -= diff;

            //Carnivorousbite_Timer
            if (Carnivorousbite_Timer <= diff)
            {
                DoCast(me, DUNGEON_MODE(SPELL_CARNIVOROUSBITE, SPELL_CARNIVOROUSBITE_H));
                Carnivorousbite_Timer = 10000;
            } else Carnivorousbite_Timer -= diff;

            //FocusFire_Timer
            if (FocusFire_Timer <= diff)
            {
                // Summon Focus Fire & Emote
                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1);
                if (target && target->GetTypeId() == TypeID::TYPEID_PLAYER && target->IsAlive())
                {
                    me->SummonCreature(NPC_FOCUS_FIRE, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 7000);
                    FocusCastTimer = 3000;
                    FocusCasts = 3;
                    Talk(EMOTE_FOCUSED, target);
                }
                FocusFire_Timer = 15000+(rand()%5000);
            } else FocusFire_Timer -= diff;

            DoMeleeAttackIfReady();
        }
    };
};

class npc_focus_fire : public CreatureScript
{
public:
    npc_focus_fire() : CreatureScript("npc_focus_fire") { }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_focus_fireAI(creature);
    }

    struct npc_focus_fireAI : public ScriptedAI
    {
        npc_focus_fireAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 FieryBlast_Timer;
        bool fiery1, fiery2;

        void Reset() OVERRIDE
        {
            FieryBlast_Timer = 3000+(rand()%1000);
            fiery1 = fiery2 = true;
        }

        void EnterCombat(Unit* /*who*/) OVERRIDE
        { }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            //Return since we have no target
            if (!UpdateVictim())
                return;

            //FieryBlast_Timer
            if (fiery2 && FieryBlast_Timer <= diff)
            {
                DoCast(me, SPELL_FIERY_BLAST);

                if (fiery1) fiery1 = false;
                else if (fiery2) fiery2 = false;

                FieryBlast_Timer = 1000;
            } else FieryBlast_Timer -= diff;

            DoMeleeAttackIfReady();
        }
    };
};

class spell_auchenai_possess : public AuraScript
{
    PrepareAuraScript(spell_auchenai_possess);

    void OnRemove(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            if (Unit* caster = GetCaster())
                if (Unit* target = GetTarget())
                    caster->CastSpell(target, SPELL_POSSESS_INSTANT, true);
    }

    void CalcPeriodic(AuraEffect const* /*effect*/, bool& periodic, int32& amplitude)
    {
        periodic = true;
        amplitude = 2000;
    }

    void Update(AuraEffect* /*effect*/)
    {
        if (Unit* owner = GetUnitOwner())
            if (owner->GetHealthPct() <= 50.0f)
                SetDuration(0);
    }

    void Register() OVERRIDE
    {
        if (m_scriptSpellId == SPELL_POSSESS_CHANNELED)
            OnEffectRemove += AuraEffectRemoveFn(spell_auchenai_possess::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        else
        {
            DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_auchenai_possess::CalcPeriodic, EFFECT_0, SPELL_AURA_MOD_CHARM);
            OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_auchenai_possess::Update, EFFECT_0, SPELL_AURA_MOD_CHARM);
        }
    }
};

void AddSC_boss_shirrak_the_dead_watcher()
{
    new boss_shirrak_the_dead_watcher();
    new npc_focus_fire();
    RegisterAuraScript(spell_auchenai_possess);
}
