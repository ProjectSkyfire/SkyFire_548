/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "ScriptMgr.h"
#include "GameEventMgr.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "blackrock_caverns.h"

enum CorlaTexts
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_EVOLUTION_COMPLETE      = 2,
    SAY_DEATH                   = 3,
    SAY_ANNOUNCE_ZEALOT_EVOLVED = 4
};

enum CorlaSpells
{
    // Corla
    SPELL_EVOLUTION                     = 75610,
    SPELL_DRAIN_ESSENCE                 = 75645,
    SPELL_AURA_OF_ACCELERATION          = 75817,
    SPELL_DARK_COMMAND                  = 75823,
    SPELL_TWILIGHT_EVOLUTION            = 75732,
    SPELL_WEAR_CHRISTMAS_HAT_RED_SELF   = 61400,

    // Twilight Zealot
    SPELL_KNEELING_SUPPLICATION         = 75608,
    SPELL_NETHER_BEAM_PERIODIC          = 75706,
    SPELL_NETHER_BEAM_VISUAL            = 75677,
    SPELL_EVOLUTION_STACKS              = 75697,
    SPELL_GRIEVOUS_WHIRL                = 76524,
    SPELL_SHADOW_STRIKE                 = 82362,
    SPELL_INVISIBILITY_AND_STEALTH_DETECTION = 18950,
    SPELL_FORCE_BLAST                   = 76522,
    SPELL_GRAVITY_STRIKE                = 76561
};

enum CorlaEvents
{
    // Corla
    EVENT_DRAIN_ESSENCE = 1,
    EVENT_EVOLUTION,
    EVENT_DARK_COMMAND,

    // Twilight Zealot
    EVENT_GRIEVOUS_WHIRL,
    EVENT_SHADOW_STRIKE,
    EVENT_INVISIBILITY_AND_STEALTH_DETECTION,
    EVENT_GRAVITY_STRIKE,
    EVENT_FORCE_BLAST
};

enum CorlaPhases
{
    PHASE_OUT_OF_COMBAT = 1,
    PHASE_IN_COMBAT     = 2
};

enum CorlaActions
{
    ACTION_START_EVOLUTION = 0,
    ACTION_EVOLVE
};

enum CorlaMisc
{
    DATA_ARRESTED_DEVELOPMENT       = 0,

    GAME_EVENT_WINTER_VEIL          = 2,
    SPELL_VISUAL_KIT_EVOLUTION_WARNING = 16957,
    EVOLUTION_WARNING_STACKS        = 75,
    ZEALOTS_NORMAL                  = 2,
    ZEALOTS_HEROIC                  = 3
};

Position const TwilightZealotSummonPositions[ZEALOTS_HEROIC] =
{
    { 585.0278f, 982.8993f, 155.4369f, 1.500983f },
    { 561.9618f, 983.0191f, 155.4369f, 1.553343f },
    { 573.4844f, 978.5851f, 155.4369f, 1.570796f }  // heroic only
};

struct boss_corla_herald_of_twilight : public BossAI
{
    boss_corla_herald_of_twilight(Creature* creature) : BossAI(creature, DATA_CORLA_HERALD_OF_TWILIGHT), _killedZealots(0) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _killedZealots = 0;
        ClearAuras();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        // The zealots are put there once, a wipe only resets them (they are summoned until the boss dies)
        summons.DespawnAll();
        for (uint8 i = 0; i < (IsHeroic() ? ZEALOTS_HEROIC : ZEALOTS_NORMAL); ++i)
            me->SummonCreature(NPC_TWILIGHT_ZEALOT, TwilightZealotSummonPositions[i], TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);

        if (sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL))
            DoCast(me, SPELL_WEAR_CHRISTMAS_HAT_RED_SELF, true);

        events.SetPhase(PHASE_OUT_OF_COMBAT);
        events.ScheduleEvent(EVENT_DRAIN_ESSENCE, 1000, 0, PHASE_OUT_OF_COMBAT);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(SAY_AGGRO);
        me->InterruptNonMeleeSpells(false);
        DoCast(me, SPELL_AURA_OF_ACCELERATION);

        events.SetPhase(PHASE_IN_COMBAT);
        events.ScheduleEvent(EVENT_DARK_COMMAND, 24000, 0, PHASE_IN_COMBAT);

        for (uint64 guid : summons)
            if (Creature* zealot = Unit::GetCreature(*me, guid))
                if (zealot->IsAIEnabled)
                    zealot->AI()->DoAction(ACTION_START_EVOLUTION);
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        ClearAuras();
        BossAI::EnterEvadeMode();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH);
        ClearAuras();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) OVERRIDE
    {
        ++_killedZealots;
    }

    uint32 GetData(uint32 type) const OVERRIDE
    {
        if (type == DATA_ARRESTED_DEVELOPMENT)
            return _killedZealots >= ZEALOTS_HEROIC ? 1 : 0;

        return 0;
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        bool inCombat = !events.IsInPhase(PHASE_OUT_OF_COMBAT);

        if (inCombat && !UpdateVictim())
            return;

        events.Update(diff);

        if (inCombat && me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DRAIN_ESSENCE:
                    DoCast(me, SPELL_DRAIN_ESSENCE);
                    events.ScheduleEvent(EVENT_DRAIN_ESSENCE, 19000, 0, PHASE_OUT_OF_COMBAT);
                    events.ScheduleEvent(EVENT_EVOLUTION, 17000, 0, PHASE_OUT_OF_COMBAT);
                    break;
                case EVENT_EVOLUTION:
                    me->InterruptNonMeleeSpells(false);
                    DoCast(me, SPELL_EVOLUTION);
                    break;
                case EVENT_DARK_COMMAND:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                        DoCast(target, SPELL_DARK_COMMAND);
                    events.ScheduleEvent(EVENT_DARK_COMMAND, urand(23000, 28000), 0, PHASE_IN_COMBAT);
                    break;
                default:
                    break;
            }
        }

        if (inCombat)
            DoMeleeAttackIfReady();
    }

private:
    void ClearAuras()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DARK_COMMAND);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_EVOLUTION_STACKS);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TWILIGHT_EVOLUTION);
    }

    uint8 _killedZealots;
};

struct npc_corla_twilight_zealot : public ScriptedAI
{
    explicit npc_corla_twilight_zealot(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode() OVERRIDE { }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* corla = instance->GetCreature(DATA_CORLA_HERALD_OF_TWILIGHT))
                if (!corla->IsInCombat() && corla->IsAIEnabled)
                    corla->AI()->DoZoneInCombat();
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        DoCast(me, SPELL_KNEELING_SUPPLICATION, true);
    }

    void DoAction(int32 action) OVERRIDE
    {
        switch (action)
        {
            case ACTION_START_EVOLUTION:
                DoCast(me, SPELL_NETHER_BEAM_PERIODIC, true);
                break;
            case ACTION_EVOLVE:
                me->RemoveAllAuras();
                me->SetReactState(REACT_AGGRESSIVE);
                me->UpdateEntry(NPC_EVOLVED_TWILIGHT_ZEALOT);
                DoZoneInCombat();
                _events.ScheduleEvent(EVENT_GRIEVOUS_WHIRL, 1);
                _events.ScheduleEvent(EVENT_SHADOW_STRIKE, 50);
                _events.ScheduleEvent(EVENT_INVISIBILITY_AND_STEALTH_DETECTION, 2000);
                _events.ScheduleEvent(EVENT_FORCE_BLAST, 2000);
                _events.ScheduleEvent(EVENT_GRAVITY_STRIKE, 3000);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GRIEVOUS_WHIRL:
                    DoCast(me, SPELL_GRIEVOUS_WHIRL);
                    _events.ScheduleEvent(EVENT_GRIEVOUS_WHIRL, urand(16000, 19000));
                    break;
                case EVENT_SHADOW_STRIKE:
                    DoCastVictim(SPELL_SHADOW_STRIKE);
                    _events.ScheduleEvent(EVENT_SHADOW_STRIKE, urand(14000, 17000));
                    break;
                case EVENT_INVISIBILITY_AND_STEALTH_DETECTION:
                    DoCast(me, SPELL_INVISIBILITY_AND_STEALTH_DETECTION, true);
                    break;
                case EVENT_FORCE_BLAST:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_FORCE_BLAST);
                    _events.ScheduleEvent(EVENT_FORCE_BLAST, urand(14000, 17000));
                    break;
                case EVENT_GRAVITY_STRIKE:
                    DoCastVictim(SPELL_GRAVITY_STRIKE);
                    _events.ScheduleEvent(EVENT_GRAVITY_STRIKE, urand(10000, 11000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// The beam of a zealot goes to the closest one in front of it, a beam that finds nobody feeds the zealot itself
class spell_corla_nether_beam : public SpellScript
{
    PrepareSpellScript(spell_corla_nether_beam);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (targets.empty())
        {
            ApplyStacks(caster);
            return;
        }

        if (targets.size() > 1)
        {
            targets.sort(Skyfire::ObjectDistanceOrderPred(caster, true));
            targets.resize(1);
        }
    }

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        ApplyStacks(GetHitUnit());
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_corla_nether_beam::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_corla_nether_beam::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }

private:
    // The heroic beam gives two stacks
    void ApplyStacks(Unit* target)
    {
        target->CastSpell(target, SPELL_NETHER_BEAM_VISUAL, true);
        target->CastSpell(target, SPELL_EVOLUTION_STACKS, true);

        if (target->GetMap()->IsHeroic())
            target->CastSpell(target, SPELL_EVOLUTION_STACKS, true);

        if (Aura const* aura = target->GetAura(SPELL_EVOLUTION_STACKS))
            if (aura->GetStackAmount() >= EVOLUTION_WARNING_STACKS)
                target->SendPlaySpellVisualKit(SPELL_VISUAL_KIT_EVOLUTION_WARNING, 0, 0);
    }
};

// A zealot or a player that has taken all the stacks evolves
class spell_corla_evolution : public SpellScript
{
    PrepareSpellScript(spell_corla_evolution);

    void HandleEvolve()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        Aura* aura = target->GetAura(GetSpellInfo()->Id);
        if (!aura || aura->GetStackAmount() < GetSpellInfo()->StackAmount)
            return;

        if (InstanceScript* instance = target->GetInstanceScript())
        {
            if (Creature* corla = instance->GetCreature(DATA_CORLA_HERALD_OF_TWILIGHT))
            {
                if (corla->IsAIEnabled)
                    corla->AI()->Talk(SAY_EVOLUTION_COMPLETE);

                if (Creature* creature = target->ToCreature())
                {
                    if (creature->IsAIEnabled)
                    {
                        if (corla->IsAIEnabled)
                            corla->AI()->Talk(SAY_ANNOUNCE_ZEALOT_EVOLVED);
                        creature->AI()->DoAction(ACTION_EVOLVE);
                    }
                }
                else if (target->GetTypeId() == TypeID::TYPEID_PLAYER)
                    corla->CastSpell(target, SPELL_TWILIGHT_EVOLUTION, true);
            }
        }

        aura->Remove();
    }

    void Register() OVERRIDE
    {
        AfterHit += SpellHitFn(spell_corla_evolution::HandleEvolve);
    }
};

// The wound stops once the target is healed up
class spell_corla_grievous_whirl : public AuraScript
{
    PrepareAuraScript(spell_corla_grievous_whirl);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
    {
        if (GetTarget()->GetHealth() == GetTarget()->GetMaxHealth())
            aurEff->GetBase()->Remove();
    }

    void Register() OVERRIDE
    {
        OnEffectProc += AuraEffectProcFn(spell_corla_grievous_whirl::HandleProc, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

class achievement_arrested_development : public AchievementCriteriaScript
{
public:
    achievement_arrested_development() : AchievementCriteriaScript("achievement_arrested_development") { }

    bool OnCheck(Player* /*source*/, Unit* target) OVERRIDE
    {
        if (!target || !target->ToCreature() || !target->ToCreature()->IsAIEnabled)
            return false;

        return target->ToCreature()->AI()->GetData(DATA_ARRESTED_DEVELOPMENT) != 0;
    }
};

void AddSC_boss_corla_herald_of_twilight()
{
    RegisterCreatureAI(boss_corla_herald_of_twilight);
    RegisterCreatureAI(npc_corla_twilight_zealot);
    RegisterSpellScript(spell_corla_nether_beam);
    RegisterSpellScript(spell_corla_evolution);
    RegisterAuraScript(spell_corla_grievous_whirl);
    RegisterAchievementCriteriaScript(achievement_arrested_development);
}
