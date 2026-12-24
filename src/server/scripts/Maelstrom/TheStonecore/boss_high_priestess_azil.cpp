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
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "the_stonecore.h"

enum AzilSpells
{
    SPELL_ENERGY_SHIELD             = 82858,
    SPELL_CURSE_OF_BLOOD            = 79345,
    SPELL_FORCE_GRIP                = 79351,
    SPELL_FORCE_GRIP_DAMAGE         = 79358,
    SPELL_SUMMON_GRAVITY_WELL       = 79340,
    SPELL_EARTH_FURY_ENERGY_SHIELD  = 79050,
    SPELL_EARTH_FURY_CASTING_VISUAL = 79002,
    SPELL_SEISMIC_SHARD_VISUAL      = 79009,
    SPELL_SEISMIC_SHARD_TARGETING   = 80511,
    SPELL_SEISMIC_SHARD_IMPACT      = 79021,
    SPELL_EJECT_ALL_PASSENGERS      = 68576,

    // Gravity Well
    SPELL_GRAVITY_WELL_VISUAL       = 79245,
    SPELL_GRAVITY_WELL_AURA_DAMAGE  = 79244,
    SPELL_GRAVITY_WELL_AURA_PULL    = 79333,
    SPELL_GRAVITY_WELL_DAMAGE       = 79249
};

enum AzilTexts
{
    SAY_AGGRO       = 0,
    SAY_PHASE_TWO   = 1,
    SAY_DEATH       = 2
};

enum AzilEvents
{
    EVENT_INTRO_MOVE = 1,
    EVENT_CURSE_OF_BLOOD,
    EVENT_FORCE_GRIP,
    EVENT_FORCE_GRIP_SLAM,
    EVENT_SUMMON_GRAVITY_WELL,
    EVENT_ENERGY_SHIELD,
    EVENT_EARTH_FURY,
    EVENT_SUMMON_FOLLOWERS,
    EVENT_EARTH_FURY_FLY_UP,
    EVENT_EARTH_FURY_FLY_ABOVE_PLATFORM,
    EVENT_EARTH_FURY_LAUNCH_SHARD,
    EVENT_EARTH_FURY_FLY_DOWN,

    // Gravity Well
    EVENT_GRAVITY_WELL_AURA_DAMAGE,
    EVENT_GRAVITY_WELL_AURA_PULL
};

enum AzilPhases
{
    PHASE_ONE = 1,
    PHASE_TWO = 2
};

enum AzilPoints
{
    POINT_INTRO_MOVE = 1,
    POINT_FLY_UP,
    POINT_ABOVE_PLATFORM,
    POINT_GROUND
};

enum AzilMisc
{
    SHARD_COUNT                 = 3,
    FORCE_GRIP_SLAMS            = 5,
    FORCE_GRIP_SLAM_INTERVAL    = 1000,


    FOLLOWERS_PHASE_ONE         = 3,
    FOLLOWERS_PHASE_TWO         = 10,

    GRAVITY_WELL_KILLS          = 4
};

Position const GroundPos        = { 1331.82f, 980.314f, 207.542f, 1.918408f };
Position const AbovePlatformPos = { 1336.21f, 960.813f, 215.0f, 5.218534f };

// Where the Devout Followers run in from: the south and the west of the temple (the 4.3.4 summon points)
Position const FollowerSouthPos = { 1260.0f, 960.0f, 205.444f, 0.0f };
Position const FollowerWestPos  = { 1280.0f, 1050.0f, 210.383f, 0.0f };
float const FollowerSpread      = 10.0f;
uint32 const SeismicShardFlightMs = 3000;

// The landing of a Seismic Shard: the impact at the spot the target stood on, then the rock is gone
class AzilShardImpactEvent : public BasicEvent
{
public:
    AzilShardImpactEvent(Creature* shard, Position const& aim) : _shard(shard), _aim(aim) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) OVERRIDE
    {
        _shard->CastSpell(_aim.GetPositionX(), _aim.GetPositionY(), _aim.GetPositionZ(), SPELL_SEISMIC_SHARD_IMPACT, true);
        _shard->DespawnOrUnsummon(500);
        return true;
    }

private:
    Creature* _shard;
    Position _aim;
};

struct boss_high_priestess_azil : public BossAI
{
    boss_high_priestess_azil(Creature* creature) : BossAI(creature, DATA_HIGH_PRIESTESS_AZIL), _shardsThrown(0), _gripSlams(0), _gripTarget(0) { }

    void Reset() OVERRIDE
    {
        _Reset();
        _shardsThrown = 0;
        _gripSlams = 0;
        _gripTarget = 0;
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _EnterCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        DoCast(me, SPELL_ENERGY_SHIELD);
        Talk(SAY_AGGRO);
        SchedulePhaseOne();
    }

    void JustDied(Unit* /*killer*/) OVERRIDE
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
    }

    void EnterEvadeMode() OVERRIDE
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        BossAI::EnterEvadeMode();
    }

    // Force Grip landed (the cast was not interrupted): the target is slammed once a second for five seconds
    void SpellHitTarget(Unit* target, SpellInfo const* spell) OVERRIDE
    {
        if (spell->Id != SPELL_FORCE_GRIP || !target || target == me)
            return;

        _gripTarget = target->GetGUID();
        _gripSlams = 0;
        events.ScheduleEvent(EVENT_FORCE_GRIP_SLAM, FORCE_GRIP_SLAM_INTERVAL);
    }

    void MovementInform(uint32 type, uint32 id) OVERRIDE
    {
        if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_INTRO_MOVE:
                me->RemoveAurasDueToSpell(SPELL_ENERGY_SHIELD);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = me->GetVictim())
                    DoStartMovement(victim);
                break;
            case POINT_FLY_UP:
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                events.ScheduleEvent(EVENT_EARTH_FURY_FLY_ABOVE_PLATFORM, 1000, 0, PHASE_TWO);
                break;
            case POINT_ABOVE_PLATFORM:
                me->SetFacingTo(AbovePlatformPos.GetOrientation());
                DoCast(me, SPELL_EARTH_FURY_CASTING_VISUAL, true);
                events.ScheduleEvent(EVENT_EARTH_FURY_LAUNCH_SHARD, 6700, 0, PHASE_TWO);
                break;
            case POINT_GROUND:
                DoCast(me, SPELL_EJECT_ALL_PASSENGERS, true);
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = me->GetVictim())
                    DoStartMovement(victim);
                SchedulePhaseOne();
                break;
            default:
                break;
        }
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
                case EVENT_INTRO_MOVE:
                    me->GetMotionMaster()->MoveJump(GroundPos, me->GetSpeed(UnitMoveType::MOVE_FLIGHT), 1.918408f, POINT_INTRO_MOVE);
                    break;
                case EVENT_CURSE_OF_BLOOD:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_CURSE_OF_BLOOD);
                    events.ScheduleEvent(EVENT_CURSE_OF_BLOOD, urand(13000, 15000), 0, PHASE_ONE);
                    break;
                case EVENT_FORCE_GRIP:
                    DoCastVictim(SPELL_FORCE_GRIP);
                    events.ScheduleEvent(EVENT_FORCE_GRIP, urand(13000, 15000), 0, PHASE_ONE);
                    break;
                case EVENT_FORCE_GRIP_SLAM:
                    if (Unit* victim = ObjectAccessor::GetUnit(*me, _gripTarget))
                    {
                        if (victim->IsAlive())
                        {
                            // The grip lifts the target and drops it again: the damage of the slam and a short hop
                            DoCast(victim, SPELL_FORCE_GRIP_DAMAGE, true);
                            victim->KnockbackFrom(victim->GetPositionX(), victim->GetPositionY(), 0.0f, 6.0f);
                            if (++_gripSlams < FORCE_GRIP_SLAMS)
                                events.ScheduleEvent(EVENT_FORCE_GRIP_SLAM, FORCE_GRIP_SLAM_INTERVAL, 0, PHASE_ONE);
                        }
                    }
                    break;
                case EVENT_SUMMON_GRAVITY_WELL:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_SUMMON_GRAVITY_WELL);
                    events.ScheduleEvent(EVENT_SUMMON_GRAVITY_WELL, urand(13000, 15000), 0, PHASE_ONE);
                    break;
                case EVENT_ENERGY_SHIELD:
                    events.SetPhase(PHASE_TWO);
                    DoCast(me, SPELL_EARTH_FURY_ENERGY_SHIELD);
                    events.ScheduleEvent(EVENT_EARTH_FURY, 1, 0, PHASE_TWO);
                    events.ScheduleEvent(EVENT_SUMMON_FOLLOWERS, 3800, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY:
                    _shardsThrown = 0;
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    events.ScheduleEvent(EVENT_EARTH_FURY_FLY_UP, 1600, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY_FLY_UP:
                    Talk(SAY_PHASE_TWO);
                    me->GetMotionMaster()->MovePoint(POINT_FLY_UP, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 5.0f);
                    break;
                case EVENT_EARTH_FURY_FLY_ABOVE_PLATFORM:
                    me->GetMotionMaster()->MovePoint(POINT_ABOVE_PLATFORM, AbovePlatformPos, false);
                    break;
                case EVENT_EARTH_FURY_LAUNCH_SHARD:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                    {
                        me->SetFacingToObject(target);
                        ThrowSeismicShard(target);
                        ++_shardsThrown;
                    }
                    events.ScheduleEvent(_shardsThrown < SHARD_COUNT ? EVENT_EARTH_FURY_LAUNCH_SHARD : EVENT_EARTH_FURY_FLY_DOWN, 6600, 0, PHASE_TWO);
                    break;
                case EVENT_EARTH_FURY_FLY_DOWN:
                {
                    me->RemoveAurasDueToSpell(SPELL_EARTH_FURY_CASTING_VISUAL);
                    me->RemoveAurasDueToSpell(SPELL_EARTH_FURY_ENERGY_SHIELD);
                    Position pos;
                    me->GetPosition(&pos);
                    float const ground = me->GetMap()->GetHeight(me->GetPhaseMask(), pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ());
                    if (ground > INVALID_HEIGHT)
                        pos.m_positionZ = ground;
                    me->GetMotionMaster()->MovePoint(POINT_GROUND, pos, false);
                    break;
                }
                case EVENT_SUMMON_FOLLOWERS:
                    if (events.IsInPhase(PHASE_ONE))
                        SummonFollowers(FollowerSouthPos, FOLLOWERS_PHASE_ONE);
                    else
                    {
                        SummonFollowers(FollowerSouthPos, FOLLOWERS_PHASE_TWO);
                        SummonFollowers(FollowerWestPos, FOLLOWERS_PHASE_TWO);
                        events.ScheduleEvent(EVENT_SUMMON_FOLLOWERS, urand(10000, 13000), 0, PHASE_TWO);
                    }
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
    void SchedulePhaseOne()
    {
        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_INTRO_MOVE, 2000, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_CURSE_OF_BLOOD, 6000, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_FORCE_GRIP, urand(8000, 10000), 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SUMMON_GRAVITY_WELL, 16000, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_ENERGY_SHIELD, urand(35000, 36000), 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SUMMON_FOLLOWERS, 22500, 0, PHASE_ONE);
    }

    void SummonFollowers(Position const& center, uint32 count)
    {
        for (uint32 i = 0; i < count; ++i)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            float const dist = frand(0.0f, FollowerSpread);
            float const x = center.GetPositionX() + dist * std::cos(angle);
            float const y = center.GetPositionY() + dist * std::sin(angle);
            float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, center.GetPositionZ() + 5.0f);
            if (z <= INVALID_HEIGHT)
                z = center.GetPositionZ();

            me->SummonCreature(NPC_DEVOUT_FOLLOWER, x, y, z, 0.0f, TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
        }
    }

    // The rock rises from the altar, then lands where the target stood three seconds ago; the dust cloud shows the spot
    void ThrowSeismicShard(Unit* target)
    {
        Position aim;
        target->GetPosition(&aim);
        DoCast(target, SPELL_SEISMIC_SHARD_TARGETING, true);

        TempSummon* shard = me->SummonCreature(NPC_SEISMIC_SHARD, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 4.0f,
            0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 8000);
        if (!shard)
            return;

        shard->SetDisableGravity(true);
        shard->CastSpell(shard, SPELL_SEISMIC_SHARD_VISUAL, true);
        float const flat = shard->GetExactDist2d(aim.GetPositionX(), aim.GetPositionY());
        shard->GetMotionMaster()->MoveJump(aim.GetPositionX(), aim.GetPositionY(), aim.GetPositionZ(),
            std::max(1.0f, flat / (SeismicShardFlightMs / 1000.0f)), 6.0f);
        shard->m_Events.AddEvent(new AzilShardImpactEvent(shard, aim), shard->m_Events.CalculateTime(SeismicShardFlightMs));
    }

    uint8 _shardsThrown;
    uint8 _gripSlams;
    uint64 _gripTarget;
};

struct npc_azil_devout_follower : public ScriptedAI
{
    explicit npc_azil_devout_follower(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* azil = instance->GetCreature(DATA_HIGH_PRIESTESS_AZIL))
                azil->AI()->JustSummoned(me);

        DoZoneInCombat();
    }
};

// The well pulls the party in after a short wait and hurts everything inside, more the closer to its heart
struct npc_azil_gravity_well : public ScriptedAI
{
    explicit npc_azil_gravity_well(Creature* creature) : ScriptedAI(creature), _kills(0), _baseScale(creature->GetObjectScale())
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void Reset() OVERRIDE
    {
        _events.Reset();
        DoCast(me, SPELL_GRAVITY_WELL_VISUAL, true);
        _events.ScheduleEvent(EVENT_GRAVITY_WELL_AURA_DAMAGE, 3200);
        _events.ScheduleEvent(EVENT_GRAVITY_WELL_AURA_PULL, 4500);
        if (!IsHeroic())
            me->DespawnOrUnsummon(20000);
    }

    // Every Devout Follower the well kills makes it a quarter smaller, and the fourth one ends it
    void KilledUnit(Unit* victim) OVERRIDE
    {
        if (victim->GetEntry() != NPC_DEVOUT_FOLLOWER)
            return;

        if (++_kills >= GRAVITY_WELL_KILLS)
        {
            me->DespawnOrUnsummon(1000);
            return;
        }

        me->SetObjectScale(_baseScale * (1.0f - float(_kills) / float(GRAVITY_WELL_KILLS)));
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GRAVITY_WELL_AURA_DAMAGE:
                    me->RemoveAurasDueToSpell(SPELL_GRAVITY_WELL_VISUAL);
                    DoCast(me, SPELL_GRAVITY_WELL_AURA_DAMAGE, true);
                    break;
                case EVENT_GRAVITY_WELL_AURA_PULL:
                    DoCast(me, SPELL_GRAVITY_WELL_AURA_PULL, true);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    uint8 _kills;
    float _baseScale;
};

// The effect's radius shrinks with the well
class spell_azil_gravity_well_pull : public SpellScript
{
    PrepareSpellScript(spell_azil_gravity_well_pull);

    void SetRadiusMod()
    {
        GetSpell()->SetSpellValue(SPELLVALUE_RADIUS_MOD, int32(GetCaster()->GetObjectScale() * 10000 * 2 / 3));
    }

    void Register() OVERRIDE
    {
        BeforeCast += SpellCastFn(spell_azil_gravity_well_pull::SetRadiusMod);
    }
};

// 79251 picks the players, their pets and the Devout Followers inside the well and has the well hurt each of them
class spell_azil_gravity_well_damage_nearby : public SpellScript
{
    PrepareSpellScript(spell_azil_gravity_well_damage_nearby);

    void SetRadiusMod()
    {
        GetSpell()->SetSpellValue(SPELLVALUE_RADIUS_MOD, int32(GetCaster()->GetObjectScale() * 10000 * 2 / 3));
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            if (Creature* creature = object->ToCreature())
                return !creature->IsPet() && creature->GetEntry() != NPC_DEVOUT_FOLLOWER;
            return object->GetTypeId() != TypeID::TYPEID_PLAYER;
        });
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_GRAVITY_WELL_DAMAGE, true);
    }

    void Register() OVERRIDE
    {
        BeforeCast += SpellCastFn(spell_azil_gravity_well_damage_nearby::SetRadiusMod);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_azil_gravity_well_damage_nearby::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_azil_gravity_well_damage_nearby::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// The damage falls off with the distance to the middle of the well and is far higher against the Devout Followers
class spell_azil_gravity_well_damage : public SpellScript
{
    PrepareSpellScript(spell_azil_gravity_well_damage);

    void CalculateDamage(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float const distance = GetCaster()->GetDistance2d(target);
        if (target->GetEntry() == NPC_DEVOUT_FOLLOWER)
            SetHitDamage(int32(200000 - 1000 * distance));
        else
            SetHitDamage(int32(4000 - 200 * distance));
    }

    void Register() OVERRIDE
    {
        OnEffectHitTarget += SpellEffectFn(spell_azil_gravity_well_damage::CalculateDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_high_priestess_azil()
{
    RegisterCreatureAI(boss_high_priestess_azil);
    RegisterCreatureAI(npc_azil_devout_follower);
    RegisterCreatureAI(npc_azil_gravity_well);
    RegisterSpellScript(spell_azil_gravity_well_pull);
    RegisterSpellScript(spell_azil_gravity_well_damage_nearby);
    RegisterSpellScript(spell_azil_gravity_well_damage);
}
