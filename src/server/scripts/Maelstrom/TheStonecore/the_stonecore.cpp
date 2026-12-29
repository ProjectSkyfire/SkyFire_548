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
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "the_stonecore.h"

enum MillhouseTexts
{
    SAY_MILLHOUSE_EVENT_1   = 0,
    SAY_MILLHOUSE_EVENT_2   = 1
};

enum MillhouseSpells
{
    SPELL_SHADOW_BOLT                       = 81439,
    SPELL_FROSTBOLT_VOLLEY                  = 81440,
    SPELL_SHADOWFURY                        = 81441,
    SPELL_FEAR                              = 81442,
    SPELL_CLEAR_ALL_DEBUFFS                 = 34098,
    SPELL_BLUR                              = 81216,
    SPELL_TIGULE_AND_FORORS_SPECIAL_BLEND   = 81220,
    SPELL_IMPENDING_DOOM                    = 86838,
    SPELL_IMPENDING_DOOM_CHANNEL            = 86830
};

enum MillhouseEvents
{
    EVENT_FROSTBOLT_VOLLEY = 1,
    EVENT_SHADOWFURY,
    EVENT_FEAR,
    EVENT_SHADOW_BOLT,
    EVENT_CAST_IMPENDING_DOOM,
    EVENT_INTERRUPT_IMPENDING_DOOM,
    EVENT_RUN_AWAY
};

enum MillhousePoints
{
    POINT_MILLHOUSE_GROUP_2 = 1,
    POINT_MILLHOUSE_GROUP_3,
    POINT_MILLHOUSE_GROUP_4
};

enum MillhouseMisc
{
    // Millhouse flees at half health, three times; the fourth stand is the last
    MILLHOUSE_FLEE_HEALTH_PCT   = 50,
    MILLHOUSE_FLEE_COUNT        = 3
};

// The three places Millhouse Manastorm runs to; each one has a pack waiting
Position const MillhousePointGroup2 = { 977.3045f, 895.2347f, 306.3298f, 0.0f };
Position const MillhousePointGroup3 = { 1049.823f, 871.4349f, 295.006f, 0.0f };
Position const MillhousePointGroup4 = { 1149.04f, 884.431f, 284.9406f, 0.0f };

// The quest giver's friend runs away from the party three times; at the last pack he tries to doom everyone, and Corborus ends it
struct npc_sc_millhouse_manastorm : public ScriptedAI
{
    explicit npc_sc_millhouse_manastorm(Creature* creature) : ScriptedAI(creature), _fleeCounter(0) { }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_SHADOWFURY, 3000);
        _events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, 5000);
        _events.ScheduleEvent(EVENT_FEAR, 8000);
        _events.ScheduleEvent(EVENT_SHADOW_BOLT, 1);
    }

    void AttackStart(Unit* who) OVERRIDE
    {
        if (!me->HasAura(SPELL_TIGULE_AND_FORORS_SPECIAL_BLEND))
            ScriptedAI::AttackStart(who);
    }

    void EnterEvadeMode() OVERRIDE
    {
        _EnterEvadeMode();
        me->GetMotionMaster()->MoveTargetedHome();

        if (_fleeCounter != MILLHOUSE_FLEE_COUNT)
            DoCast(me, SPELL_TIGULE_AND_FORORS_SPECIAL_BLEND, true);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        // He cannot be killed: at half health he blurs away to the next pack
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;

        if (!me->HealthBelowPctDamaged(MILLHOUSE_FLEE_HEALTH_PCT, damage))
            return;

        if (_fleeCounter > MILLHOUSE_FLEE_COUNT || me->HasAura(SPELL_BLUR))
            return;

        _events.Reset();
        me->InterruptNonMeleeSpells(true);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        DoCast(me, SPELL_CLEAR_ALL_DEBUFFS, true);
        DoCast(me, SPELL_BLUR, true);

        if (_fleeCounter != 2)
            Talk(SAY_MILLHOUSE_EVENT_1);

        _events.ScheduleEvent(EVENT_RUN_AWAY, 2000);
        ++_fleeCounter;
    }

    void MovementInform(uint32 type, uint32 pointId) OVERRIDE
    {
        if (type != POINT_MOTION_TYPE)
            return;

        switch (pointId)
        {
            case POINT_MILLHOUSE_GROUP_2:
                me->SetReactState(REACT_AGGRESSIVE);
                if (Creature* worldTrigger = me->FindNearestCreature(NPC_WORLD_TRIGGER, 200.0f))
                    me->SetFacingToObject(worldTrigger);
                break;
            case POINT_MILLHOUSE_GROUP_3:
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetOrientation(5.931499f);
                break;
            case POINT_MILLHOUSE_GROUP_4:
                me->SetOrientation(3.455752f);
                Talk(SAY_MILLHOUSE_EVENT_2);
                _events.ScheduleEvent(EVENT_CAST_IMPENDING_DOOM, 1000);
                break;
            default:
                return;
        }

        // The place he reached is his new home: the next stand starts from here
        me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
        EnterEvadeMode();
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        // While he waits for the party (aggressive, not fighting) the events do not run
        if (!UpdateVictim() && me->GetReactState() == REACT_AGGRESSIVE)
            return;

        _events.Update(diff);

        // Impending Doom is the one cast the interrupt event may cut short
        if (me->HasUnitState(UNIT_STATE_CASTING) && !me->FindCurrentSpellBySpellId(SPELL_IMPENDING_DOOM_CHANNEL))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FROSTBOLT_VOLLEY:
                    DoCastAOE(SPELL_FROSTBOLT_VOLLEY);
                    _events.ScheduleEvent(EVENT_FROSTBOLT_VOLLEY, 7000);
                    break;
                case EVENT_SHADOWFURY:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_SHADOWFURY);
                    _events.ScheduleEvent(EVENT_SHADOWFURY, 7000);
                    break;
                case EVENT_FEAR:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_FEAR);
                    _events.ScheduleEvent(EVENT_FEAR, 18000);
                    break;
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    _events.ScheduleEvent(EVENT_SHADOW_BOLT, 2000);
                    break;
                case EVENT_CAST_IMPENDING_DOOM:
                    DoCast(me, SPELL_IMPENDING_DOOM, true);
                    DoCast(me, SPELL_IMPENDING_DOOM_CHANNEL);
                    _events.ScheduleEvent(EVENT_INTERRUPT_IMPENDING_DOOM, urand(15000, 20000));
                    break;
                case EVENT_INTERRUPT_IMPENDING_DOOM:
                    me->InterruptNonMeleeSpells(true);
                    me->RemoveAllAuras();
                    me->HandleEmoteCommand(EMOTE_ONESHOT_KNOCKDOWN);
                    _events.ScheduleEvent(EVENT_CAST_IMPENDING_DOOM, 3000);
                    break;
                case EVENT_RUN_AWAY:
                    if (_fleeCounter == 1)
                        me->GetMotionMaster()->MovePoint(POINT_MILLHOUSE_GROUP_2, MillhousePointGroup2);
                    else if (_fleeCounter == 2)
                        me->GetMotionMaster()->MovePoint(POINT_MILLHOUSE_GROUP_3, MillhousePointGroup3);
                    else if (_fleeCounter == MILLHOUSE_FLEE_COUNT)
                        me->GetMotionMaster()->MovePoint(POINT_MILLHOUSE_GROUP_4, MillhousePointGroup4);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    uint8 _fleeCounter;
};

// Quake does not touch anyone who is in the air when it lands
class spell_sc_quake : public SpellScript
{
    PrepareSpellScript(spell_sc_quake);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return unit && (unit->HasUnitMovementFlag(MOVEMENTFLAG_FALLING) || unit->HasUnitMovementFlag(MOVEMENTFLAG_FALLING_FAR) ||
                unit->HasUnitMovementFlag(MOVEMENTFLAG_PITCH_UP));
        });
    }

    void Register() OVERRIDE
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sc_quake::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// Corborus breaks through the wall when the party gets to the last pack
class at_sc_corborus_intro : public AreaTriggerScript
{
public:
    at_sc_corborus_intro() : AreaTriggerScript("at_sc_corborus_intro") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_PROGRESS_CORBORUS_INTRO && instance->GetBossState(DATA_CORBORUS) != DONE)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_CORBORUS_INTRO);
        return true;
    }
};

// Slabhide flies down into his cavern when the party gets past the narrow stairs
class at_sc_slabhide_intro : public AreaTriggerScript
{
public:
    at_sc_slabhide_intro() : AreaTriggerScript("at_sc_slabhide_intro") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            if (instance->GetData(DATA_EVENT_PROGRESS) < EVENT_PROGRESS_SLABHIDE_INTRO && instance->GetBossState(DATA_SLABHIDE) != DONE)
                instance->SetData(DATA_EVENT_PROGRESS, EVENT_PROGRESS_SLABHIDE_INTRO);
        return true;
    }
};

void AddSC_the_stonecore()
{
    RegisterCreatureAI(npc_sc_millhouse_manastorm);
    RegisterSpellScript(spell_sc_quake);
    RegisterAreaTriggerScript(at_sc_corborus_intro);
    RegisterAreaTriggerScript(at_sc_slabhide_intro);
}
