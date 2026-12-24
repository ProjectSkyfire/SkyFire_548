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
#include "InstanceScript.h"
#include "Map.h"
#include "PassiveAI.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "blackrock_caverns.h"

enum RomoggTexts
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_CHAINS_OF_WOE           = 2,
    SAY_DEATH                   = 3,
    SAY_EMOTE_CALL_FOR_HELP     = 4,
    SAY_ANNOUNCE_SKULLCRACKER   = 5
};

enum RomoggSpells
{
    // Rom'ogg Bonecrusher
    SPELL_CALL_FOR_HELP             = 82137,
    SPELL_CHAINS_OF_WOE             = 75539,
    SPELL_QUAKE                     = 75272,
    SPELL_THE_SKULLCRACKER          = 75543,
    SPELL_WOUNDING_STRIKE           = 75571,

    // Chains of Woe
    SPELL_CHAINS_OF_WOE_TELEPORT    = 75437,
    SPELL_CHAINS_OF_WOE_CHANNELED   = 75441
};

enum RomoggEvents
{
    EVENT_CHAINS_OF_WOE = 1,
    EVENT_SKULLCRACKER,
    EVENT_QUAKE,
    EVENT_WOUNDING_STRIKE
};

enum RomoggMisc
{
    DATA_CRUSHING_BONES_AND_CRACKING_SKULLS = 0,

    MODEL_INVISIBLE                 = 38330,
    ANGERED_EARTH_CORPSE_DELAY      = 5,
    ANGERED_EARTH_ATTACK_DELAY      = 500,
    ANGERED_EARTH_KILLS_NEEDED      = 10,
    CHAINS_OF_WOE_REDIRECT_Z        = 16   // tenths of a yard
};

struct boss_romogg_bonecrusher : public BossAI
{
    boss_romogg_bonecrusher(Creature* creature) : BossAI(creature, DATA_ROMOGG_BONECRUSHER), _killedElementals(0) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _killedElementals = 0;
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(SAY_AGGRO);
        Talk(SAY_EMOTE_CALL_FOR_HELP);
        DoCast(me, SPELL_CALL_FOR_HELP);

        events.ScheduleEvent(EVENT_WOUNDING_STRIKE, 16000);
        events.ScheduleEvent(EVENT_QUAKE, 24000);
        events.ScheduleEvent(EVENT_CHAINS_OF_WOE, 30000);
    }

    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetTypeId() == TypeID::TYPEID_PLAYER)
            Talk(SAY_SLAY);
        else if (victim->GetEntry() == NPC_ANGERED_EARTH)  // the Skullcracker kills them
            ++_killedElementals;
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        Talk(SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void EnterEvadeMode() OVERRIDE
    {
        summons.DespawnAll();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode();
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        summons.Summon(summon);  // not BossAI::JustSummoned, which would pull the helper into the fight at once

        if (summon->GetEntry() == NPC_ANGERED_EARTH)
        {
            summon->SetReactState(REACT_PASSIVE);
            summon->SetCorpseDelay(ANGERED_EARTH_CORPSE_DELAY);
            summon->m_Events.AddEvent(new BlackrockCavernsAttackStartEvent(summon), summon->m_Events.CalculateTime(ANGERED_EARTH_ATTACK_DELAY));
        }
    }

    uint32 GetData(uint32 type) const OVERRIDE
    {
        if (type == DATA_CRUSHING_BONES_AND_CRACKING_SKULLS)
            return _killedElementals >= ANGERED_EARTH_KILLS_NEEDED ? 1 : 0;

        return 0;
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
            switch (eventId)
            {
                case EVENT_CHAINS_OF_WOE:
                    Talk(SAY_CHAINS_OF_WOE);
                    me->AttackStop();
                    me->SetReactState(REACT_PASSIVE);
                    DoCast(me, SPELL_CHAINS_OF_WOE);
                    events.ScheduleEvent(EVENT_SKULLCRACKER, 3000);
                    events.ScheduleEvent(EVENT_CHAINS_OF_WOE, 35000);
                    break;
                case EVENT_SKULLCRACKER:
                    Talk(SAY_ANNOUNCE_SKULLCRACKER);
                    DoCast(me, SPELL_THE_SKULLCRACKER);
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_QUAKE:
                    DoCast(me, SPELL_QUAKE);
                    events.ScheduleEvent(EVENT_QUAKE, 24000);
                    break;
                case EVENT_WOUNDING_STRIKE:
                    DoCastVictim(SPELL_WOUNDING_STRIKE);
                    events.ScheduleEvent(EVENT_WOUNDING_STRIKE, urand(13000, 14000));
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint8 _killedElementals;
};

// The stalker that holds the party during the Skullcracker
struct npc_romogg_chains_of_woe : public NullCreatureAI
{
    explicit npc_romogg_chains_of_woe(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        me->SetDisplayId(MODEL_INVISIBLE);
        DoCast(me, SPELL_CHAINS_OF_WOE_TELEPORT, true);
        DoCast(me, SPELL_CHAINS_OF_WOE_CHANNELED, true);
    }
};

// The helpers of the boss spells cast the spell that the effect names (the base points)
class spell_romogg_cast_basepoints_on_target : public SpellScript
{
    PrepareSpellScript(spell_romogg_cast_basepoints_on_target);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        GetHitUnit()->CastSpell(GetHitUnit(), GetSpellInfo()->Effects[effIndex].BasePoints, true);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_cast_basepoints_on_target::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// The Chains of Woe 75539 stalker stands a bit above the ground
class spell_romogg_chains_of_woe : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe);

    void SetDest(SpellDestination& dest)
    {
        dest._position.m_positionZ += float(CHAINS_OF_WOE_REDIRECT_Z) / 10.0f;
    }

    void Register() OVERRIDE
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_romogg_chains_of_woe::SetDest, EFFECT_0, TARGET_DEST_CASTER_FRONT);
    }
};

// 75437 pulls every player to the stalker (the teleport spell 75464 of the base points)
class spell_romogg_chains_of_woe_teleport : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe_teleport);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        if (Unit* caster = GetCaster())
            GetHitUnit()->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_chains_of_woe_teleport::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 82189 roots every player the stalker holds (82192 of the base points)
class spell_romogg_chains_of_woe_root : public SpellScript
{
    PrepareSpellScript(spell_romogg_chains_of_woe_root);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        GetHitUnit()->CastSpell(GetHitUnit(), GetSpellInfo()->Effects[effIndex].BasePoints, true);
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_chains_of_woe_root::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// The shout for help brings the Twilight in the room into the fight
class spell_romogg_call_for_help : public SpellScript
{
    PrepareSpellScript(spell_romogg_call_for_help);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Creature* creature = GetHitCreature())
            if (creature->IsAIEnabled)
                creature->AI()->DoZoneInCombat();
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_romogg_call_for_help::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

class achievement_crushing_bones_and_cracking_skulls : public AchievementCriteriaScript
{
public:
    achievement_crushing_bones_and_cracking_skulls() : AchievementCriteriaScript("achievement_crushing_bones_and_cracking_skulls") { }

    bool OnCheck(Player* /*source*/, Unit* target) OVERRIDE
    {
        if (!target || !target->ToCreature() || !target->ToCreature()->IsAIEnabled)
            return false;

        return target->ToCreature()->AI()->GetData(DATA_CRUSHING_BONES_AND_CRACKING_SKULLS) != 0;
    }
};

void AddSC_boss_romogg_bonecrusher()
{
    RegisterCreatureAI(boss_romogg_bonecrusher);
    RegisterCreatureAI(npc_romogg_chains_of_woe);
    RegisterSpellScript(spell_romogg_cast_basepoints_on_target);
    RegisterSpellScript(spell_romogg_chains_of_woe);
    RegisterSpellScript(spell_romogg_chains_of_woe_teleport);
    RegisterSpellScript(spell_romogg_chains_of_woe_root);
    RegisterSpellScript(spell_romogg_call_for_help);
    RegisterAchievementCriteriaScript(achievement_crushing_bones_and_cracking_skulls);
}
