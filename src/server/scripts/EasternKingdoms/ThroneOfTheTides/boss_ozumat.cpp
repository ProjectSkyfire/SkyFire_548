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
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "throne_of_the_tides.h"

#define GOSSIP_READY "We are ready!"

enum NeptulonTexts
{
    SAY_INTRO_1             = 0,
    SAY_INTRO_2             = 1,
    SAY_PURIFY_WATERS_1     = 2,
    SAY_PURIFY_WATERS_2     = 3,
    SAY_OZUMAT_RETURNED     = 4,
    SAY_STUNNED             = 5,
    SAY_WATERS_CLEANSED_1   = 6,
    SAY_WATERS_CLEANSED_2   = 7,
    SAY_OZUMAT_VULNERABLE   = 8,
    SAY_FAILED              = 10,
    SAY_KILL                = 11,
    SAY_VICTORY_1           = 12,
    SAY_VICTORY_2           = 13
};

enum OzumatSpells
{
    SPELL_BLIGHT_OF_OZUMAT_MISSILE  = 83506,
    SPELL_BLIGHT_OF_OZUMAT_SUMMON   = 83606,
    SPELL_BLIGHT_OF_OZUMAT_DUMMY    = 83672,
    SPELL_BLIGHT_OF_OZUMAT_AURA     = 83525,
    SPELL_BLIGHT_OF_OZUMAT_AREA     = 83607,
    SPELL_TIDAL_SURGE               = 76133,
    SPELL_CLEAR_TIDAL_SURGE         = 83909,

    // Vicious Mindlasher
    SPELL_BRAIN_SPIKE               = 83915,
    SPELL_VEIL_OF_SHADOW            = 83926,
    SPELL_SHADOW_BOLT               = 83914,

    // Unyielding Behemoth
    SPELL_BLIGHT_SPRAY              = 83985,

    // Faceless Sapper
    SPELL_ENTANGLING_GRASP          = 83463
};

enum OzumatEvents
{
    EVENT_INTRO_2 = 1,
    EVENT_PURIFY_WATERS_2,
    EVENT_STUNNED,
    EVENT_WATERS_CLEANSED_2,
    EVENT_VICTORY_2,
    EVENT_SUMMON_MURLOC,
    EVENT_SUMMON_BEHEMOTH,
    EVENT_SUMMON_MINDLASHER,
    EVENT_STAGE_TWO,
    EVENT_SUMMON_SAPPER,
    EVENT_SUMMON_BEAST,
    EVENT_BLIGHT_OF_OZUMAT,
    EVENT_PLAYER_CHECK,

    EVENT_SHADOW_BOLT,
    EVENT_BRAIN_SPIKE,
    EVENT_VEIL_OF_SHADOW,
    EVENT_BLIGHT_SPRAY
};

enum OzumatCreatures
{
    NPC_DEEP_MURLOC_INVADER     = 44658,
    NPC_VICIOUS_MINDLASHER      = 44715,
    NPC_UNYIELDING_BEHEMOTH     = 44648,
    NPC_FACELESS_SAPPER         = 44752,
    NPC_BLIGHT_BEAST            = 44841,
    NPC_BLIGHT_OF_OZUMAT        = 44801,
    NPC_BLIGHT_OF_OZUMAT_PHASE3 = 44834,

    // what Ozumat's real kill credit is booked on in the dungeon encounter table
    NPC_OZUMAT_ENCOUNTER_CREDIT = 42172
};

enum OzumatActions
{
    ACTION_NEPTULON_INTRO   = 1,
    ACTION_NEPTULON_START   = 2,
    ACTION_OZUMAT_APPEAR    = 3,
    ACTION_OZUMAT_START     = 4,
    ACTION_OZUMAT_RESET     = 5,
    ACTION_OZUMAT_DEAD      = 6
};

enum OzumatMisc
{
    STAGE_ONE_MS                = 60000,
    MURLOC_PACKS                = 3,
    MURLOC_PACK_SIZE            = 6,
    MURLOC_PACK_INTERVAL_MS     = 20000,
    MINDLASHERS                 = 3,
    MINDLASHER_FIRST_MS         = 5000,
    MINDLASHER_INTERVAL_MS      = 20000,
    BEHEMOTH_MS                 = 15000,
    SAPPERS_FOR_PHASE_3         = 3,
    OZUMAT_RETREAT_PERCENT      = 10,
    GOSSIP_ACTION_READY         = GOSSIP_ACTION_INFO_DEF + 1
};

float const SapperFallHeight = 30.0f;

// Where the invaders come up; the first two are the entrances the murlocs, mindlashers and behemoths use.
Position const OzumatSpawnPos[5] =
{
    { -142.48f, 950.78f, 231.05f, 1.88f },
    { -126.62f, 1015.55f, 230.37f, 4.48f },
    { -171.65f, 1006.13f, 230.67f, 5.90f },
    { -162.53f, 966.55f, 229.43f, 0.65f },
    { -110.35f, 981.47f, 229.90f, 2.83f }
};

static bool CanStartOzumat(InstanceScript* instance)
{
    return instance && instance->GetBossState(DATA_COMMANDER_ULTHOK) == DONE &&
        instance->GetBossState(DATA_OZUMAT) != IN_PROGRESS && instance->GetBossState(DATA_OZUMAT) != DONE;
}

struct npc_neptulon : public ScriptedAI
{
    npc_neptulon(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _summons(creature),
        _murlocPacks(0), _mindlashers(0), _sappersKilled(0), _active(false), _saidTidalSurge(false)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() OVERRIDE
    {
        ResetEncounter();
    }

    bool OnGossipHello(Player* player) OVERRIDE
    {
        if (!CanStartOzumat(_instance))
            return false;

        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_READY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_READY);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();

        if (!CanStartOzumat(_instance))
            return;

        me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        _instance->SetBossState(DATA_OZUMAT, IN_PROGRESS);
        DoAction(ACTION_NEPTULON_START);
    }


    void DoAction(int32 action) OVERRIDE
    {
        switch (action)
        {
            case ACTION_NEPTULON_INTRO:
                _active = true;
                Talk(SAY_INTRO_1);
                _events.ScheduleEvent(EVENT_INTRO_2, 7000);
                break;
            case ACTION_NEPTULON_START:
                _active = true;
                Talk(SAY_PURIFY_WATERS_1);
                _events.ScheduleEvent(EVENT_PURIFY_WATERS_2, 30000);
                // the first stage lasts a minute whatever the party does
                _events.ScheduleEvent(EVENT_SUMMON_MURLOC, 1000);
                _events.ScheduleEvent(EVENT_SUMMON_MINDLASHER, MINDLASHER_FIRST_MS);
                _events.ScheduleEvent(EVENT_SUMMON_BEHEMOTH, BEHEMOTH_MS);
                _events.ScheduleEvent(EVENT_STAGE_TWO, STAGE_ONE_MS);
                _events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
                break;
            case ACTION_OZUMAT_DEAD:
                _active = false;
                CompleteEncounter();
                break;
            default:
                break;
        }
    }

    void JustSummoned(Creature* summon) OVERRIDE
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) OVERRIDE
    {
        _summons.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE
    {
        if (summon->GetEntry() == NPC_FACELESS_SAPPER && ++_sappersKilled >= SAPPERS_FOR_PHASE_3)
            StartPhaseThree();
    }

    // Neptulon cannot be killed: the filth overwhelming him ends the attempt
    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (damage < me->GetHealth())
            return;

        damage = 0;
        if (_instance && _instance->GetBossState(DATA_OZUMAT) == IN_PROGRESS)
        {
            Talk(SAY_FAILED);
            ResetEncounter();
        }
    }

    void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell) OVERRIDE
    {
        if (spell->Id == SPELL_TIDAL_SURGE && !_saidTidalSurge)
        {
            _saidTidalSurge = true;
            Talk(SAY_WATERS_CLEANSED_1);
            _events.ScheduleEvent(EVENT_WATERS_CLEANSED_2, 3000);
        }
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!_active)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INTRO_2:
                    Talk(SAY_INTRO_2);
                    _active = false;
                    break;
                case EVENT_PURIFY_WATERS_2:
                    Talk(SAY_PURIFY_WATERS_2);
                    break;
                case EVENT_STUNNED:
                    Talk(SAY_STUNNED);
                    break;
                case EVENT_WATERS_CLEANSED_2:
                    Talk(SAY_WATERS_CLEANSED_2);
                    break;
                case EVENT_VICTORY_2:
                    Talk(SAY_VICTORY_2);
                    break;
                case EVENT_SUMMON_MINDLASHER:
                    SummonAttacker(NPC_VICIOUS_MINDLASHER);
                    if (++_mindlashers < MINDLASHERS)
                        _events.ScheduleEvent(EVENT_SUMMON_MINDLASHER, MINDLASHER_INTERVAL_MS);
                    break;
                case EVENT_STAGE_TWO:
                    StartPhaseTwo();
                    break;
                case EVENT_SUMMON_BEHEMOTH:
                    SummonAttacker(NPC_UNYIELDING_BEHEMOTH);
                    break;
                case EVENT_SUMMON_MURLOC:
                    for (uint8 i = 0; i < MURLOC_PACK_SIZE; ++i)
                        SummonAttacker(NPC_DEEP_MURLOC_INVADER);
                    if (++_murlocPacks < MURLOC_PACKS)
                        _events.ScheduleEvent(EVENT_SUMMON_MURLOC, MURLOC_PACK_INTERVAL_MS);
                    break;
                case EVENT_SUMMON_SAPPER:
                    // the sappers drop from the ceiling and hold on to Neptulon
                    for (uint8 i = 2; i < 5; ++i)
                    {
                        Position ceiling = OzumatSpawnPos[i];
                        ceiling.m_positionZ += SapperFallHeight;
                        if (Creature* sapper = me->SummonCreature(NPC_FACELESS_SAPPER, ceiling))
                        {
                            sapper->GetMotionMaster()->MoveJump(OzumatSpawnPos[i], 15.0f, 5.0f);
                            sapper->CastSpell(me, SPELL_ENTANGLING_GRASP, true);
                        }
                    }
                    break;
                case EVENT_SUMMON_BEAST:
                    if (Creature* ozumat = GetOzumat())
                        if (Creature* beast = me->SummonCreature(NPC_BLIGHT_BEAST, ozumat->GetPositionX(), ozumat->GetPositionY(), ozumat->GetPositionZ(), ozumat->GetOrientation()))
                            if (Unit* target = GetRandomPlayer())
                                beast->AI()->AttackStart(target);
                    _events.ScheduleEvent(EVENT_SUMMON_BEAST, urand(15000, 24000));
                    break;
                case EVENT_BLIGHT_OF_OZUMAT:
                    if (Unit* target = GetRandomPlayer())
                        if (Creature* ozumat = GetOzumat())
                            ozumat->CastSpell(target, SPELL_BLIGHT_OF_OZUMAT_MISSILE, true);
                    _events.ScheduleEvent(EVENT_BLIGHT_OF_OZUMAT, urand(10000, 18000));
                    break;
                case EVENT_PLAYER_CHECK:
                    // the attempt ends when nobody is left standing
                    if (GetRandomPlayer())
                        _events.ScheduleEvent(EVENT_PLAYER_CHECK, 1000);
                    else
                        ResetEncounter();
                    break;
                default:
                    break;
            }
        }
    }

private:
    Creature* GetOzumat()
    {
        return _instance ? ObjectAccessor::GetCreature(*me, _instance->GetData64(DATA_OZUMAT)) : NULL;
    }

    Player* GetRandomPlayer()
    {
        std::list<Player*> alive;
        Map::PlayerList const& players = me->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            if (Player* player = itr->GetSource())
                if (player->IsAlive() && !player->IsGameMaster())
                    alive.push_back(player);

        if (alive.empty())
            return NULL;

        std::list<Player*>::const_iterator itr = alive.begin();
        std::advance(itr, urand(0, alive.size() - 1));
        return *itr;
    }

    // The invaders go for Neptulon, not for the party
    void SummonAttacker(uint32 entry)
    {
        if (Creature* summon = me->SummonCreature(entry, OzumatSpawnPos[urand(0, 1)]))
        {
            summon->AddThreat(me, 1.0f);
            summon->AI()->AttackStart(me);
        }
    }

    void StartPhaseTwo()
    {
        Talk(SAY_OZUMAT_RETURNED);
        _events.ScheduleEvent(EVENT_STUNNED, 3000);
        _events.ScheduleEvent(EVENT_SUMMON_SAPPER, 1000);
        _events.ScheduleEvent(EVENT_SUMMON_BEAST, 14000);
        _events.ScheduleEvent(EVENT_BLIGHT_OF_OZUMAT, urand(9000, 11000));
        if (Creature* ozumat = GetOzumat())
            ozumat->AI()->DoAction(ACTION_OZUMAT_APPEAR);
    }

    void StartPhaseThree()
    {
        _events.CancelEvent(EVENT_BLIGHT_OF_OZUMAT);
        _events.CancelEvent(EVENT_SUMMON_BEAST);
        _events.CancelEvent(EVENT_SUMMON_MINDLASHER);
        DoCastAOE(SPELL_BLIGHT_OF_OZUMAT_SUMMON, true);
        DoCastAOE(SPELL_TIDAL_SURGE);
        Talk(SAY_OZUMAT_VULNERABLE);
        if (Creature* ozumat = GetOzumat())
            ozumat->AI()->DoAction(ACTION_OZUMAT_START);
    }

    void ResetEncounter()
    {
        _active = false;
        _saidTidalSurge = false;
        _murlocPacks = 0;
        _mindlashers = 0;
        _sappersKilled = 0;
        _events.Reset();
        _summons.DespawnAll();
        me->RemoveAllAuras();
        me->SetFullHealth();
        DoCastAOE(SPELL_CLEAR_TIDAL_SURGE, true);

        if (!_instance)
            return;

        if (Creature* ozumat = GetOzumat())
            ozumat->AI()->DoAction(ACTION_OZUMAT_RESET);

        if (_instance->GetBossState(DATA_OZUMAT) != DONE)
        {
            _instance->SetBossState(DATA_OZUMAT, NOT_STARTED);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }
    }

    void CompleteEncounter()
    {
        DoCastAOE(SPELL_CLEAR_TIDAL_SURGE, true);
        _events.Reset();
        _summons.DespawnAll();
        Talk(SAY_VICTORY_1);
        _events.ScheduleEvent(EVENT_VICTORY_2, 4000);
        _active = true;

        if (!_instance)
            return;

        _instance->UpdateEncounterState(EncounterCreditType::ENCOUNTER_CREDIT_KILL_CREATURE, NPC_OZUMAT_ENCOUNTER_CREDIT, me);
        _instance->SetBossState(DATA_OZUMAT, DONE);
    }

    InstanceScript* _instance;
    EventMap _events;
    SummonList _summons;
    uint32 _murlocPacks;
    uint32 _mindlashers;
    uint32 _sappersKilled;
    bool _active;
    bool _saidTidalSurge;
};


// Ozumat hides in his vehicle, shows himself in the second stage and can be hurt only in the third.
// The fight ends when he is brought below a tenth of his health and swims away.
struct npc_ozumat : public ScriptedAI
{
    explicit npc_ozumat(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _retreated(false)
    {
        ApplyTotTBossImmunities(me);
    }

    void Reset() OVERRIDE
    {
        _retreated = false;
        me->SetVisible(false);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        if (!me->GetVehicle())
            if (Creature* vehicle = me->FindNearestCreature(NPC_OZUMAT_VEHICLE, 1000.0f))
                me->EnterVehicle(vehicle, 0);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (_retreated)
        {
            damage = 0;
            return;
        }

        if (!me->HealthBelowPctDamaged(OZUMAT_RETREAT_PERCENT, damage))
            return;

        // there is no corpse: the loot is in Neptulon's cache
        damage = 0;
        _retreated = true;
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->CombatStop(true);

        if (_instance)
        {
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            if (Creature* neptulon = ObjectAccessor::GetCreature(*me, _instance->GetData64(DATA_NEPTULON)))
                neptulon->AI()->DoAction(ACTION_OZUMAT_DEAD);
        }

        me->DespawnOrUnsummon(2000);
    }

    void DoAction(int32 action) OVERRIDE
    {
        switch (action)
        {
            case ACTION_OZUMAT_RESET:
                if (me->IsAlive())
                {
                    me->SetFullHealth();
                    me->RemoveAllAuras();
                    Reset();
                    if (_instance)
                        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                }
                break;
            case ACTION_OZUMAT_APPEAR:
                me->SetVisible(true);
                DoCast(me, SPELL_BLIGHT_OF_OZUMAT_DUMMY, true);
                if (_instance)
                    _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                break;
            case ACTION_OZUMAT_START:
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                me->RemoveAurasDueToSpell(SPELL_BLIGHT_OF_OZUMAT_DUMMY);
                DoZoneInCombat();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }

private:
    InstanceScript* _instance;
    bool _retreated;
};

struct npc_vicious_mindlasher : public ScriptedAI
{
    explicit npc_vicious_mindlasher(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() OVERRIDE
    {
        _events.Reset();
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _events.ScheduleEvent(EVENT_BRAIN_SPIKE, urand(6000, 10000));
        if (IsHeroic())
            _events.ScheduleEvent(EVENT_VEIL_OF_SHADOW, urand(10000, 15000));
        _events.ScheduleEvent(EVENT_SHADOW_BOLT, 2000);
    }

    void KilledUnit(Unit* /*victim*/) OVERRIDE
    {
        if (_instance)
            if (Creature* neptulon = ObjectAccessor::GetCreature(*me, _instance->GetData64(DATA_NEPTULON)))
                neptulon->AI()->Talk(SAY_KILL);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BRAIN_SPIKE:
                    DoCast(me, SPELL_BRAIN_SPIKE);
                    _events.ScheduleEvent(EVENT_BRAIN_SPIKE, urand(15000, 20000));
                    break;
                case EVENT_VEIL_OF_SHADOW:
                    DoCastVictim(SPELL_VEIL_OF_SHADOW);
                    _events.ScheduleEvent(EVENT_VEIL_OF_SHADOW, urand(13000, 20000));
                    break;
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT);
                    _events.ScheduleEvent(EVENT_SHADOW_BOLT, 2000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
};

struct npc_unyielding_behemoth : public ScriptedAI
{
    explicit npc_unyielding_behemoth(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() OVERRIDE
    {
        _events.Reset();
    }

    void EnterCombat(Unit* /*who*/) OVERRIDE
    {
        _events.ScheduleEvent(EVENT_BLIGHT_SPRAY, urand(8000, 12000));
    }

    void KilledUnit(Unit* /*victim*/) OVERRIDE
    {
        if (_instance)
            if (Creature* neptulon = ObjectAccessor::GetCreature(*me, _instance->GetData64(DATA_NEPTULON)))
                neptulon->AI()->Talk(SAY_KILL);
    }

    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_BLIGHT_SPRAY)
        {
            DoCast(me, SPELL_BLIGHT_SPRAY);
            _events.ScheduleEvent(EVENT_BLIGHT_SPRAY, urand(15000, 23000));
        }

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
};

struct npc_faceless_sapper : public ScriptedAI
{
    explicit npc_faceless_sapper(Creature* creature) : ScriptedAI(creature)
    {
        ApplyTotTBossImmunities(me);
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

struct npc_blight_of_ozumat : public ScriptedAI
{
    explicit npc_blight_of_ozumat(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        SetCombatMovement(false);
    }

    void Reset() OVERRIDE
    {
        // the pools of the second stage burn one target at a time, the third stage's burn everyone near
        DoCast(me, me->GetEntry() == NPC_BLIGHT_OF_OZUMAT ? SPELL_BLIGHT_OF_OZUMAT_AURA : SPELL_BLIGHT_OF_OZUMAT_AREA, true);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

void AddSC_boss_ozumat()
{
    RegisterCreatureAI(npc_neptulon);
    RegisterCreatureAI(npc_ozumat);
    RegisterCreatureAI(npc_vicious_mindlasher);
    RegisterCreatureAI(npc_unyielding_behemoth);
    RegisterCreatureAI(npc_faceless_sapper);
    RegisterCreatureAI(npc_blight_of_ozumat);
}
