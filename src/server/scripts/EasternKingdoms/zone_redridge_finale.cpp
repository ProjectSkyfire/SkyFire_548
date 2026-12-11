/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "GameObject.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "GossipDef.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "redridge_finale_rules.h"
#include <cmath>
#include <list>
#include <map>
#include <mutex>

namespace RedridgeFinale
{
    enum : uint32 { TankQuest = 26708, Showdown = 26713, DragonQuest = 26714,
        Tank = 43734, TankGunner = 43744, TankGun = 43745, Invader = 43775,
        Dragon = 43496, TankObjective = 266645, SteamPressureDisplay = 61 };
    uint32 const Members[] = {43812, 43826, 43827, 43828, 43829};
    uint32 const SummonMembers[] = {82002, 82004, 82005, 82007, 82008};
    bool InLog(Player const* player, uint32 quest)
    {
        QuestStatus status = player->GetQuestStatus(quest);
        return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
    }
    Creature* Owned(Player* player, uint32 entry)
    {
        std::list<Creature*> nearby;
        GetCreatureListWithEntryInGrid(nearby, player, entry, 180.0f);
        for (Creature* npc : nearby)
            if (npc->IsAlive() && (npc->GetOwnerGUID() == player->GetGUID() ||
                (npc->ToTempSummon() && npc->ToTempSummon()->GetSummonerGUID() == player->GetGUID()))) return npc;
        return nullptr;
    }
    bool Participant(Player* player, WorldObject* scene)
    {
        return player && player->IsAlive() && player->GetZoneId() == 44 &&
            player->GetQuestStatus(DragonQuest) == QUEST_STATUS_INCOMPLETE && scene->IsWithinDistInMap(player, 150.0f);
    }
    bool InvasionArea(WorldObject const* object)
    {
        return object->GetMapId() == 0 && object->GetPositionX() > -9480 && object->GetPositionX() < -9050 &&
            object->GetPositionY() > -3510 && object->GetPositionY() < -3050;
    }
    void StartTank(Player* player)
    {
        if (!player->IsAlive() || player->IsInCombat() || player->GetVehicle() || player->GetMapId() != 0 ||
            player->GetQuestStatus(TankQuest) != QUEST_STATUS_INCOMPLETE || !player->FindNearestCreature(43733, 25.0f)) return;
        Creature* tank = Owned(player, Tank);
        if (!tank)
            tank = player->SummonCreature(Tank, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1200000);
        if (tank && tank->GetVehicleKit() && tank->IsWithinDistInMap(player, 15.0f))
        {
            if (player->IsMounted()) player->Dismount();
            player->EnterVehicle(tank, 0);
        }
    }
    void SyncMembers(Player* player)
    {
        bool active = player->IsAlive() && player->GetZoneId() == 44 &&
            (InLog(player, Showdown) || player->GetQuestStatus(DragonQuest) == QUEST_STATUS_INCOMPLETE);
        Creature* dragon = Owned(player, Dragon);
        bool outro = dragon && dragon->AI()->GetData(1) == DragonSequence::Outro;
        for (uint8 i = 0; i < 5; ++i)
        {
            Creature* member = Owned(player, Members[i]);
            if (!active && member) member->DespawnOrUnsummon();
            else if (active && !outro && !member) player->CastSpell(player, SummonMembers[i], true);
        }
    }
}

void StartRedridgeSiegeTank(Player* player) { RedridgeFinale::StartTank(player); }

class npc_redridge_siege_tank : public CreatureScript
{
public:
    npc_redridge_siege_tank() : CreatureScript("npc_redridge_siege_tank") { }
    bool OnGossipHello(Player* player, Creature* tank) OVERRIDE
    {
        if (tank->GetOwnerGUID() == player->GetGUID() && player->IsAlive() &&
            RedridgeFinale::InLog(player, RedridgeFinale::TankQuest) && !player->GetVehicle()) player->EnterVehicle(tank, 0);
        return true;
    }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        uint64 owner = 0, gunGuid = 0, gunnerGuid = 0;
        uint32 wave = 1500, gun = 500, idle = 0;
        bool boarded = false;
        // Keep the encounter AI while the owner controls the driver seat.
        void OnCharmed(bool /*apply*/) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID();me->SetOwnerGUID(owner);
            me->setFaction(summoner->getFaction());me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            // Ram consumes energy shown as Steam Pressure. Start each new tank
            // with a full reserve and retain normal vehicle regeneration.
            me->setPowerType(POWER_ENERGY);
            me->SetUInt32Value(UNIT_FIELD_OVERRIDE_DISPLAY_POWER_ID, RedridgeFinale::SteamPressureDisplay);
            me->SetMaxPower(POWER_ENERGY, 100);
            me->SetPower(POWER_ENERGY, 100);
            me->SetFlag(UNIT_FIELD_FLAGS2, UNIT_FLAG2_REGENERATE_POWER);
        }
        void JustSummoned(Creature* summon) OVERRIDE
        {
            if (summon->GetEntry() == RedridgeFinale::Invader) summons.Summon(summon);
        }
        void SummonedCreatureDespawn(Creature* summon) OVERRIDE { summons.Despawn(summon); }
        void RemoveCrew()
        {
            if (Creature* gunner = ObjectAccessor::GetCreature(*me, gunnerGuid)) gunner->DespawnOrUnsummon();
            if (Creature* weapon = ObjectAccessor::GetCreature(*me, gunGuid)) weapon->DespawnOrUnsummon();
            gunnerGuid = gunGuid = 0;
        }
        void BoardCrew()
        {
            if (!me->GetVehicleKit()) return;
            Creature* weapon = ObjectAccessor::GetCreature(*me, gunGuid);
            if (!weapon)
            {
                RemoveCrew();
                weapon = me->SummonCreature(RedridgeFinale::TankGun, *me, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
                if (!weapon) return;
                gunGuid = weapon->GetGUID();
                weapon->EnterVehicle(me, 7);
            }
            if (!ObjectAccessor::GetCreature(*me, gunnerGuid))
                if (Creature* gunner = me->SummonCreature(RedridgeFinale::TankGunner, *me, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                {
                    gunnerGuid = gunner->GetGUID();
                    gunner->EnterVehicle(me, 1);
                }
        }
        void GetPassengerEnterPosition(Unit* passenger, int8, Position& pos) OVERRIDE
        {
            // Both roof seats use the tank model's top attachment. Keeshan stands
            // at the rear of the half-scale gun instead of riding its missing seat.
            if (passenger->GetEntry() == RedridgeFinale::TankGun) pos.Relocate(0.0f, 0.0f, 0.0f, 0.0f);
            else if (passenger->GetEntry() == RedridgeFinale::TankGunner) pos.Relocate(-0.83f, 0.0f, 0.0f, 0.0f);
        }
        void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
        {
            if (passenger->GetGUID() != owner) return;
            boarded = apply;
            if (apply) BoardCrew();
            else { summons.DespawnAll(); RemoveCrew(); idle = 0; }
        }
        void Cleanup()
        {
            summons.DespawnAll();
            RemoveCrew();
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
                if (player->GetVehicleBase() == me) { player->ExitVehicle();player->SetClientControl(player, 1); }
            me->DespawnOrUnsummon();
        }
        void JustDied(Unit*) OVERRIDE { Cleanup(); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || player->GetZoneId() != 44 ||
                !RedridgeFinale::InLog(player, RedridgeFinale::TankQuest) || !me->IsWithinDistInMap(player, 150.0f)) { Cleanup();return; }
            if (!boarded || player->GetVehicleBase() != me)
            {
                idle += diff;
                if (idle >= 180000) Cleanup();
                return;
            }
            idle = 0;
            BoardCrew();
            if (player->GetQuestStatus(RedridgeFinale::TankQuest) == QUEST_STATUS_COMPLETE)
            { summons.DespawnAll();return; }
            if (!RedridgeFinale::InvasionArea(me)) { summons.DespawnAll();return; }
            std::list<Creature*> nearby;
            GetCreatureListWithEntryInGrid(nearby, me, RedridgeFinale::Invader, 90.0f);
            unsigned living = 0;
            Creature* target = nullptr;
            for (Creature* invader : nearby)
                if (invader->IsAlive() && invader->ToTempSummon() && invader->ToTempSummon()->GetSummonerGUID() == me->GetGUID())
                {
                    ++living;
                    if (!target || me->GetDistance(invader) < me->GetDistance(target)) target = invader;
                }
            if (wave > diff) wave -= diff;
            else
            {
                wave = 2500;
                unsigned count = RedridgeFinale::WaveSize(player->GetQuestObjectiveCounter(RedridgeFinale::TankObjective), living);
                for (unsigned i = 0; i < count; ++i)
                {
                    float angle = me->GetOrientation() + frand(-0.7f, 0.7f);
                    float distance = frand(18.0f, 28.0f);
                    float x = me->GetPositionX() + std::cos(angle) * distance;
                    float y = me->GetPositionY() + std::sin(angle) * distance;
                    float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, me->GetPositionZ() + 15.0f);
                    if (z <= INVALID_HEIGHT || std::fabs(z - me->GetPositionZ()) > 12.0f) continue;
                    me->SummonCreature(RedridgeFinale::Invader, x, y, z + 0.2f, angle + float(M_PI),
                        TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000);
                }
            }
            if (gun > diff) gun -= diff;
            else
            {
                gun = 500;
                if (target)
                    if (Creature* weapon = ObjectAccessor::GetCreature(*me, gunGuid))
                        if (weapon->GetVehicleBase() == me)
                            if (Creature* gunner = ObjectAccessor::GetCreature(*me, gunnerGuid))
                                if (gunner->GetVehicleBase() == me)
                                {
                                    weapon->SetFacingToObject(target);
                                    // Keep the shot on the gun, but attribute damage to the
                                    // player-controlled tank for normal kill and quest credit.
                                    weapon->CastSpell(target, 81870, true, nullptr, nullptr, me->GetGUID());
                                }
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

// Both accessories belong to the driver's personal tank encounter.
class npc_redridge_tank_passenger : public CreatureScript
{
public:
    npc_redridge_tank_passenger() : CreatureScript("npc_redridge_tank_passenger") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        void OnCharmed(bool /*apply*/) OVERRIDE { }
        void IsSummonedBy(Unit* tank) OVERRIDE
        {
            owner = tank->GetOwnerGUID();
            me->SetOwnerGUID(owner);
            me->setFaction(tank->getFaction());
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner == player->GetGUID(); }
        void UpdateAI(uint32) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_redridge_siege_invader : public CreatureScript
{
public:
    npc_redridge_siege_invader() : CreatureScript("npc_redridge_siege_invader") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 tankGuid = 0;
        uint32 check = 1000;
        void IsSummonedBy(Unit* tank) OVERRIDE
        {
            tankGuid = tank->GetGUID();me->SetOwnerGUID(0);me->SetReactState(REACT_AGGRESSIVE);
            me->SetWalk(false);AttackStart(tank);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            Creature* tank = ObjectAccessor::GetCreature(*me, tankGuid);
            return tank && tank->GetOwnerGUID() == player->GetGUID();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) check -= diff;
            else
            {
                check = 1000;
                Creature* tank = ObjectAccessor::GetCreature(*me, tankGuid);
                if (!tank || !tank->IsAlive() || !tank->GetVehicleKit() || !tank->GetVehicleKit()->GetPassenger(0))
                { me->DespawnOrUnsummon();return; }
                if (!me->GetVictim()) AttackStart(tank);
            }
            if (UpdateVictim()) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_redridge_finale_companion : public CreatureScript
{
public:
    npc_redridge_finale_companion() : CreatureScript("npc_redridge_finale_companion") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 1000, spell = 2000;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner == player->GetGUID(); }
        void Follow(Player* player)
        {
            uint8 slot = 0;
            for (uint8 i = 0; i < 5; ++i) if (RedridgeFinale::Members[i] == me->GetEntry()) slot = i;
            me->SetWalk(false);me->SetSpeed(MOVE_RUN, player->GetSpeedRate(MOVE_RUN), true);
            me->GetMotionMaster()->MoveFollow(player, 3.0f + slot, 1.0f + slot * 1.1f);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID();me->SetOwnerGUID(owner);me->setFaction(summoner->getFaction());
            me->SetReactState(REACT_DEFENSIVE);
            if (Player* player = summoner->ToPlayer()) Follow(player);
        }
        void EnterEvadeMode() OVERRIDE
        {
            me->CombatStop(true);me->DeleteThreatList();
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner)) Follow(player);
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE
        {
            if (damage >= me->GetHealth()) damage = me->GetHealth() > 1 ? me->GetHealth() - 1 : 0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (check > diff) check -= diff;
            else
            {
                check = 1000;
                if (!player || !player->IsAlive() || player->GetZoneId() != 44 || !me->IsWithinDistInMap(player, 150.0f) ||
                    !(RedridgeFinale::InLog(player, RedridgeFinale::Showdown) ||
                    player->GetQuestStatus(RedridgeFinale::DragonQuest) == QUEST_STATUS_INCOMPLETE))
                { me->DespawnOrUnsummon();return; }
                if (!me->IsInCombat()) Follow(player);
            }
            if (player && !me->GetVictim())
                if (Unit* attacker = player->getAttackerForHelper())
                    if (me->IsValidAttackTarget(attacker) && me->IsWithinDistInMap(attacker, 45.0f)) AttackStart(attacker);
            if (!UpdateVictim()) return;
            if (spell > diff) spell -= diff;
            else
            {
                spell = 5000;
                if (me->GetEntry() == 43826) DoCastVictim(81029);
                if (me->GetEntry() == 43827 && player && player->HealthBelowPct(80)) DoCast(player, 82019);
            }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_redridge_darkblaze : public CreatureScript
{
public:
    npc_redridge_darkblaze() : CreatureScript("npc_redridge_darkblaze") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 landing = 3000, breath = 6000;
        Position ground;
        RedridgeFinale::DragonSequence sequence;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner == player->GetGUID(); }
        uint32 GetData(uint32 id) const OVERRIDE { return id == 1 ? uint32(sequence.GetPhase()) : 0; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID();me->SetOwnerGUID(0);ground.Relocate(me);
            me->SetReactState(REACT_PASSIVE);me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetInhabitType(INHABIT_AIR);me->SetCanFly(true);me->SetDisableGravity(true);
            me->NearTeleportTo(ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ() + 18.0f, ground.GetOrientation());
            me->GetMotionMaster()->MovePoint(1, ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ());
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE
        {
            if (sequence.GetPhase() != RedridgeFinale::DragonSequence::Combat) { damage = 0;return; }
            if (sequence.Damage(me->GetHealth(), me->GetMaxHealth(), damage))
            {
                damage = std::min<uint32>(damage, me->GetHealth() > 1 ? me->GetHealth() - 1 : 0);
                me->AttackStop();me->CombatStop(true);me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
        }
        void EnterEvadeMode() OVERRIDE
        {
            // Keep ordinary combat evades recoverable by using the horn again.
            if (sequence.GetPhase() == RedridgeFinale::DragonSequence::Combat) me->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!RedridgeFinale::Participant(player, me)) { sequence.Update(diff, false);me->DespawnOrUnsummon();return; }
            if (sequence.GetPhase() == RedridgeFinale::DragonSequence::Landing)
            {
                if (landing > diff) { landing -= diff;return; }
                me->NearTeleportTo(ground.GetPositionX(), ground.GetPositionY(), ground.GetPositionZ(), ground.GetOrientation());
                me->SetInhabitType(INHABIT_GROUND);me->SetCanFly(false);me->SetDisableGravity(false);
                me->SetHomePosition(ground);me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_AGGRESSIVE);sequence.Land();
                Creature* keeshan = RedridgeFinale::Owned(player, 43812);
                AttackStart(keeshan ? static_cast<Unit*>(keeshan) : static_cast<Unit*>(player));
                for (uint32 entry : RedridgeFinale::Members)
                    if (Creature* member = RedridgeFinale::Owned(player, entry)) member->AI()->AttackStart(me);
                return;
            }
            unsigned actions = sequence.Update(diff, true);
            if (actions & RedridgeFinale::DragonSequence::Burn)
            {
                if (SpellInfo const* visual = sSpellMgr->GetSpellInfo(82068))
                    me->SendPlaySpellVisual(visual->SpellVisual[0], uint64(0), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0.0f, true);
                for (uint32 entry : {43826u, 43827u, 43828u, 43829u})
                    if (Creature* member = RedridgeFinale::Owned(player, entry)) member->DespawnOrUnsummon();
            }
            if (actions & RedridgeFinale::DragonSequence::Leap)
                if (Creature* keeshan = RedridgeFinale::Owned(player, 43812))
                { keeshan->CombatStop(true);keeshan->GetMotionMaster()->MoveJump(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 3, 12, 8); }
            if (actions & RedridgeFinale::DragonSequence::Depart)
            {
                me->SetInhabitType(INHABIT_AIR);me->SetCanFly(true);me->SetDisableGravity(true);
                me->GetMotionMaster()->MovePoint(2, ground.GetPositionX() - 8, ground.GetPositionY() + 30, ground.GetPositionZ() + 20);
                if (Creature* keeshan = RedridgeFinale::Owned(player, 43812)) keeshan->DespawnOrUnsummon(1000);
            }
            if (actions & RedridgeFinale::DragonSequence::Credit)
            {
                player->KilledMonsterCredit(RedridgeFinale::Dragon);
                me->DespawnOrUnsummon();return;
            }
            if (sequence.GetPhase() != RedridgeFinale::DragonSequence::Combat) return;
            if (!UpdateVictim()) return;
            if (breath > diff) breath -= diff;
            else { breath = 9000;DoCastVictim(8873); }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_redridge_darkblaze_horn : public GameObjectScript
{
public:
    go_redridge_darkblaze_horn() : GameObjectScript("go_redridge_darkblaze_horn") { }
    bool OnGossipHello(Player* player, GameObject* horn) OVERRIDE
    {
        if (!player->IsAlive() || player->IsInCombat() || player->GetQuestStatus(RedridgeFinale::DragonQuest) != QUEST_STATUS_INCOMPLETE ||
            RedridgeFinale::Owned(player, RedridgeFinale::Dragon)) return true;
        RedridgeFinale::SyncMembers(player);
        player->SummonCreature(RedridgeFinale::Dragon, horn->GetPositionX(), horn->GetPositionY(), horn->GetPositionZ(),
            horn->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 300000);
        return true;
    }
};

class player_redridge_finale : public PlayerScript
{
public:
    player_redridge_finale() : PlayerScript("player_redridge_finale") { }
    std::map<uint64, uint32> timers;
    std::mutex mutex;
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == RedridgeFinale::TankQuest) RedridgeFinale::StartTank(player);
        if (quest->GetQuestId() == RedridgeFinale::Showdown || quest->GetQuestId() == RedridgeFinale::DragonQuest) RedridgeFinale::SyncMembers(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == 26545)
        {
            if (Creature* troteman = player->FindNearestCreature(43221, 25.0f))
                if (Quest const* next = sObjectMgr->GetQuestTemplate(26567))
                    if (player->CanTakeQuest(next, false))
                        player->PlayerTalkClass->SendQuestGiverQuestDetails(next, troteman->GetGUID(), true);
        }
        if (quest->GetQuestId() == 26694)
            if (Quest const* next = sObjectMgr->GetQuestTemplate(RedridgeFinale::TankQuest))
                if (player->CanTakeQuest(next, false) && player->CanAddQuest(next, false))
                {
                    player->AddQuest(next, player);
                    player->PlayerTalkClass->SendQuestGiverQuestDetails(next, player->GetGUID(), true);
                }
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetZoneId() != 44 ||
            !(RedridgeFinale::InLog(player, RedridgeFinale::Showdown) ||
              RedridgeFinale::InLog(player, RedridgeFinale::DragonQuest))) return;
        {
            std::lock_guard<std::mutex> lock(mutex);
            uint32& timer = timers[player->GetGUID()];
            if (timer > diff) { timer -= diff;return; }timer = 5000;
        }
        RedridgeFinale::SyncMembers(player);
    }
    void OnLogout(Player* player) OVERRIDE { std::lock_guard<std::mutex> lock(mutex);timers.erase(player->GetGUID()); }
};

void AddSC_redridge_finale()
{
    new npc_redridge_siege_tank();new npc_redridge_siege_invader();new npc_redridge_tank_passenger();
    new npc_redridge_finale_companion();new npc_redridge_darkblaze();
    new go_redridge_darkblaze_horn();new player_redridge_finale();
}
