/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "QuestDef.h"
#include "SpellScript.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "DBCStores.h"
#include "Chat.h"
#include "WorldPacket.h"
#include "KezanOpeningRules.h"
#include <array>
#include <cmath>

/*####
## npc_defiant_troll (http://www.wowhead.com/quest=14069)
####*/

enum DefiantTrollEnum
{
    DEFFIANT_KILL_CREDIT               = 34830,
    SPELL_LIGHTNING_VISUAL             = 45870,
    SPELL_ENRAGE                       = 45111,
    QUEST_GOOD_HELP_IS_HARD_TO_FIND    = 14069,
    GO_DEPOSIT                         = 195489,
    SAY_WORK                           = 0
};

class npc_defiant_troll : public CreatureScript
{
public:
    npc_defiant_troll() : CreatureScript("npc_defiant_troll") { }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_defiant_trollAI(creature);
    }

    struct npc_defiant_trollAI : public ScriptedAI
    {
        npc_defiant_trollAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 rebuffTimer;
        bool assigned;

        void Reset () OVERRIDE
        {
            rebuffTimer = 0;
            assigned = false;
            me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            me->CastSpell(me, SPELL_ENRAGE, true);
        }

        void MovementInform(uint32 /*type*/, uint32 id) OVERRIDE
        {
            if (id == 1 && assigned)
            {
                me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_WORK_MINING);
            }
        }

        bool IsWorking() const { return assigned; }
        void BeginWork() { assigned = true; rebuffTimer = 120000; }

        bool AdjustAttitude(Player* player)
        {
            if (!player || !player->IsAlive() ||
                player->GetQuestStatus(QUEST_GOOD_HELP_IS_HARD_TO_FIND) != QUEST_STATUS_INCOMPLETE ||
                IsWorking() || !me->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !me->IsWithinLOSInMap(player))
                return false;

            BeginWork();
            player->CastSpell(me, SPELL_LIGHTNING_VISUAL, true);
            // This visual is a self-targeted permanent aura, despite the NPC
            // cast target. Bound only this application to a brief shock effect.
            if (Aura* visual = player->GetAura(SPELL_LIGHTNING_VISUAL))
            {
                visual->SetMaxDuration(1000);
                visual->SetDuration(1000);
            }
            player->KilledMonsterCredit(DEFFIANT_KILL_CREDIT, me->GetGUID());
            Talk(SAY_WORK);
            me->RemoveAllAuras();
            if (GameObject* deposit = me->FindNearestGameObject(GO_DEPOSIT, 20))
                me->GetMotionMaster()->MovePoint(1, deposit->GetPositionX() - 1.0f, deposit->GetPositionY(), deposit->GetPositionZ());

            if (player->GetQuestStatus(QUEST_GOOD_HELP_IS_HARD_TO_FIND) == QUEST_STATUS_COMPLETE)
                player->RemoveAura(SPELL_LIGHTNING_VISUAL);
            return true;
        }

        void OnSpellClick(Unit* clicker, bool& result) OVERRIDE
        {
            // The template uses NPC_FLAG_SPELLCLICK, so normal right-clicks do
            // not enter OnGossipHello. Keep both interactions on one guarded path.
            result = AdjustAttitude(clicker ? clicker->ToPlayer() : nullptr);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (rebuffTimer <= diff)
            {
                Reset();

                switch (urand(0, 2))
                {
                    case 0:
                        me->HandleEmoteCommand(EMOTE_STATE_EXCLAIM);
                        break;
                    case 1:
                        me->HandleEmoteCommand(EMOTE_STATE_DANCE);
                        break;
                    case 2:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_NONE);
                        break;
                }
                rebuffTimer = 120000; // Rebuff again in 2 minutes
            }
            else
                rebuffTimer -= diff;

            if (!UpdateVictim())
                return;

            //DoMeleeAttackIfReady();
        }
    };

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        bool adjusted = CAST_AI(npc_defiant_troll::npc_defiant_trollAI, creature->AI())->AdjustAttitude(player);
        player->CLOSE_GOSSIP_MENU();
        return adjusted;
    }
};

namespace Kezan
{
    uint32 const HomiesQuest = 14071;
    uint32 const HotRod = 34840;
    uint32 const PracticeCredit = 44175;
    struct Friend { uint32 actor; uint32 passenger; int8 seat; };
    Friend const Friends[] = {{34892,34957,1}, {34890,34959,2}, {34954,34958,3}};

    bool InCity(Player const* player)
    {
        return KezanOpening::InStartingCity(player->GetMapId(), player->GetPositionX());
    }

    bool MayUseCar(Player const* player)
    {
        return KezanOpening::MayUseCar(player->getRace() == RACE_GOBLIN, InCity(player),
            player->GetQuestStatus(HomiesQuest) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(HomiesQuest),
            player->GetQuestRewardStatus(14126));
    }

    bool PickedUp(Player const* player, uint32 entry)
    {
        if (player->GetQuestRewardStatus(HomiesQuest))
            return true;
        if (Quest const* quest = sObjectMgr->GetQuestTemplate(HomiesQuest))
            for (QuestObjective const* objective : quest->m_questObjectives)
                if (objective->Type == QUEST_OBJECTIVE_TYPE_NPC && objective->ObjectId == entry)
                    return player->GetQuestObjectiveCounter(objective->Id) >= uint32(objective->Amount);
        return false;
    }

    uint64 Owner(Creature const* creature)
    {
        if (TempSummon const* summon = creature->ToTempSummon())
        {
            if (Unit* owner = summon->GetSummoner())
            {
                if (owner->ToPlayer())
                    return owner->GetGUID();
                if (Creature* parent = owner->ToCreature())
                    if (TempSummon* root = parent->ToTempSummon())
                        return root->GetSummonerGUID();
            }
        }
        return 0;
    }
}

class npc_kezan_training_dummy : public CreatureScript
{
public:
    npc_kezan_training_dummy() : CreatureScript("npc_kezan_training_dummy") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { SetCombatMovement(false); }
        uint32 reset = 5000;
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->ClearUnitState(UNIT_STATE_EVADE);
            me->AddUnitState(UNIT_STATE_ROOT);
            me->SetFullHealth();
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            reset = 5000;
        }
        void EnterEvadeMode() OVERRIDE
        {
            // A rooted dummy must not enter the normal return-home movement.
            // Clear combat and threat without making subsequent shots evade.
            if (_EnterEvadeMode())
                Reset();
        }
        void SpellHit(Unit* caster, SpellInfo const* spell) OVERRIDE
        {
            reset = 5000;
            Player* player = caster ? caster->ToPlayer() : nullptr;
            if (!player || player->getRace() != RACE_GOBLIN || !Kezan::InCity(player))
                return;
            uint32 quest = KezanOpening::PracticeQuest(player->getClass(), spell->Id);
            if (quest && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(Kezan::PracticeCredit);
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE
        {
            reset = 5000;
            if (damage >= me->GetHealth())
                damage = me->GetHealth() > 1 ? me->GetHealth() - 1 : 0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->IsInCombat())
                return;
            if (reset > diff) { reset -= diff; return; }
            EnterEvadeMode();
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_homie : public CreatureScript
{
public:
    npc_kezan_homie() : CreatureScript("npc_kezan_homie") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        void Reset() OVERRIDE { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->ToTempSummon())
                return Kezan::Owner(me) == player->GetGUID();
            for (Kezan::Friend const& friendInfo : Kezan::Friends)
                if (me->GetEntry() == friendInfo.actor)
                    return player->getRace() == RACE_GOBLIN && Kezan::InCity(player) &&
                        player->GetQuestStatus(Kezan::HomiesQuest) == QUEST_STATUS_INCOMPLETE &&
                        !Kezan::PickedUp(player, friendInfo.passenger);
            return false;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 1000;
            if (TempSummon* summon = me->ToTempSummon())
                if (!summon->GetSummoner() || !summon->GetSummoner()->IsInWorld())
                    me->DespawnOrUnsummon();
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_hot_rod : public CreatureScript
{
public:
    npc_kezan_hot_rod() : CreatureScript("npc_kezan_hot_rod") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 500;
        uint32 parked = 0;
        std::array<uint64, 3> passengers = {{0,0,0}};
        void Reset() OVERRIDE { me->SetReactState(REACT_PASSIVE); }
        // Retain the pickup/cleanup AI while the controlling seat charms the car.
        void OnCharmed(bool) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || !Kezan::MayUseCar(player)) { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            me->setFaction(player->getFaction());
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            // Reusing the key must not leave another owned car and passengers behind.
            std::list<Creature*> cars;
            GetCreatureListWithEntryInGrid(cars, me, Kezan::HotRod, 200.0f);
            for (Creature* car : cars)
                if (car != me && Kezan::Owner(car) == owner)
                    car->DespawnOrUnsummon();
            me->UpdateObjectVisibility();
        }
        void Cleanup()
        {
            for (uint64 guid : passengers)
                if (Creature* passenger = ObjectAccessor::GetCreature(*me, guid))
                    passenger->DespawnOrUnsummon();
            passengers.fill(0);
            me->DespawnOrUnsummon();
        }
        void JustDied(Unit*) OVERRIDE { Cleanup(); }
        void OnSpellClick(Unit* clicker, bool& result) OVERRIDE
        {
            if (!clicker || clicker->GetGUID() != owner)
                result = false;
        }
        void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!apply || !player || player->GetVehicleBase() != me)
                return;
            for (Kezan::Friend const& friendInfo : Kezan::Friends)
                if (passenger->GetEntry() == friendInfo.passenger &&
                    KezanOpening::MayPickUp(owner, player->GetGUID(), true,
                        player->GetQuestStatus(Kezan::HomiesQuest) == QUEST_STATUS_INCOMPLETE,
                        Kezan::PickedUp(player, friendInfo.passenger)))
                    if (Creature* actor = me->FindNearestCreature(friendInfo.actor, 8.0f))
                        if (me->IsWithinLOSInMap(actor))
                        {
                            // The passenger has actually boarded. Keep the synthetic entry,
                            // rather than supplying the world actor's different GUID/entry.
                            player->KilledMonsterCredit(friendInfo.passenger);
                            actor->UpdateObjectVisibility();
                        }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 500;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || !Kezan::MayUseCar(player) || !me->GetVehicleKit())
            {
                Cleanup();
                return;
            }
            bool driving = player->GetVehicleBase() == me;
            if (!driving)
            {
                parked += 500;
                if (parked >= 10000) Cleanup();
                return;
            }
            parked = 0;
            for (uint8 i = 0; i < 3; ++i)
            {
                Kezan::Friend const& friendInfo = Kezan::Friends[i];
                bool pickedUp = Kezan::PickedUp(player, friendInfo.passenger);
                bool canBoard = pickedUp;
                if (!canBoard && KezanOpening::MayPickUp(owner, player->GetGUID(), driving,
                    player->GetQuestStatus(Kezan::HomiesQuest) == QUEST_STATUS_INCOMPLETE, pickedUp))
                {
                    if (Creature* actor = me->FindNearestCreature(friendInfo.actor, 8.0f))
                        canBoard = me->IsWithinLOSInMap(actor);
                }
                if (!canBoard || (passengers[i] && ObjectAccessor::GetCreature(*me, passengers[i])))
                    continue;
                if (TempSummon* passenger = me->SummonCreature(friendInfo.passenger,
                    me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(),
                    TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1800000))
                {
                    passengers[i] = passenger->GetGUID();
                    passenger->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    passenger->EnterVehicle(me, friendInfo.seat);
                }
            }
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_kezan_hot_rod_key : public SpellScriptLoader
{
public:
    spell_kezan_hot_rod_key() : SpellScriptLoader("spell_kezan_hot_rod_key") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !player->IsAlive() || !Kezan::MayUseCar(player) || player->GetVehicle())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

// https://www.wowhead.com/mop-classic/spell=66299/radio
class spell_kezan_hot_rod_radio : public SpellScriptLoader
{
public:
    spell_kezan_hot_rod_radio() : SpellScriptLoader("spell_kezan_hot_rod_radio") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Validate(SpellInfo const*) OVERRIDE
        {
            return sSoundEntriesStore.LookupEntry(23406) != nullptr;
        }
        void Play(SpellEffIndex)
        {
            Creature* car = GetCaster()->ToCreature();
            if (!car || car->GetEntry() != Kezan::HotRod || !car->GetVehicleKit())
                return;
            Unit* passenger = car->GetVehicleKit()->GetPassenger(0);
            Player* driver = passenger ? passenger->ToPlayer() : nullptr;
            if (!driver || !driver->IsAlive() || driver->GetVehicleBase() != car ||
                Kezan::Owner(car) != driver->GetGUID() || !Kezan::MayUseCar(driver))
                return;

            // Retail's radio action sends this music kit to the driver only.
            driver->GetSession()->SendPlayMusic(23406);
        }
        void Register() OVERRIDE
        {
            OnEffectHit += SpellEffectFn(Script::Play, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};


// https://www.wowhead.com/mop-classic/quest=24502/necessary-roughness
namespace KezanFootbomb
{
    uint32 const Quest = 24502;
    uint32 const ParkedBuccaneer = 48526;
    uint32 const Buccaneer = 37179;
    uint32 const Shark = 37114;
    uint32 const BoardCredit = 48271;
    uint32 const Summon = 70015;
    uint32 const Impact = 69993;
    Position const Origin = {-8250.9102f, 1484.2900f, 41.4999f, 3.14159265f};

    uint32 const FieldArea = 4822; // Kajaro Field, AreaTable.dbc

    bool InField(Creature const* car)
    {
        return car && car->GetMapId() == 648 && car->GetAreaId() == FieldArea;
    }

    // Initial positions from the eight retail Shark summon spells.
    Position const Sharks[8] =
    {
        {-8288.6201f, 1479.9700f, 43.8908f, 0.0f},
        {-8273.7500f, 1484.4600f, 42.9395f, 0.0f},
        {-8288.0801f, 1487.7200f, 43.8463f, 0.0f},
        {-8281.0400f, 1477.4900f, 43.3046f, 0.0f},
        {-8281.3301f, 1490.4100f, 43.4756f, 0.0f},
        {-8295.0996f, 1484.9100f, 44.3231f, 0.0f},
        {-8294.6602f, 1474.6801f, 44.2946f, 0.0f},
        {-8294.6104f, 1493.6700f, 44.6239f, 0.0f}
    };

    bool Eligible(Player const* player)
    {
        return player && player->IsAlive() && player->getRace() == RACE_GOBLIN &&
            Kezan::InCity(player) && player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }

    Player* Driver(Creature* car)
    {
        if (!car || car->GetEntry() != Buccaneer || !car->GetVehicleKit())
            return nullptr;
        Unit* passenger = car->GetVehicleKit()->GetPassenger(0);
        Player* player = passenger ? passenger->ToPlayer() : nullptr;
        return Eligible(player) && InField(car) && player->GetVehicleBase() == car &&
            Kezan::Owner(car) == player->GetGUID() ? player : nullptr;
    }
}


namespace KezanGoal
{
    uint32 const Quest = 28414;
    uint32 const Vehicle = 37213;
    uint32 const Target = 37203;
    uint32 const Summon = 70075;
    uint32 const Impact = 70052;
    uint32 const Dragon = 48572;
    Position const Goal = {-8385.2002f, 1482.4700f, 126.7303f, 0.0f};
    Position const DragonStart = {-8178.5898f, 1482.1400f, 83.9156f, 3.14159265f};
    // Retail's flyover and turn above Mount Kajaro.
    Position const Flight[] =
    {
        {-8307.8799f,1483.6700f,137.1010f,0.0f},
        {-8357.7393f,1482.9310f,150.9130f,0.0f},
        {-8544.1504f,1481.0601f,276.2020f,0.0f},
        {-8562.1201f,1483.9301f,283.7950f,0.0f},
        {-8644.4502f,1499.0699f,312.9230f,0.0f},
        {-8707.9805f,1559.3600f,312.9230f,0.0f},
        {-8689.6904f,1657.0800f,312.9230f,0.0f},
        {-8565.2100f,1675.9700f,285.0230f,0.0f},
        {-8311.6904f,1501.6899f,93.4830f,0.0f}
    };

    bool Eligible(Player const* player)
    {
        return player && player->IsAlive() && player->getRace() == RACE_GOBLIN &&
            Kezan::InCity(player) && player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }
    Player* Driver(Creature* car)
    {
        if (!car || car->GetEntry() != Vehicle || !car->GetVehicleKit() || !KezanFootbomb::InField(car))
            return nullptr;
        Unit* passenger = car->GetVehicleKit()->GetPassenger(0);
        Player* player = passenger ? passenger->ToPlayer() : nullptr;
        return Eligible(player) && player->GetVehicleBase() == car &&
            Kezan::Owner(car) == player->GetGUID() ? player : nullptr;
    }
    bool ScoredAt(WorldLocation const* destination)
    {
        // The target's large ring spans the space between the smokestacks.
        return destination && destination->GetExactDistSq(&Goal) <= 25.0f * 25.0f;
    }
}

class npc_kezan_parked_buccaneer : public CreatureScript
{
public:
    npc_kezan_parked_buccaneer() : CreatureScript("npc_kezan_parked_buccaneer") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return player->getRace() == RACE_GOBLIN && Kezan::InCity(player) &&
                (player->GetQuestStatus(KezanFootbomb::Quest) == QUEST_STATUS_INCOMPLETE ||
                 player->GetQuestStatus(KezanFootbomb::Quest) == QUEST_STATUS_COMPLETE ||
                 player->GetQuestStatus(KezanGoal::Quest) == QUEST_STATUS_INCOMPLETE ||
                 player->GetQuestStatus(KezanGoal::Quest) == QUEST_STATUS_COMPLETE);
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_buccaneer : public CreatureScript
{
public:
    npc_kezan_buccaneer() : CreatureScript("npc_kezan_buccaneer") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 500;
        uint32 empty = 0;
        bool started = false;
        bool cleaning = false;
        std::array<uint64, 8> sharks = {{0,0,0,0,0,0,0,0}};
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
        }
        void OnCharmed(bool) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanFootbomb::Eligible(player)) { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            me->setFaction(player->getFaction());
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            me->SetFacingTo(3.14159265f);
            me->UpdateObjectVisibility();
        }
        void Cleanup()
        {
            if (cleaning)
                return;
            cleaning = true;
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
                if (player->GetVehicleBase() == me)
                    player->ExitVehicle();
            for (uint64 guid : sharks)
                if (Creature* shark = ObjectAccessor::GetCreature(*me, guid))
                    shark->DespawnOrUnsummon();
            sharks.fill(0);
            me->DespawnOrUnsummon();
        }
        void JustDied(Unit*) OVERRIDE { Cleanup(); }
        void PassengerBoarded(Unit* passenger, int8 seat, bool apply) OVERRIDE
        {
            if (!apply || seat != 0 || !passenger || passenger->GetGUID() != owner || started)
                return;
            if (Player* player = KezanFootbomb::Driver(me))
            {
                started = true;
                // Only successful boarding earns this objective, with no group credit.
                player->KilledMonsterCredit(KezanFootbomb::BoardCredit);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 500;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            QuestStatus status = player ? player->GetQuestStatus(KezanFootbomb::Quest) : QUEST_STATUS_NONE;
            if (!player || !player->IsAlive() || !Kezan::InCity(player) || !KezanFootbomb::InField(me) ||
                (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE))
            {
                Cleanup();
                return;
            }
            if (player->GetVehicleBase() != me)
            {
                empty += 500;
                if (empty >= 1500) Cleanup();
                return;
            }
            empty = 0;
            if (!started || status != QUEST_STATUS_INCOMPLETE)
                return;
            // Keep each owner's field independent; a failed summon can be retried.
            for (uint8 i = 0; i < sharks.size(); ++i)
                if (!sharks[i])
                    if (TempSummon* shark = me->SummonCreature(KezanFootbomb::Shark,
                        KezanFootbomb::Sharks[i], TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        sharks[i] = shark->GetGUID();
                        shark->SetFacingToObject(me);
                        shark->UpdateObjectVisibility();
                    }
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_steamwheedle_shark : public CreatureScript
{
public:
    npc_kezan_steamwheedle_shark() : CreatureScript("npc_kezan_steamwheedle_shark") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 carGuid = 0;
        uint64 owner = 0;
        bool hit = false;
        uint32 check = 1000;
        uint32 turn = 0;
        uint32 nextPoint = 1;
        Position farPoint;
        Position nearPoint;
        void Reset() OVERRIDE { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Creature* car = summoner ? summoner->ToCreature() : nullptr;
            if (!KezanFootbomb::Driver(car)) { me->DespawnOrUnsummon(100); return; }
            carGuid = car->GetGUID();
            owner = Kezan::Owner(car);
            // These are hostile footbomb targets, never ordinary melee quest kills.
            me->setFaction(14);
            // Walk slowly down the field toward this encounter's own vehicle.
            // Stop short of the chassis so targets stay visible and hittable.
            me->SetWalk(true);
            me->SetSpeed(MOVE_WALK, 0.4f);
            me->GetPosition(&farPoint);
            float x, y, z;
            car->GetNearPoint(me, x, y, z, me->GetObjectSize(), 12.0f, car->GetAngle(me));
            nearPoint.Relocate(x, y, z);
            me->GetMotionMaster()->MovePoint(1, nearPoint);
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE || (id != 1 && id != 2) || hit)
                return;
            nextPoint = id == 1 ? 2 : 1;
            // Defer the next MovePoint until the current generator has finalized.
            turn = 500;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (hit)
                return;
            if (check <= diff)
            {
                check = 1000;
                if (!KezanFootbomb::Driver(ObjectAccessor::GetCreature(*me, carGuid)))
                {
                    me->DespawnOrUnsummon();
                    return;
                }
            }
            else
                check -= diff;
            if (!turn)
                return;
            if (turn > diff) { turn -= diff; return; }
            turn = 0;
            me->GetMotionMaster()->MovePoint(nextPoint, nextPoint == 1 ? nearPoint : farPoint);
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { damage = 0; }
        void SpellHit(Unit* caster, SpellInfo const* spell) OVERRIDE
        {
            Creature* car = caster ? caster->ToCreature() : nullptr;
            if (hit || !spell || spell->Id != KezanFootbomb::Impact || !car || car->GetGUID() != carGuid)
                return;
            if (Player* player = KezanFootbomb::Driver(car))
            {
                hit = true;
                me->StopMoving();
                player->KilledMonsterCredit(KezanFootbomb::Shark);
                // Play the death animation without awarding a second native kill credit.
                me->SetHealth(0);
                me->setDeathState(DeathState::JUST_DIED);
                me->DespawnOrUnsummon(1000);
            }
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_kezan_buccaneer_summon : public SpellScriptLoader
{
public:
    spell_kezan_buccaneer_summon() : SpellScriptLoader("spell_kezan_buccaneer_summon") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!KezanFootbomb::Eligible(player) || player->GetVehicle())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            // Boarding is asynchronous; reject a second click while the first
            // owned vehicle is still waiting for its passenger.
            std::list<Creature*> cars;
            GetCreatureListWithEntryInGrid(cars, player, KezanFootbomb::Buccaneer, 100.0f);
            for (Creature* car : cars)
                if (Kezan::Owner(car) == player->GetGUID())
                    return SpellCastResult::SPELL_FAILED_NOT_READY;
            Creature* parked = player->FindNearestCreature(KezanFootbomb::ParkedBuccaneer, INTERACTION_DISTANCE);
            return parked && player->IsWithinLOSInMap(parked) ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_HERE;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_kezan_buccaneer_board_credit : public SpellScriptLoader
{
public:
    spell_kezan_buccaneer_board_credit() : SpellScriptLoader("spell_kezan_buccaneer_board_credit") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Credit(SpellEffIndex effIndex)
        {
            // The native ride spell also has a group kill-credit effect. The
            // vehicle's PassengerBoarded hook awards personal credit instead.
            PreventHitDefaultEffect(effIndex);
        }
        void Register() OVERRIDE
        {
            OnEffectHitTarget += SpellEffectFn(Script::Credit, EFFECT_2, SPELL_EFFECT_KILL_CREDIT);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_kezan_footbomb_impact : public SpellScriptLoader
{
public:
    spell_kezan_footbomb_impact() : SpellScriptLoader("spell_kezan_footbomb_impact") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Select(std::list<WorldObject*>& targets)
        {
            Creature* car = GetCaster()->ToCreature();
            if (!KezanFootbomb::Driver(car)) { targets.clear(); return; }
            targets.remove_if([car](WorldObject* object)
            {
                Creature* shark = object->ToCreature();
                TempSummon* summon = shark ? shark->ToTempSummon() : nullptr;
                return !shark || shark->GetEntry() != KezanFootbomb::Shark ||
                    !shark->IsAlive() || !summon || summon->GetSummonerGUID() != car->GetGUID();
            });
        }
        void Detonate(SpellEffIndex)
        {
            Creature* car = GetCaster()->ToCreature();
            WorldLocation const* destination = GetHitDest();
            if (!destination)
                destination = GetExplTargetDest();
            if (!KezanFootbomb::Driver(car) || !destination)
                return;
            // Check the targets' current footprint when the missile lands. The
            // visual burst may be above their feet on the sloping field.
            std::list<Creature*> sharks;
            GetCreatureListWithEntryInGrid(sharks, car, KezanFootbomb::Shark, 100.0f);
            for (Creature* shark : sharks)
                if (TempSummon* summon = shark->ToTempSummon())
                    if (summon->GetSummonerGUID() == car->GetGUID() && shark->IsAlive() &&
                        shark->GetDistance2d(destination->GetPositionX(), destination->GetPositionY()) <= 3.0f &&
                        std::fabs(shark->GetPositionZ() - destination->GetPositionZ()) <= 6.0f)
                        shark->AI()->SpellHit(car, GetSpellInfo());
        }
        void Register() OVERRIDE
        {
            OnEffectHit += SpellEffectFn(Script::Detonate, EFFECT_0, SPELL_EFFECT_DUMMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Select, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};


// https://www.wowhead.com/mop-classic/quest=28414/fourth-and-goal
class npc_kezan_goal_actor : public CreatureScript
{
public:
    npc_kezan_goal_actor() : CreatureScript("npc_kezan_goal_actor") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 wait = 1200;
        uint8 point = 0;
        bool moving = false;
        void Reset() OVERRIDE { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Creature* car = summoner ? summoner->ToCreature() : nullptr;
            if (!car || car->GetEntry() != KezanGoal::Vehicle) { me->DespawnOrUnsummon(100); return; }
            owner = Kezan::Owner(car);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            if (me->GetEntry() == KezanGoal::Dragon)
            {
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetSpeed(MOVE_FLIGHT, 6.3f);
            }
            me->UpdateObjectVisibility();
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type == POINT_MOTION_TYPE && moving && id == uint32(point + 1))
            {
                ++point;
                moving = false;
                wait = 50;
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->GetEntry() != KezanGoal::Dragon || moving || point >= sizeof(KezanGoal::Flight)/sizeof(Position))
                return;
            if (wait > diff) { wait -= diff; return; }
            moving = true;
            me->GetMotionMaster()->MovePoint(point + 1, KezanGoal::Flight[point], false);
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { damage = 0; }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_goal_buccaneer : public CreatureScript
{
public:
    npc_kezan_goal_buccaneer() : CreatureScript("npc_kezan_goal_buccaneer") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint64 target = 0;
        uint64 dragon = 0;
        uint32 check = 500;
        uint32 empty = 0;
        uint32 scene = 0;
        bool scored = false;
        bool attack = false;
        bool sound = false;
        bool quake = false;
        bool cleaning = false;
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
        }
        void OnCharmed(bool) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanGoal::Eligible(player)) { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            me->setFaction(player->getFaction());
            me->SetFacingTo(KezanFootbomb::Origin.GetOrientation());
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            me->UpdateObjectVisibility();
            // Native summon properties create an allied vehicle without a rider.
            player->EnterVehicle(me, 0);
        }
        void PassengerBoarded(Unit* passenger, int8 seat, bool apply) OVERRIDE
        {
            if (!apply || seat != 0 || !passenger || passenger->GetGUID() != owner || target)
                return;
            if (KezanGoal::Driver(me))
                if (TempSummon* marker = me->SummonCreature(KezanGoal::Target, KezanGoal::Goal,
                    TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                    target = marker->GetGUID();
        }
        void Cleanup()
        {
            if (cleaning)
                return;
            cleaning = true;
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
                if (player->GetVehicleBase() == me)
                    player->ExitVehicle();
            for (uint64 guid : {target, dragon})
                if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                    actor->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        }
        void JustDied(Unit*) OVERRIDE { Cleanup(); }
        void DoAction(int32 action) OVERRIDE
        {
            Player* player = KezanGoal::Driver(me);
            if (action != 1 || scored || !player)
                return;
            scored = true;
            if (TempSummon* actor = me->SummonCreature(KezanGoal::Dragon, KezanGoal::DragonStart,
                TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                dragon = actor->GetGUID();
            player->KilledMonsterCredit(KezanGoal::Target);
            if (Creature* marker = ObjectAccessor::GetCreature(*me, target))
                marker->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (scored)
                scene += diff;
            if (check > diff) { check -= diff; return; }
            check = 500;
            QuestStatus status = player ? player->GetQuestStatus(KezanGoal::Quest) : QUEST_STATUS_NONE;
            if (!player || !player->IsAlive() || !Kezan::InCity(player) || !KezanFootbomb::InField(me) ||
                (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE &&
                 !(scored && player->GetQuestRewardStatus(KezanGoal::Quest))))
            {
                Cleanup();
                return;
            }
            if (!scored)
            {
                if (player->GetVehicleBase() != me)
                {
                    empty += 500;
                    if (empty >= 1500) Cleanup();
                }
                else
                    empty = 0;
                return;
            }
            if (!attack && scene >= 10400)
            {
                attack = true;
                if (Creature* actor = ObjectAccessor::GetCreature(*me, dragon))
                {
                    actor->CastSpell(actor, 66858, true);
                    WorldPacket packet;
                    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_YELL, Language::LANG_UNIVERSAL,
                        actor, player, "The sun has set on this mortal world, fools. Make peace with your end, for the hour of twilight falls!");
                    player->GetSession()->SendPacket(&packet);
                }
            }
            if (!sound && scene >= 26500)
            {
                sound = true;
                me->PlayDirectSound(23230, player);
            }
            if (!quake && scene >= 28800)
            {
                quake = true;
                player->CastSpell(player, 90615, true);
            }
            if (scene >= 32000)
                Cleanup();
        }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_kezan_goal_summon : public SpellScriptLoader
{
public:
    spell_kezan_goal_summon() : SpellScriptLoader("spell_kezan_goal_summon") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!KezanGoal::Eligible(player) || player->GetVehicle())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            Creature* parked = player->FindNearestCreature(KezanFootbomb::ParkedBuccaneer, INTERACTION_DISTANCE);
            if (!parked || !player->IsWithinLOSInMap(parked))
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            std::list<Creature*> cars;
            GetCreatureListWithEntryInGrid(cars, player, KezanGoal::Vehicle, 100.0f);
            for (Creature* car : cars)
                if (Kezan::Owner(car) == player->GetGUID())
                    return SpellCastResult::SPELL_FAILED_NOT_READY;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Place(SpellDestination& destination) { destination.Relocate(KezanFootbomb::Origin); }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::Place, EFFECT_0, TARGET_DEST_CASTER);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_kezan_goal_impact : public SpellScriptLoader
{
public:
    spell_kezan_goal_impact() : SpellScriptLoader("spell_kezan_goal_impact") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Detonate(SpellEffIndex)
        {
            Creature* car = GetCaster()->ToCreature();
            WorldLocation const* destination = GetHitDest();
            if (!destination) destination = GetExplTargetDest();
            if (KezanGoal::Driver(car) && KezanGoal::ScoredAt(destination))
                car->AI()->DoAction(1);
        }
        void Select(std::list<WorldObject*>& targets) { targets.clear(); }
        void Register() OVERRIDE
        {
            OnEffectHit += SpellEffectFn(Script::Detonate, EFFECT_0, SPELL_EFFECT_DUMMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Select, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_kezan_opening : public PlayerScript
{
public:
    player_kezan_opening() : PlayerScript("player_kezan_opening") { }
    void OnLogin(Player* player, bool) OVERRIDE
    {
        // Recover an infinite copy saved by an older version of the quest script.
        if (player->getRace() == RACE_GOBLIN && Kezan::InCity(player))
            player->RemoveAura(SPELL_LIGHTNING_VISUAL);
    }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == Kezan::HomiesQuest)
            player->UpdateObjectVisibility();
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == Kezan::HomiesQuest)
        {
            if (Creature* car = player->GetVehicleCreatureBase())
                if (car->GetEntry() == Kezan::HotRod && Kezan::Owner(car) == player->GetGUID())
                    player->ExitVehicle();
            player->UpdateObjectVisibility();
        }
    }
};

void AddSC_kezan()
{
    new npc_defiant_troll();
    new npc_kezan_training_dummy();
    new npc_kezan_homie();
    new npc_kezan_hot_rod();
    new spell_kezan_hot_rod_key();
    new spell_kezan_hot_rod_radio();
    new npc_kezan_parked_buccaneer();
    new npc_kezan_buccaneer();
    new npc_kezan_steamwheedle_shark();
    new spell_kezan_buccaneer_summon();
    new spell_kezan_buccaneer_board_credit();
    new spell_kezan_footbomb_impact();
    new npc_kezan_goal_actor();
    new npc_kezan_goal_buccaneer();
    new spell_kezan_goal_summon();
    new spell_kezan_goal_impact();
    new player_kezan_opening();
}
