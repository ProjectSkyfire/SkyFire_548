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
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "the_stonecore.h"

enum SlabhideSpells
{
    // Slabhide
    SPELL_LAVA_FISSURE              = 80803,
    SPELL_SAND_BLAST                = 80807,
    SPELL_COOLDOWN_5S               = 95323,
    SPELL_CRYSTAL_STORM             = 92265,

    // Lava Fissure
    SPELL_LAVA_FISSURE_CRACK        = 80798,
    SPELL_LAVA_FISSURE_ERUPTION     = 80800,

    // Stalactite Trigger
    SPELL_STALACTITE_SHADE          = 80654,
    SPELL_STALACTITE_MISSILE        = 80643
};

enum SlabhideEvents
{
    // Slabhide
    EVENT_LAND_INTRO = 1,
    EVENT_HANDLE_ROCK_WALLS,
    EVENT_LAVA_FISSURE,
    EVENT_SAND_BLAST,
    EVENT_AIR_PHASE,
    EVENT_STALACTITE,
    EVENT_LAND,
    EVENT_ATTACK,
    EVENT_CRYSTAL_STORM,

    // Lava Fissure
    EVENT_LAVA_FISSURE_ERUPTION,

    // Stalactite Trigger
    EVENT_STALACTITE_MISSILE
};

enum SlabhidePoints
{
    POINT_SLABHIDE_INTRO = 1,
    POINT_SLABHIDE_INTRO_LAND,
    POINT_SLABHIDE_MIDDLE,
    POINT_SLABHIDE_IN_AIR,
    POINT_SLABHIDE_LAND
};

// The stalactites come down over the whole cavern for six seconds, one every tenth of a second
uint32 const StalactiteCount        = 60;
uint32 const StalactiteIntervalMs   = 100;
float const StalactiteRadius        = 30.0f;

Position const SlabhideIntroPos     = { 1292.27f, 1226.16f, 265.573f, 0.0f };
Position const SlabhideIntroLandPos = { 1292.352f, 1226.478f, 247.6368f, 3.630285f };
Position const SlabhideMiddlePos    = { 1280.73f, 1212.31f, 247.3837f, 0.0f };
Position const SlabhideInAirPos     = { 1280.73f, 1212.31f, 257.3837f, 0.0f };

struct boss_slabhide : public BossAI
{
    boss_slabhide(Creature* creature) : BossAI(creature, DATA_SLABHIDE), _isFlying(false), _intro(false), _stalactitesLeft(0) { }

    // Summoned after the party passed the first cavern, Slabhide stands on the ground; before that he hangs under the ceiling
    void InitializeAI() OVERRIDE
    {
        if (instance->GetData(DATA_EVENT_PROGRESS) >= EVENT_PROGRESS_SLABHIDE_INTRO)
        {
            me->SetDisableGravity(false);
            me->SetHover(false);
        }
        else
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetDisableGravity(true);
            me->SetHover(true);
            me->SetReactState(REACT_PASSIVE);
            _intro = true;
        }

        BossAI::InitializeAI();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        // He cannot die while he hovers over the cavern
        if (_isFlying && damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(EVENT_HANDLE_ROCK_WALLS, 4000);
        events.ScheduleEvent(EVENT_LAVA_FISSURE, urand(6000, 8000));
        events.ScheduleEvent(EVENT_SAND_BLAST, urand(8000, 10000));
        events.ScheduleEvent(EVENT_AIR_PHASE, 10000);
    }

    // The instance puts a fresh Slabhide on the landing spot half a minute after a wipe
    void EnterEvadeMode() OVERRIDE
    {
        if (!_EnterEvadeMode())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->SetBossState(DATA_SLABHIDE, FAIL);
        DespawnStalactites();
        summons.DespawnAll();
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DespawnStalactites();
    }

    void DoAction(int32 action) OVERRIDE
    {
        if (action != ACTION_SLABHIDE_INTRO)
            return;

        me->setActive(true);
        me->GetMotionMaster()->MovePoint(POINT_SLABHIDE_INTRO, SlabhideIntroPos, false);
    }

    void MovementInform(uint32 type, uint32 id) OVERRIDE
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_SLABHIDE_INTRO:
                me->SetFacingTo(SlabhideIntroLandPos.GetOrientation());
                events.ScheduleEvent(EVENT_LAND_INTRO, 200);
                break;
            case POINT_SLABHIDE_INTRO_LAND:
                me->setActive(false);
                me->SetDisableGravity(false);
                me->SetHover(false);
                me->SetHomePosition(SlabhideIntroLandPos);
                me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                _intro = false;
                break;
            case POINT_SLABHIDE_MIDDLE:
                _isFlying = true;
                me->GetMotionMaster()->MoveTakeoff(POINT_SLABHIDE_IN_AIR, SlabhideInAirPos);
                break;
            case POINT_SLABHIDE_IN_AIR:
                me->SetDisableGravity(true);
                me->SetHover(true);
                _stalactitesLeft = StalactiteCount;
                events.ScheduleEvent(EVENT_STALACTITE, StalactiteIntervalMs);
                events.ScheduleEvent(EVENT_LAND, 8000);
                break;
            case POINT_SLABHIDE_LAND:
                _isFlying = false;
                me->SetDisableGravity(false);
                me->SetHover(false);
                DoCast(me, SPELL_COOLDOWN_5S, true);
                events.ScheduleEvent(EVENT_ATTACK, 1200);
                // Heroic: he channels Crystal Storm as soon as he has landed, while the stalactites still stand as cover
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_CRYSTAL_STORM, 500);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim() && !_intro)
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LAND_INTRO:
                    me->GetMotionMaster()->MoveLand(POINT_SLABHIDE_INTRO_LAND, SlabhideIntroLandPos);
                    break;
                case EVENT_HANDLE_ROCK_WALLS:
                    instance->SetData(DATA_SLABHIDE_ROCK_WALL, 0);
                    break;
                case EVENT_LAVA_FISSURE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_LAVA_FISSURE);
                    events.ScheduleEvent(EVENT_LAVA_FISSURE, urand(6000, 8000));
                    break;
                case EVENT_SAND_BLAST:
                    DoCast(me, SPELL_SAND_BLAST);
                    events.ScheduleEvent(EVENT_SAND_BLAST, urand(8000, 11000));
                    break;
                case EVENT_AIR_PHASE:
                    events.Reset();
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->GetMotionMaster()->MovePoint(POINT_SLABHIDE_MIDDLE, SlabhideMiddlePos);
                    break;
                case EVENT_STALACTITE:
                    SummonStalactite();
                    if (--_stalactitesLeft)
                        events.ScheduleEvent(EVENT_STALACTITE, StalactiteIntervalMs);
                    break;
                case EVENT_LAND:
                    me->GetMotionMaster()->MoveLand(POINT_SLABHIDE_LAND, SlabhideMiddlePos);
                    break;
                case EVENT_ATTACK:
                    events.ScheduleEvent(EVENT_LAVA_FISSURE, urand(6000, 8000));
                    events.ScheduleEvent(EVENT_SAND_BLAST, urand(8000, 10000));
                    events.ScheduleEvent(EVENT_AIR_PHASE, 60000);
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_CRYSTAL_STORM:
                    DoCast(me, SPELL_CRYSTAL_STORM);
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
    void SummonStalactite()
    {
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const dist = StalactiteRadius * std::sqrt(frand(0.0f, 1.0f));
        float const x = SlabhideMiddlePos.GetPositionX() + dist * std::cos(angle);
        float const y = SlabhideMiddlePos.GetPositionY() + dist * std::sin(angle);
        float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, SlabhideMiddlePos.GetPositionZ() + 5.0f);
        if (z <= INVALID_HEIGHT)
            z = SlabhideMiddlePos.GetPositionZ();

        me->SummonCreature(NPC_STALACTITE_TRIGGER, x, y, z, 0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 11000);
    }

    // The landed stalactites are objects of the party's own making: they go when the fight is over
    void DespawnStalactites()
    {
        std::list<GameObject*> stalactites;
        me->GetGameObjectListWithEntryInGrid(stalactites, GO_STALACTITE, 200.0f);
        for (GameObject* go : stalactites)
            go->Delete();
    }

    bool _isFlying;
    bool _intro;
    uint32 _stalactitesLeft;
};

struct npc_slabhide_lava_fissure : public ScriptedAI
{
    explicit npc_slabhide_lava_fissure(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        DoCast(me, SPELL_LAVA_FISSURE_CRACK, true);
        bool const heroic = IsHeroic();
        _events.ScheduleEvent(EVENT_LAVA_FISSURE_ERUPTION, heroic ? 3000 : 5000);
        me->DespawnOrUnsummon(heroic ? 33000 : 15000);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_LAVA_FISSURE_ERUPTION)
        {
            me->RemoveAurasDueToSpell(SPELL_LAVA_FISSURE_CRACK);
            DoCast(me, SPELL_LAVA_FISSURE_ERUPTION, true);
        }
    }

private:
    EventMap _events;
};

struct npc_slabhide_stalactite_trigger : public ScriptedAI
{
    explicit npc_slabhide_stalactite_trigger(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        DoCast(me, SPELL_STALACTITE_SHADE, true);
        _events.ScheduleEvent(EVENT_STALACTITE_MISSILE, 1300);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_STALACTITE_MISSILE)
            DoCast(me, SPELL_STALACTITE_MISSILE, true);
    }

private:
    EventMap _events;
};

void AddSC_boss_slabhide()
{
    RegisterCreatureAI(boss_slabhide);
    RegisterCreatureAI(npc_slabhide_lava_fissure);
    RegisterCreatureAI(npc_slabhide_stalactite_trigger);
}
