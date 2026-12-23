/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SmartAI.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "QuestDef.h"
#include "SpellScript.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "WorldSession.h"
#include "DBCStores.h"
#include "Chat.h"
#include "WorldPacket.h"
#include "KezanOpeningRules.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>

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

namespace KezanRobbing
{
    uint32 const Quest = 14121;
    uint32 const Looter = 35234;
    uint32 const Loot = 47530;
    uint32 const Collect = 67041;

    bool Active(Player const* player)
    {
        return player->IsAlive() && player->getRace() == RACE_GOBLIN && Kezan::InCity(player) &&
            player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE && player->HasQuestForItem(Loot);
    }

    bool Crosses(Position const& from, Position const& to, Position const& target)
    {
        float dx = to.GetPositionX() - from.GetPositionX();
        float dy = to.GetPositionY() - from.GetPositionY();
        float lengthSq = dx * dx + dy * dy;
        // Require driving, and never sweep across a teleport or map transition.
        if (lengthSq < 0.0025f || lengthSq > 625.0f) return false;
        float t = ((target.GetPositionX() - from.GetPositionX()) * dx +
            (target.GetPositionY() - from.GetPositionY()) * dy) / lengthSq;
        t = std::max(0.0f, std::min(1.0f, t));
        float x = from.GetPositionX() + t * dx - target.GetPositionX();
        float y = from.GetPositionY() + t * dy - target.GetPositionY();
        float z = from.GetPositionZ() + t * (to.GetPositionZ() - from.GetPositionZ());
        return x * x + y * y <= 9.0f && std::fabs(z - target.GetPositionZ()) <= 3.0f;
    }
}

class npc_kezan_hired_looter : public CreatureScript
{
public:
    npc_kezan_hired_looter() : CreatureScript("npc_kezan_hired_looter") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool collected = false;
        bool awarded = false;
        uint64 driver = 0;
        uint32 pending = 0;
        uint32 reaction = 0;
        uint32 removal = 0;
        void Reset() OVERRIDE
        {
            // Evade and movement resets must not reopen a pending or consumed victim.
            if (collected) return;
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->SetReactState(REACT_DEFENSIVE);
        }
        void JustRespawned() OVERRIDE
        {
            collected = awarded = false;
            driver = pending = reaction = removal = 0;
            Reset();
        }
        bool Awaiting(Player const* player) const
        {
            return collected && !awarded && player && player->GetGUID() == driver;
        }
        void Release()
        {
            collected = awarded = false;
            driver = pending = reaction = removal = 0;
            Reset();
            me->GetMotionMaster()->Initialize();
        }
        void Delivery(Player* player, bool success)
        {
            if (!Awaiting(player)) return;
            if (!success) { Release(); return; }
            awarded = true;
            pending = 0;
            reaction = 100;
            removal = 2000;
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            QuestStatus status = player->GetQuestStatus(KezanRobbing::Quest);
            return player->getRace() == RACE_GOBLIN && Kezan::InCity(player) &&
                (status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE);
        }
        bool RunOver(Player* player, Creature* car)
        {
            if (collected || !me->IsAlive() || !KezanRobbing::Active(player)) return false;
            ItemPosCountVec destination;
            InventoryResult result = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, destination, KezanRobbing::Loot, 1);
            if (result != EQUIP_ERR_OK)
            {
                player->SendEquipError(result, nullptr, nullptr, KezanRobbing::Loot);
                return false;
            }
            // Reserve before casting: spell 67041 has speed and delivers on a later update.
            collected = true;
            driver = player->GetGUID();
            pending = 3000;
            me->CombatStop(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->GetMotionMaster()->Clear();
            me->KnockbackFrom(car->GetPositionX(), car->GetPositionY(), 8.0f, 4.0f);
            player->CastSpell(player, KezanRobbing::Collect, true, nullptr, nullptr, me->GetGUID());
            return true;
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { if (collected) damage = 0; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (collected)
            {
                if (!awarded)
                {
                    if (pending <= diff) me->DespawnOrUnsummon(); else pending -= diff;
                    return;
                }
                if (reaction)
                {
                    if (reaction <= diff)
                    {
                        if (Player* player = ObjectAccessor::GetPlayer(*me, driver)) Talk(0, player);
                        reaction = 0;
                    }
                    else reaction -= diff;
                }
                if (removal <= diff) me->DespawnOrUnsummon(); else removal -= diff;
                return;
            }
            if (UpdateVictim()) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_kezan_stolen_loot : public SpellScriptLoader
{
public:
    spell_kezan_stolen_loot() : SpellScriptLoader("spell_kezan_stolen_loot") { }
    class Script : public SpellScript
    {
    public:
        PrepareSpellScript(Script);
        uint32 before = 0;
        bool eligible = false;
        npc_kezan_hired_looter::AI* Victim()
        {
            Creature* looter = GetOriginalCaster() ? GetOriginalCaster()->ToCreature() : nullptr;
            return looter && looter->IsAlive() && looter->GetEntry() == KezanRobbing::Looter && looter->IsAIEnabled ?
                dynamic_cast<npc_kezan_hired_looter::AI*>(looter->AI()) : nullptr;
        }
        void Before(SpellEffIndex effect)
        {
            Player* player = GetHitPlayer();
            auto* ai = Victim();
            // Recheck on delivery: another queued hit may already have filled the objective.
            eligible = player && ai && ai->Awaiting(player) && KezanRobbing::Active(player);
            if (!eligible) { PreventHitDefaultEffect(effect); return; }
            before = player->GetItemCount(KezanRobbing::Loot);
        }
        void After()
        {
            if (auto* ai = Victim())
                if (Player* player = GetHitPlayer())
                    ai->Delivery(player, eligible && player->GetItemCount(KezanRobbing::Loot) > before);
        }
        void Register() OVERRIDE
        {
            OnEffectHitTarget += SpellEffectFn(Script::Before, EFFECT_0, SPELL_EFFECT_CREATE_ITEM);
            AfterHit += SpellHitFn(Script::After);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_kezan_robbing_hoods : public PlayerScript
{
public:
    player_kezan_robbing_hoods() : PlayerScript("player_kezan_robbing_hoods") { }
    struct Drive { uint64 car = 0; Position previous; };
    std::map<uint64, Drive> drives;
    void OnLogout(Player* player) OVERRIDE { drives.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32) OVERRIDE
    {
        if (!KezanRobbing::Active(player) || !player->GetVehicle()) drives.erase(player->GetGUID());
    }
    void OnMovementApplied(Player* player, Unit* mover, MovementInfo const&, uint16) OVERRIDE
    {
        Creature* car = mover ? mover->ToCreature() : nullptr;
        if (!car || car->GetEntry() != Kezan::HotRod || !car->IsAlive() ||
            !KezanRobbing::Active(player) || Kezan::Owner(car) != player->GetGUID() ||
            player->GetVehicleBase() != car || !car->GetVehicleKit() ||
            car->GetVehicleKit()->GetPassenger(0) != player)
        {
            drives.erase(player->GetGUID());
            return;
        }
        Drive& drive = drives[player->GetGUID()];
        Position now = *car;
        if (drive.car != car->GetGUID())
        {
            drive.car = car->GetGUID();
            drive.previous = now;
            return;
        }
        Position from = drive.previous;
        drive.previous = now;
        float distance = from.GetExactDist2d(&now);
        if (distance < 0.05f || distance > 25.0f) return;
        std::list<Creature*> looters;
        GetCreatureListWithEntryInGrid(looters, car, KezanRobbing::Looter, distance + 4.0f);
        for (Creature* looter : looters)
        {
            if (!KezanRobbing::Active(player)) break;
            if (!looter->IsAlive() || !looter->IsAIEnabled ||
                !KezanRobbing::Crosses(from, now, *looter) ||
                !player->CanSeeOrDetect(looter) || !car->IsWithinLOSInMap(looter)) continue;
            if (auto* ai = dynamic_cast<npc_kezan_hired_looter::AI*>(looter->AI()))
                ai->RunOver(player, car);
        }
    }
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

// https://www.wowhead.com/mop-classic/quest=14113/life-of-the-party
// https://www.wowhead.com/mop-classic/quest=14153/life-of-the-party
namespace KezanParty
{
    uint32 const MaleQuest = 14113;
    uint32 const FemaleQuest = 14153;
    uint32 const Ensemble = 66908;
    uint32 const Happy = 66916;
    uint32 const Credit = 35175;
    uint32 const Wants[5] = {75042, 75044, 75046, 75048, 75050};
    Position const Pool = {-8480.0f, 1344.0f, 101.8f, 0.0f};
    struct Guest { uint32 entry; Position position; };
    // Pool guests from the retail create-object updates.
    Guest const Guests[] = {
        {35175, {-8462.2080f, 1373.1979f, 101.7800f, 0.0f}},
        {35186, {-8459.4844f, 1349.1771f, 101.7800f, 0.0f}},
        {35186, {-8458.8301f, 1346.2916f, 101.7800f, 0.0f}},
        {35175, {-8450.0137f, 1335.8976f, 102.0208f, 0.0f}},
        {35186, {-8452.9482f, 1333.8195f, 101.8001f, 0.0f}},
        {35175, {-8472.7539f, 1377.0087f, 101.7800f, 0.0f}},
        {35175, {-8473.6133f, 1374.9358f, 101.7800f, 0.0f}},
        {35186, {-8455.3945f, 1325.7952f, 101.7800f, 0.0f}},
        {35175, {-8458.2168f, 1327.0416f, 101.7800f, 0.0f}},
        {35186, {-8458.0449f, 1324.4688f, 101.7800f, 0.0f}},
        {35186, {-8450.5293f, 1315.1442f, 102.0420f, 0.0f}},
        {35186, {-8483.3887f, 1379.0938f, 101.7800f, 0.0f}},
        {35186, {-8452.1963f, 1313.1285f, 102.0914f, 0.0f}},
        {35175, {-8462.5225f, 1315.2361f, 101.7800f, 0.0f}},
        {35175, {-8491.5508f, 1377.5798f, 101.7800f, 0.0f}},
        {35186, {-8492.2783f, 1380.1372f, 101.7800f, 0.0f}},
        {35175, {-8472.3193f, 1308.2084f, 101.7833f, 0.0f}},
        {35175, {-8503.3730f, 1379.1007f, 101.8710f, 0.0f}},
        {35175, {-8505.1357f, 1377.0399f, 101.8095f, 0.0f}},
        {35175, {-8481.6387f, 1307.8212f, 101.7800f, 0.0f}},
        {35186, {-8503.1299f, 1339.5278f, 101.7800f, 0.0f}},
        {35186, {-8480.8145f, 1305.3125f, 101.7800f, 0.0f}},
        {35175, {-8506.9639f, 1353.2570f, 101.7800f, 0.0f}},
        {35186, {-8484.3350f, 1307.9427f, 101.7800f, 0.0f}},
        {35186, {-8483.1943f, 1305.7430f, 101.7800f, 0.0f}},
        {35175, {-8509.2637f, 1368.1493f, 101.7800f, 0.0f}},
        {35186, {-8509.4756f, 1364.3594f, 101.7800f, 0.0f}},
        {35175, {-8509.0088f, 1356.7101f, 101.7800f, 0.0f}},
        {35186, {-8505.4014f, 1338.4879f, 101.7800f, 0.0f}},
        {35186, {-8509.1895f, 1352.6406f, 101.7800f, 0.0f}},
        {35186, {-8514.4531f, 1354.8247f, 101.8143f, 0.0f}},
        {35186, {-8515.3076f, 1380.6962f, 101.7800f, 0.0f}},
        {35175, {-8508.0781f, 1327.7570f, 101.7800f, 0.0f}},
        {35186, {-8516.9199f, 1368.9254f, 101.7800f, 0.0f}},
        {35175, {-8517.1387f, 1366.8004f, 101.7801f, 0.0f}},
        {35175, {-8506.9131f, 1316.4861f, 101.7800f, 0.0f}},
    };
    bool Active(Player const* player)
    {
        if (!player || player->getRace() != RACE_GOBLIN || !Kezan::InCity(player))
            return false;
        for (uint32 quest : {MaleQuest, FemaleQuest})
            if (player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE ||
                player->GetQuestStatus(quest) == QUEST_STATUS_COMPLETE)
                return true;
        return false;
    }
    bool Incomplete(Player const* player)
    {
        return Active(player) && (player->GetQuestStatus(MaleQuest) == QUEST_STATUS_INCOMPLETE ||
            player->GetQuestStatus(FemaleQuest) == QUEST_STATUS_INCOMPLETE);
    }
    bool NearPool(Player const* player)
    {
        return player->GetExactDist2d(Pool.GetPositionX(), Pool.GetPositionY()) < 120.0f &&
            std::fabs(player->GetPositionZ() - Pool.GetPositionZ()) < 30.0f;
    }
    void RemoveOutfit(Player* player)
    {
        for (uint32 aura : {Ensemble, 66927u, 66928u, 66985u, 75122u, 75124u})
            player->RemoveAura(aura);
    }
    void Outfit(Player* player)
    {
        if (!player->IsInWorld())
            return;
        uint32 outfit = player->getGender() == GENDER_FEMALE ? 66927 : 66928;
        if (!player->HasAura(outfit))
            player->CastSpell(player, outfit, true);
        if (!player->HasAura(66985))
            player->CastSpell(player, 66985, true);

        // Saved auras load before the player enters the world. The native override
        // handler skips that stage, so the aura alone does not prove the bar exists.
        uint16 current = player->GetUInt16Value(PLAYER_FIELD_OVERRIDE_SPELLS_ID, 1);
        if (current && current != 122)
            return; // Let another active minigame retain its own bar.
        bool ready = player->HasAura(Ensemble) && current == 122;
        for (uint32 spell = 66909; spell <= 66913; ++spell)
            ready = ready && player->HasSpell(spell);
        if (!ready)
        {
            player->RemoveAura(Ensemble);
            player->CastSpell(player, Ensemble, true);
        }
    }
}

class npc_kezan_party_guest : public CreatureScript
{
public:
    npc_kezan_party_guest() : CreatureScript("npc_kezan_party_guest") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint8 wants = 0;
        uint32 check = 500;
        bool happy = false;
        uint32 requestTimer = 1000;
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            // Friendly party actions must be able to reach the guest. Damage is rejected below.
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanParty::Active(player)) { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            me->setFaction(player->getFaction());
            me->UpdateObjectVisibility();
        }
        void SetData(uint32 id, uint32 value) OVERRIDE
        {
            if (id != 1 || value >= 5 || happy)
                return;
            wants = uint8(value);
            for (uint32 aura : KezanParty::Wants)
                me->RemoveAura(aura);
            me->CastSpell(me, KezanParty::Wants[wants], true);
            me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, wants == 2 ? EMOTE_STATE_DANCE : EMOTE_STATE_NONE);
            requestTimer = 1000 + value * 1000;
        }
        void Request(Player* player)
        {
            char const* const requests[] = {"Could you refill my drink?", "I could use a bucket of water!",
                "Come dance with me!", "Let's see some fireworks!", "Could I have something to eat?"};
            WorldPacket packet;
            ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL,
                me, player, requests[wants]);
            player->GetSession()->SendPacket(&packet);
            requestTimer = 12000 + urand(0, 6000);
        }
        SpellCastResult CheckActivity(Player* player, uint32 spell, bool requireRequest = true) const
        {
            if (!player || !player->IsAlive() || !KezanParty::Active(player) ||
                (requireRequest && !KezanParty::Incomplete(player)) ||
                !player->HasAura(KezanParty::Ensemble) || player->GetVehicle())
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            if (player->GetGUID() != owner || spell < 66909 || spell > 66913 ||
                (requireRequest && (happy || spell != 66909u + wants)))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (!me->IsWithinDistInMap(player, 10.0f))
                return SpellCastResult::SPELL_FAILED_OUT_OF_RANGE;
            if (!me->IsWithinLOSInMap(player))
                return SpellCastResult::SPELL_FAILED_LINE_OF_SIGHT;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void PlayActivity(Player* player, uint32 spell)
        {
            switch (spell - 66909)
            {
                case 0: player->CastSpell(player, 75122, true); break;
                case 1: me->CastSpell(me, 66931, true); break;
                case 2:
                    player->CastSpell(player, 75123, true);
                    player->HandleEmoteCommand(EMOTE_ONESHOT_DANCE);
                    break;
                case 3: player->CastSpell(player, 66917 + urand(0, 2), true); break;
                case 4: player->CastSpell(player, 75124, true); break;
            }
        }
        void SpellHit(Unit* caster, SpellInfo const* spell) OVERRIDE
        {
            Player* player = caster ? caster->ToPlayer() : nullptr;
            if (!spell || CheckActivity(player, spell->Id) != SpellCastResult::SPELL_CAST_OK)
                return;
            // Mark satisfaction before credit: one request and one credit per personal guest.
            happy = true;
            for (uint32 aura : KezanParty::Wants)
                me->RemoveAura(aura);
            me->CastSpell(me, KezanParty::Happy, true);
            me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_NONE);
            me->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);
            player->KilledMonsterCredit(KezanParty::Credit);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 500;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || !KezanParty::Active(player) || !KezanParty::NearPool(player))
            {
                me->DespawnOrUnsummon();
                return;
            }
            // Reaching the last objective ends all requests, including from guests
            // that this player did not entertain. Keep the party and turn-in available.
            if (!KezanParty::Incomplete(player))
            {
                for (uint32 aura : KezanParty::Wants)
                    me->RemoveAura(aura);
                return;
            }
            if (happy || !me->IsWithinDistInMap(player, 15.0f))
                return;
            if (requestTimer > 500)
                requestTimer -= 500;
            else
                Request(player);
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { damage = 0; }
        void MoveInLineOfSight(Unit*) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_kezan_party_activity : public SpellScriptLoader
{
public:
    spell_kezan_party_activity() : SpellScriptLoader("spell_kezan_party_activity") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        npc_kezan_party_guest::AI* Guest()
        {
            // SpellScript's explicit target is the selected party guest, not the caster.
            Unit* target = GetExplTargetUnit();
            Creature* guest = target ? target->ToCreature() : nullptr;
            return guest ? dynamic_cast<npc_kezan_party_guest::AI*>(guest->AI()) : nullptr;
        }
        SpellCastResult Check()
        {
            npc_kezan_party_guest::AI* guest = Guest();
            return guest ? guest->CheckActivity(GetCaster()->ToPlayer(), GetSpellInfo()->Id, false) :
                SpellCastResult::SPELL_FAILED_BAD_TARGETS;
        }
        void Complete()
        {
            Player* player = GetCaster()->ToPlayer();
            if (npc_kezan_party_guest::AI* guest = Guest())
                if (guest->CheckActivity(player, GetSpellInfo()->Id, false) == SpellCastResult::SPELL_CAST_OK)
                {
                    // Every valid activity cast has its visual, including a wrong request.
                    // Only the matching request earns credit; SpellHit's latch prevents duplicates.
                    guest->PlayActivity(player, GetSpellInfo()->Id);
                    guest->SpellHit(player, GetSpellInfo());
                }
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            AfterCast += SpellCastFn(Script::Complete);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_kezan_party : public PlayerScript
{
public:
    player_kezan_party() : PlayerScript("player_kezan_party") { }
    struct Scene
    {
        uint32 tick = 0;
        std::array<uint64, sizeof(KezanParty::Guests) / sizeof(KezanParty::Guest)> guests = {{}};
    };
    std::map<uint64, Scene> scenes;
    void Despawn(Player* player, Scene& scene)
    {
        for (uint64 guid : scene.guests)
            if (Creature* guest = ObjectAccessor::GetCreature(*player, guid))
                guest->DespawnOrUnsummon();
        scene.guests.fill(0);
    }
    void Clear(Player* player)
    {
        auto scene = scenes.find(player->GetGUID());
        if (scene != scenes.end())
        {
            Despawn(player, scene->second);
            scenes.erase(scene);
        }
        KezanParty::RemoveOutfit(player);
    }
    void Refresh(Player* player)
    {
        if (!player->IsInWorld()) return;
        if (!player->IsAlive() || !KezanParty::Active(player)) { Clear(player); return; }
        Scene& scene = scenes[player->GetGUID()];
        if (player->GetVehicle())
        {
            Despawn(player, scene);
            KezanParty::RemoveOutfit(player);
            return;
        }
        KezanParty::Outfit(player);
        if (!KezanParty::NearPool(player)) { Despawn(player, scene); return; }
        for (size_t i = 0; i < scene.guests.size(); ++i)
            if (!scene.guests[i] || !ObjectAccessor::GetCreature(*player, scene.guests[i]))
            {
                KezanParty::Guest const& slot = KezanParty::Guests[i];
                if (TempSummon* guest = player->SummonCreature(slot.entry, slot.position,
                    TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                {
                    scene.guests[i] = guest->GetGUID();
                    guest->AI()->SetData(1, uint32(i % 5));
                }
            }
    }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == KezanParty::MaleQuest || quest->GetQuestId() == KezanParty::FemaleQuest)
            Refresh(player);
    }
    void OnLogin(Player* player, bool) OVERRIDE
    {
        if (KezanParty::Active(player))
            Refresh(player);
        else if (player->getRace() == RACE_GOBLIN)
            Clear(player);
    }
    void OnLogout(Player* player) OVERRIDE
    {
        if (scenes.count(player->GetGUID()))
            Clear(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == KezanParty::MaleQuest || quest->GetQuestId() == KezanParty::FemaleQuest)
            Clear(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (!KezanParty::Active(player))
        {
            if (scenes.count(player->GetGUID())) Clear(player);
            return;
        }
        Scene& scene = scenes[player->GetGUID()];
        scene.tick += diff;
        if (scene.tick < 1000) return;
        scene.tick = 0;
        Refresh(player);
    }
};

namespace KezanPirates
{
    uint32 const Quest = 14115;
    uint32 const Pirate = 35200;
    // Initial create-object positions from the retail Kezan encounter.
    Position const Locations[] = {
        {-8447.8896f, 1356.7300f, 102.0490f, 0.0f},
        {-8450.3633f, 1373.9606f, 102.3079f, 0.0f},
        {-8480.8594f, 1379.5459f, 101.7871f, 0.0f},
        {-8454.5977f, 1352.9185f, 101.8852f, 0.0f},
        {-8452.7100f, 1348.4200f, 101.9980f, 0.0f},
        {-8462.7393f, 1376.2673f, 101.7800f, 0.0f},
        {-8461.9932f, 1347.3438f, 101.7800f, 0.0f},
        {-8452.3037f, 1330.9740f, 101.8217f, 0.0f},
        {-8459.2012f, 1329.4098f, 101.7800f, 0.0f},
        {-8468.0400f, 1386.4700f, 102.2910f, 0.0f},
        {-8482.0068f, 1357.1892f, 99.5174f, 0.0f},
        {-8486.4199f, 1375.5000f, 101.7800f, 0.0f},
        {-8479.6846f, 1332.9705f, 100.4745f, 0.0f},
        {-8487.1846f, 1336.3108f, 99.6689f, 0.0f},
        {-8482.9424f, 1309.0156f, 101.7743f, 0.0f},
        {-8503.0000f, 1384.4399f, 102.0000f, 0.0f},
        {-8507.2783f, 1347.1823f, 101.7800f, 0.0f},
        {-8508.2080f, 1377.3229f, 101.8217f, 0.0f},
        {-8510.2236f, 1374.2899f, 101.7800f, 0.0f},
        {-8505.2236f, 1327.0278f, 101.7800f, 0.0f},
        {-8499.3389f, 1312.7205f, 101.7800f, 0.0f},
        {-8515.7012f, 1373.1962f, 101.7800f, 0.0f},
        {-8503.5332f, 1315.5087f, 101.8217f, 0.0f},
        {-8518.4902f, 1357.3900f, 101.7660f, 0.0f},
        {-8517.0908f, 1336.7430f, 102.2934f, 0.0f},
    };
    // Motorcycle display and upper street points from mounted 35200 actors in the retail capture.
    // Traverse the captured street in both directions, using ground pathfinding between points.
    uint32 const Motorcycle = 25871;
    uint32 const RiderData = 1;
    float const RoamRadius = 6.0f;
    Position const Street[] = {
        {-8367.7393f, 1348.2344f, 101.1581f, 0.0f},
        {-8380.6143f, 1347.0874f, 102.1039f, 0.0f},
        {-8404.9893f, 1335.2483f, 102.1484f, 0.0f},
        {-8442.8506f, 1321.8490f, 101.8217f, 0.0f},
        {-8467.5068f, 1298.3872f, 102.2739f, 0.0f},
    };
    uint32 const StreetCount = sizeof(Street) / sizeof(Position);
    uint32 const FootCount = sizeof(Locations) / sizeof(Position);
    uint32 const RiderStarts[] = {1, 3, 0};
    uint32 const RiderDisplays[] = {29678, 29677, 29678};
    uint32 const RiderCount = sizeof(RiderStarts) / sizeof(uint32);
    bool Eligible(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() &&
            player->getRace() == RACE_GOBLIN && Kezan::InCity(player) &&
            player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }
}

class npc_kezan_pirate_party_crasher : public CreatureScript
{
public:
    npc_kezan_pirate_party_crasher() : CreatureScript("npc_kezan_pirate_party_crasher") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 500;
        bool rider = false;
        bool streetPending = false;
        uint32 streetPoint = 0;
        bool forward = true;
        void Roam()
        {
            if (rider)
            {
                me->SetWalk(false);
                // MovementInform and JustReachedHome run inside movement finalization.
                // Starting a new point there lets MotionMaster reset and stop it immediately.
                streetPending = true;
            }
            else
            {
                me->SetWalk(true);
                me->SetDefaultMovementType(RANDOM_MOTION_TYPE);
                me->SetRespawnRadius(KezanPirates::RoamRadius);
                me->GetMotionMaster()->MoveRandom(KezanPirates::RoamRadius);
            }
        }
        void SetData(uint32 type, uint32 index) OVERRIDE
        {
            if (type != KezanPirates::RiderData || index >= KezanPirates::RiderCount)
                return;
            rider = true;
            me->Mount(KezanPirates::Motorcycle);
            me->SetDisplayId(KezanPirates::RiderDisplays[index]);
            // A captured 35.15-yard street segment takes 3.515 seconds.
            me->SetSpeed(MOVE_RUN, 10.0f / 7.0f);
            me->SetDefaultMovementType(IDLE_MOTION_TYPE);
            me->SetRespawnRadius(0.0f);
            me->GetMotionMaster()->MoveIdle();
            uint32 start = KezanPirates::RiderStarts[index];
            forward = start + 1 < KezanPirates::StreetCount;
            streetPoint = forward ? start + 1 : start - 1;
            Roam();
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (!rider || type != POINT_MOTION_TYPE || id != streetPoint + 1 || me->GetVictim())
                return;
            if (streetPoint + 1 == KezanPirates::StreetCount) forward = false;
            else if (!streetPoint) forward = true;
            streetPoint = forward ? streetPoint + 1 : streetPoint - 1;
            Roam();
        }
        void JustReachedHome() OVERRIDE { Roam(); }
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        bool Participant(Unit* unit) const
        {
            Player* player = unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            return player && player->GetGUID() == owner && KezanPirates::Eligible(player);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanPirates::Eligible(player)) { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            // This wild summon retains its hostile template faction; the summoner is not its faction owner.
            me->setFaction(me->GetCreatureTemplate()->faction_A);
            me->SetLootRecipient(player);
            Roam();
            me->UpdateObjectVisibility();
        }
        void AttackStart(Unit* who) OVERRIDE
        {
            if (Participant(who))
                ScriptedAI::AttackStart(who);
        }
        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            if (!me->GetVictim() && Participant(who) && me->CanStartAttack(who, false))
                AttackStart(who);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!Participant(attacker))
                damage = 0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check <= diff)
            {
                check = 500;
                Player* player = ObjectAccessor::GetPlayer(*me, owner);
                if (!KezanPirates::Eligible(player) || !KezanParty::NearPool(player))
                {
                    me->DespawnOrUnsummon();
                    return;
                }
            }
            else
                check -= diff;
            if (UpdateVictim())
                DoMeleeAttackIfReady();
            else if (rider && streetPending && !me->IsInCombat() && !me->IsInEvadeMode())
            {
                streetPending = false;
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(streetPoint + 1, KezanPirates::Street[streetPoint]);
            }
        }
        // Entry 35200 uses the normal creature death/quest-credit path, including owner pet kills.
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_kezan_pirates : public PlayerScript
{
public:
    player_kezan_pirates() : PlayerScript("player_kezan_pirates") { }
    struct Scene
    {
        uint32 tick = 0;
        std::array<uint64, KezanPirates::FootCount + KezanPirates::RiderCount> pirates = {{}};
    };
    std::map<uint64, Scene> scenes;
    void Clear(Player* player)
    {
        auto scene = scenes.find(player->GetGUID());
        if (scene == scenes.end()) return;
        for (uint64 guid : scene->second.pirates)
            if (Creature* pirate = ObjectAccessor::GetCreature(*player, guid))
                pirate->DespawnOrUnsummon();
        scenes.erase(scene);
    }
    void Refresh(Player* player)
    {
        if (!KezanPirates::Eligible(player) || !KezanParty::NearPool(player)) { Clear(player); return; }
        Scene& scene = scenes[player->GetGUID()];
        for (size_t i = 0; i < scene.pirates.size(); ++i)
            if (!scene.pirates[i] || !ObjectAccessor::GetCreature(*player, scene.pirates[i]))
                if (TempSummon* pirate = player->SummonCreature(KezanPirates::Pirate,
                    i < KezanPirates::FootCount ? KezanPirates::Locations[i] :
                        KezanPirates::Street[KezanPirates::RiderStarts[i - KezanPirates::FootCount]],
                    TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                {
                    scene.pirates[i] = pirate->GetGUID();
                    if (i >= KezanPirates::FootCount)
                        pirate->AI()->SetData(KezanPirates::RiderData, uint32(i - KezanPirates::FootCount));
                }
    }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == KezanPirates::Quest) Refresh(player);
    }
    void OnLogin(Player* player, bool) OVERRIDE { if (KezanPirates::Eligible(player)) Refresh(player); }
    void OnLogout(Player* player) OVERRIDE { Clear(player); }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == KezanPirates::Quest) Clear(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (!KezanPirates::Eligible(player) || !KezanParty::NearPool(player)) { Clear(player); return; }
        Scene& scene = scenes[player->GetGUID()];
        scene.tick += diff;
        if (scene.tick < 1000) return;
        scene.tick = 0;
        Refresh(player);
    }
};

namespace KezanGallywix
{
    uint32 const Entry = 35222;
    uint32 const Uninvited = 14116;
    uint32 const Macaroons = 14120;
    // Mounted upstairs actor, observed twice in the retail Kezan capture.
    Position const Upstairs = {-8423.7471f, 1362.0642f, 116.9450f, 4.660029f};
    bool Active(Player const* player, uint32 quest)
    {
        QuestStatus status = player->GetQuestStatus(quest);
        return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
    }
    bool Available(Player const* player)
    {
        if (!player || !player->IsInWorld() || !player->IsAlive() ||
            player->getRace() != RACE_GOBLIN || !Kezan::InCity(player) ||
            player->GetQuestRewardStatus(Macaroons))
            return false;
        // Keep the same host while the native reward dialog offers the follow-up.
        return Active(player, Uninvited) || Active(player, Macaroons) ||
            player->GetQuestRewardStatus(Uninvited);
    }
    bool Nearby(Player const* player)
    {
        return player->GetExactDist2d(Upstairs.GetPositionX(), Upstairs.GetPositionY()) <= 90.0f &&
            std::fabs(player->GetPositionZ() - Upstairs.GetPositionZ()) <= 45.0f;
    }
}

class npc_kezan_upstairs_gallywix : public CreatureScript
{
public:
    npc_kezan_upstairs_gallywix() : CreatureScript("npc_kezan_upstairs_gallywix") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 500;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return owner ? owner == player->GetGUID() : !me->ToTempSummon();
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanGallywix::Available(player)) { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            me->setFaction(me->GetCreatureTemplate()->faction_A);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->UpdateObjectVisibility();
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { if (owner) damage = 0; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            // The existing persistent yacht spawn keeps its ordinary visibility and quest relations.
            if (!owner) return;
            if (check > diff) { check -= diff; return; }
            check = 500;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!KezanGallywix::Available(player) || !KezanGallywix::Nearby(player))
                me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_kezan_upstairs_gallywix : public PlayerScript
{
public:
    player_kezan_upstairs_gallywix() : PlayerScript("player_kezan_upstairs_gallywix") { }
    struct Scene { uint32 tick = 0; uint64 host = 0; };
    std::map<uint64, Scene> scenes;
    void Clear(Player* player)
    {
        auto scene = scenes.find(player->GetGUID());
        if (scene == scenes.end()) return;
        if (Creature* host = ObjectAccessor::GetCreature(*player, scene->second.host))
            host->DespawnOrUnsummon();
        scenes.erase(scene);
    }
    void Refresh(Player* player)
    {
        if (!KezanGallywix::Available(player) || !KezanGallywix::Nearby(player)) { Clear(player); return; }
        Scene& scene = scenes[player->GetGUID()];
        if (Creature* host = ObjectAccessor::GetCreature(*player, scene.host))
        {
            if (host->IsAlive()) return;
            host->DespawnOrUnsummon();
        }
        if (TempSummon* host = player->SummonCreature(KezanGallywix::Entry,
            KezanGallywix::Upstairs, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
            scene.host = host->GetGUID();
    }
    void OnLogin(Player* player, bool) OVERRIDE { Refresh(player); }
    void OnLogout(Player* player) OVERRIDE { Clear(player); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == KezanGallywix::Uninvited || quest->GetQuestId() == KezanGallywix::Macaroons)
            Refresh(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == KezanGallywix::Macaroons) Clear(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (!KezanGallywix::Available(player) || !KezanGallywix::Nearby(player)) { Clear(player); return; }
        Scene& scene = scenes[player->GetGUID()];
        scene.tick += diff;
        if (scene.tick < 1000) return;
        scene.tick = 0;
        Refresh(player);
    }
};

namespace KezanBank
{
    uint32 const Quest = 14122, Vault = 35486, Door = 195449, Riches = 46858;
    uint32 const Interact = 67555, Summon = 67488, Toolset = 67476, Reward = 67492, Timer = 67502;
    uint32 const Tools[] = {67526, 67508, 67524, 67525, 67522};
    uint32 const Requests[] = {67499, 67496, 67497, 67498, 67495};
    char const* const Names[] = {"Amazing G-Ray", "Blastcrackers", "Ear-O-Scope", "Infinifold Lockpick", "Kaja'mite Drill"};
    char const* const Icons[] = {"INV_Misc_EngGizmos_20", "INV_Misc_Bomb_07", "INV_Misc_Ear_NightElf_02", "INV_Misc_EngGizmos_swissArmy", "INV_Weapon_ShortBlade_21"};
    bool Eligible(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->getRace() == RACE_GOBLIN &&
            Kezan::InCity(player) && player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }
    bool Nearby(Player const* player)
    {
        return player->GetExactDist2d(-8370.0f, 1725.0f) <= 50.0f &&
            player->GetPositionZ() > 25.0f && player->GetPositionZ() < 65.0f;
    }
    bool MayInteract(Player* player)
    {
        return Eligible(player) && Nearby(player) && !player->GetVehicle() && !player->IsInCombat() &&
            player->FindNearestGameObject(Door, INTERACTION_DISTANCE);
    }
}

class npc_kezan_bank_vault : public CreatureScript
{
public:
    npc_kezan_bank_vault() : CreatureScript("npc_kezan_bank_vault") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 request = 5, score = 0, next = 1000, drain = 0, check = 500, intro = 0, boardingWait = 5000;
        bool boarded = false, done = false, completing = false;
        Position origin;
        void OnCharmed(bool) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && player->GetGUID() == owner; }
        Player* Rider() const
        {
            Unit* rider = me->GetVehicleKit() ? me->GetVehicleKit()->GetPassenger(0) : nullptr;
            return rider ? rider->ToPlayer() : nullptr;
        }
        void Say(Player* player, std::string const& text)
        {
            WorldPacket data;
            ChatHandler::BuildChatPacket(data, ChatMsg::CHAT_MSG_RAID_BOSS_EMOTE,
                Language::LANG_UNIVERSAL, me, player, text);
            player->GetSession()->SendPacket(&data);
        }
        void ClearRequest(Player* player)
        {
            for (uint32 aura : KezanBank::Requests) me->RemoveAura(aura);
            if (player) player->RemoveAura(KezanBank::Timer);
            request = 5;
        }
        void Stop(Player* player)
        {
            done = true;
            ClearRequest(player);
            if (player && player->GetVehicleBase() == me) player->ExitVehicle();
            if (player) player->RemoveAura(KezanBank::Toolset);
            me->DespawnOrUnsummon(100);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanBank::Eligible(player) || !KezanBank::Nearby(player) || player->GetVehicle())
            { me->DespawnOrUnsummon(100); return; }
            owner = player->GetGUID();
            me->GetPosition(&origin);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            me->RemoveFlag(UNIT_FIELD_FLAGS2, UNIT_FLAG2_REGENERATE_POWER);
            me->setPowerType(POWER_MANA);
            me->SetMaxPower(POWER_MANA, 100);
            me->SetPower(POWER_MANA, 0);
            me->UpdateObjectVisibility();
        }
        void PassengerBoarded(Unit* who, int8 seat, bool apply) OVERRIDE
        {
            Player* player = who ? who->ToPlayer() : nullptr;
            if (!player || seat != 0) return;
            if (!apply) { boarded = false; ClearRequest(player); me->DespawnOrUnsummon(100); return; }
            if (player->GetGUID() != owner || !KezanBank::Eligible(player)) { player->ExitVehicle(); return; }
            boarded = true;
            // Retail grants the vault objective on successful entry; the riches require completing the game.
            player->KilledMonsterCredit(KezanBank::Vault);
        }
        bool MayUse(Player* player) const
        {
            return !done && !completing && boarded && request < 5 && KezanBank::Eligible(player) &&
                player->GetGUID() == owner && player->GetVehicleBase() == me && Rider() == player;
        }
        void Success(Player* player)
        {
            // The native item objective already displays completion; avoid stacking a second icon.
            Stop(player);
        }
        void TryReward(Player* player)
        {
            ClearRequest(player);
            completing = true;
            next = 3000;
            if (player->HasItemCount(KezanBank::Riches, 1)) { Success(player); return; }
            // The native create-item effect checks capacity and updates the inventory objective.
            me->CastSpell(player, KezanBank::Reward, true);
        }
        void ChangeScore(int32 delta)
        {
            int32 value = int32(score) + delta;
            score = value < 0 ? 0 : value > 100 ? 100 : uint32(value);
            me->SetPower(POWER_MANA, score);
        }
        void Answer(Player* player, uint32 spell)
        {
            if (!MayUse(player)) return;
            uint32 choice = 5;
            for (uint32 i = 0; i < 5; ++i) if (spell == KezanBank::Tools[i]) choice = i;
            if (choice == 5) return;
            bool correct = choice == request;
            ClearRequest(player); // Consume the round before another packet can answer it.
            me->CastSpell(me, correct ? 67493 : 67494, true);
            // Native energize rejects negative mana amounts; bound both outcomes explicitly.
            ChangeScore(correct ? 10 : -10);
            next = 1000;
            if (score == 100) TryReward(player);
        }
        void Prompt(Player* player)
        {
            request = urand(0, 4);
            me->CastSpell(me, KezanBank::Requests[request], true);
            me->CastSpell(player, KezanBank::Timer, true);
            Say(player, std::string("Use your |cFFFF2222") + KezanBank::Names[request] +
                "!|r\n|TInterface\\Icons\\" + KezanBank::Icons[request] + ".blp:64|t");
            next = 5000;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (done) return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (completing && player && Rider() == player && player->HasItemCount(KezanBank::Riches, 1))
            { Success(player); return; }
            if (check <= diff)
            {
                check = 500;
                if (!KezanBank::Eligible(player) || !KezanBank::Nearby(player) ||
                    (boarded && (Rider() != player || player->GetVehicleBase() != me)) ||
                    me->GetExactDist2d(origin.GetPositionX(), origin.GetPositionY()) > 3.0f)
                { Stop(player); return; }
            }
            else check -= diff;
            if (!boarded)
            {
                if (boardingWait <= diff) Stop(player);
                else boardingWait -= diff;
                return;
            }
            if (!player) return;
            if (!completing)
            {
                drain += diff;
                while (drain >= 5000) { drain -= 5000; ChangeScore(-5); }
            }
            if (next > diff) { next -= diff; return; }
            if (completing) { TryReward(player); return; }
            switch (intro)
            {
                case 0: Say(player, "You are breaking into the vault to retrieve your Personal Riches!"); next = 6000; ++intro; return;
                case 1: Say(player, "Use what is called for in your Goblin All-In-1-Der Belt below to crack open the vault!"); next = 8000; ++intro; return;
                case 2: Say(player, "The vault will be cracked once the Vault Breaking progress bar reaches 100 percent! Wrong tools reduce your progress."); next = 8000; ++intro; return;
                case 3: Say(player, "Good luck!"); next = 3000; ++intro; return;
                default: break;
            }
            if (request < 5)
            {
                ClearRequest(player);
                me->CastSpell(me, 67506, true);
                ChangeScore(-10);
                next = 1000;
            }
            else Prompt(player);
        }
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { damage = 0; }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_kezan_bank_vault : public GameObjectScript
{
public:
    go_kezan_bank_vault() : GameObjectScript("go_kezan_bank_vault") { }
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool GossipHello(Player* player) OVERRIDE
        {
            if (KezanBank::MayInteract(player) && go->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                player->CastSpell(player, KezanBank::Interact, true);
            return true;
        }
    };
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

class spell_kezan_bank_interact : public SpellScriptLoader
{
public:
    spell_kezan_bank_interact() : SpellScriptLoader("spell_kezan_bank_interact") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check() { return KezanBank::MayInteract(GetCaster()->ToPlayer()) ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_HERE; }
        void Complete()
        {
            Player* player = GetCaster()->ToPlayer();
            if (KezanBank::MayInteract(player)) player->CastSpell(player, KezanBank::Summon, true);
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); AfterCast += SpellCastFn(Script::Complete); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_kezan_bank_tool : public SpellScriptLoader
{
public:
    spell_kezan_bank_tool() : SpellScriptLoader("spell_kezan_bank_tool") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        npc_kezan_bank_vault::AI* Vault()
        {
            Creature* creature = GetCaster()->ToCreature();
            if (Player* player = GetCaster()->ToPlayer())
                creature = player->GetVehicleBase() ? player->GetVehicleBase()->ToCreature() : nullptr;
            return creature && creature->GetEntry() == KezanBank::Vault ? dynamic_cast<npc_kezan_bank_vault::AI*>(creature->AI()) : nullptr;
        }
        SpellCastResult Check()
        {
            npc_kezan_bank_vault::AI* vault = Vault();
            Player* player = GetCaster()->ToPlayer();
            if (!player && vault) player = vault->Rider();
            return vault && vault->MayUse(player) ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_READY;
        }
        void Complete()
        {
            if (npc_kezan_bank_vault::AI* vault = Vault())
            {
                Player* player = GetCaster()->ToPlayer();
                vault->Answer(player ? player : vault->Rider(), GetSpellInfo()->Id);
            }
        }
        void VisualTarget(WorldObject*& target)
        {
            // The passenger target is correct for player casts. Pet-bar casts originate on the vault itself.
            if (!target)
                if (Creature* caster = GetCaster()->ToCreature())
                    if (caster->GetEntry() == KezanBank::Vault) target = caster;
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::VisualTarget, EFFECT_0, TARGET_UNIT_VEHICLE);
            AfterCast += SpellCastFn(Script::Complete);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_kezan_bank_reward : public SpellScriptLoader
{
public:
    spell_kezan_bank_reward() : SpellScriptLoader("spell_kezan_bank_reward") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Creature* creature = GetCaster()->ToCreature();
            auto vault = creature && creature->GetEntry() == KezanBank::Vault ? dynamic_cast<npc_kezan_bank_vault::AI*>(creature->AI()) : nullptr;
            return vault && !vault->done && vault->score == 100 && vault->completing && KezanBank::Eligible(vault->Rider()) ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_READY;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_kezan_bank : public PlayerScript
{
public:
    player_kezan_bank() : PlayerScript("player_kezan_bank") { }
    void Cleanup(Player* player)
    {
        Creature* base = player->GetVehicleBase() ? player->GetVehicleBase()->ToCreature() : nullptr;
        if (base && base->GetEntry() == KezanBank::Vault && Kezan::Owner(base) == player->GetGUID())
        { player->ExitVehicle(); base->DespawnOrUnsummon(100); }
        player->RemoveAura(KezanBank::Toolset);
        player->RemoveAura(KezanBank::Timer);
    }
    void OnLogout(Player* player) OVERRIDE { Cleanup(player); }
    void OnLogin(Player* player, bool) OVERRIDE { if (!player->GetVehicle()) Cleanup(player); }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE { if (quest->GetQuestId() == KezanBank::Quest) Cleanup(player); }
};

namespace KezanKajamite
{
    uint32 const Quest = 14124, Deposit = 195488, Chunk = 195492, Troll = 35294;
    bool Active(Player const* player)
    {
        return player && Kezan::InCity(player) && player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }
}

class go_kezan_kajamite_deposit : public GameObjectScript
{
public:
    go_kezan_kajamite_deposit() : GameObjectScript("go_kezan_kajamite_deposit") { }
    // The quest item activates deposits; ordinary clicks must not break them.
    bool OnGossipHello(Player*, GameObject*) OVERRIDE { return true; }
};

class go_kezan_kajamite_chunk : public GameObjectScript
{
public:
    go_kezan_kajamite_chunk() : GameObjectScript("go_kezan_kajamite_chunk") { }
    bool OnGossipHello(Player* player, GameObject* chunk) OVERRIDE
    {
        return !KezanKajamite::Active(player) ||
            (chunk->GetOwnerGUID() && chunk->GetOwnerGUID() != player->GetGUID());
    }
};

class spell_kezan_kablooey_bombs : public SpellScriptLoader
{
public:
    spell_kezan_kablooey_bombs() : SpellScriptLoader("spell_kezan_kablooey_bombs") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            return KezanKajamite::Active(GetCaster()->ToPlayer()) ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_HERE;
        }
        void Deposits(std::list<WorldObject*>& targets)
        {
            targets.remove_if([](WorldObject* object)
            {
                GameObject* deposit = object->ToGameObject();
                return !deposit || deposit->GetEntry() != KezanKajamite::Deposit ||
                    !deposit->isSpawned() || deposit->getLootState() != LootState::GO_READY;
            });
        }
        void Trolls(std::list<WorldObject*>& targets)
        {
            targets.remove_if([](WorldObject* object)
            {
                Creature* troll = object->ToCreature();
                return !troll || troll->GetEntry() != KezanKajamite::Troll;
            });
        }
        void Break(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);
            Player* player = GetCaster()->ToPlayer();
            GameObject* deposit = GetHitGObj();
            if (!KezanKajamite::Active(player) || !deposit ||
                deposit->GetEntry() != KezanKajamite::Deposit || !deposit->isSpawned() ||
                deposit->getLootState() != LootState::GO_READY)
                return;
            // Retail breaks a deposit into three individually lootable quest chunks.
            // Use normal chest loot so inventory, quest counters and turn-in stay native.
            std::vector<GameObject*> chunks;
            for (uint32 i = 0; i < 3; ++i)
            {
                Position position;
                float angle = deposit->GetOrientation() + float(i) * 2.0943951f;
                deposit->GetFirstCollisionPosition(position, 2.5f, float(i) * 2.0943951f);
                GameObject* chunk = player->SummonGameObject(KezanKajamite::Chunk,
                    position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(), angle,
                    0.0f, 0.0f, std::sin(angle * 0.5f), std::cos(angle * 0.5f), 120);
                if (!chunk)
                {
                    for (GameObject* created : chunks) created->Delete();
                    return; // A failed summon must not consume the deposit.
                }
                chunks.push_back(chunk);
            }
            // Hide immediately and retain the database respawn timer.
            deposit->ForcedDespawn();
        }
        void Stun(SpellEffIndex)
        {
            if (!KezanKajamite::Active(GetCaster()->ToPlayer())) return;
            if (Creature* troll = GetHitCreature())
                if (troll->GetEntry() == KezanKajamite::Troll)
                    GetCaster()->CastSpell(troll, 67685, true);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Deposits, EFFECT_0, TARGET_GAMEOBJECT_DEST_AREA);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Trolls, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(Script::Break, EFFECT_0, SPELL_EFFECT_ACTIVATE_OBJECT);
            OnEffectHitTarget += SpellEffectFn(Script::Stun, EFFECT_1, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_kezan_villa_patrol : public CreatureScript
{
public:
    npc_kezan_villa_patrol() : CreatureScript("npc_kezan_villa_patrol") { }
    struct AI : SmartAI
    {
        explicit AI(Creature* creature) : SmartAI(creature) { }
        uint32 perception = 250;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            SmartAI::UpdateAI(diff);
            if (!me->IsAlive() || me->IsInCombat() || me->HasUnitState(UNIT_STATE_SIGHTLESS))
                return;
            if (perception > diff) { perception -= diff; return; }
            perception = 250;
            // Grid relocation notifiers only notify aggressive creatures. These
            // patrols remain passive so their SmartAI quest and cap conditions
            // decide who may be exposed or attacked. Also detect stationary players.
            std::list<Player*> players;
            me->GetPlayerListInGrid(players, 30.0f);
            for (Player* player : players)
            {
                if (!player->IsAlive() || player->IsInFlight()) continue;
                if (me->CanSeeOrDetect(player, false, true) && me->IsWithinLOSInMap(player))
                    MoveInLineOfSight_Safe(player);
                if (me->IsInCombat()) break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};


namespace KezanWaltz
{
    uint32 const Quest = 14123;
    uint32 const Villa = 4768;
    uint32 const Cap = 67435;
    uint32 const Disguise = 75098;
    uint32 const Actor = 48925;
    uint32 const Vehicle = 1362;
    bool Active(Player const* player)
    {
        QuestStatus status = player->GetQuestStatus(Quest);
        return player->IsInWorld() && player->IsAlive() && Kezan::InCity(player) &&
            player->getRace() == RACE_GOBLIN && player->GetAreaId() == Villa &&
            (status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE) &&
            !player->IsInCombat() && !player->IsMounted() && !player->GetVehicle();
    }
}

class player_kezan_mook_disguise : public PlayerScript
{
public:
    player_kezan_mook_disguise() : PlayerScript("player_kezan_mook_disguise") { }
    struct Scene { uint32 tick = 0; uint32 beam = 0; uint64 actor = 0; bool visible = false; };
    std::map<uint64, Scene> scenes;
    void Clear(Player* player)
    {
        auto scene = scenes.find(player->GetGUID());
        if (scene != scenes.end())
        {
            if (Creature* actor = ObjectAccessor::GetCreature(*player, scene->second.actor))
                actor->DespawnOrUnsummon();
            scenes.erase(scene);
        }
        // Removing the cap also removes its cosmetic passenger vehicle kit.
        player->RemoveAura(KezanWaltz::Cap);
    }
    void Refresh(Player* player)
    {
        if (!KezanWaltz::Active(player)) { Clear(player); return; }
        Vehicle* kit = player->GetVehicleKit();
        // Do not replace an unrelated passenger kit or board the player into a mount.
        if (kit && kit->GetVehicleInfo()->m_ID != KezanWaltz::Vehicle) { Clear(player); return; }
        if (!player->HasAura(KezanWaltz::Cap) || !kit)
        {
            Clear(player);
            player->CastSpell(player, KezanWaltz::Cap, true);
            kit = player->GetVehicleKit();
        }
        if (!kit || kit->GetVehicleInfo()->m_ID != KezanWaltz::Vehicle) return;
        Scene& scene = scenes[player->GetGUID()];
        if (Creature* actor = ObjectAccessor::GetCreature(*player, scene.actor))
        {
            if (actor->IsAlive() && actor->GetVehicleBase() == player)
            {
                if (!scene.visible)
                {
                    // Publish the actor only after its deferred vehicle join completes.
                    // Its create update must contain the player's transport GUID and seat.
                    actor->SetVisible(true);
                    actor->CastSpell(actor, KezanWaltz::Disguise, true);
                    scene.visible = true;
                    PublishMovement(player);
                }
                return;
            }
            actor->DespawnOrUnsummon();
            scene.actor = 0;
        }
        if (kit->GetPassenger(0)) return;
        if (TempSummon* actor = player->SummonCreature(KezanWaltz::Actor,
            *player, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
        {
            scene.actor = actor->GetGUID();
            scene.visible = false;
            actor->SetVisible(false);
            actor->SetReactState(REACT_PASSIVE);
            actor->EnterVehicle(player, 0);
        }
    }
    void PublishMovement(Player* player)
    {
        if (!KezanWaltz::Active(player)) return;
        auto scene = scenes.find(player->GetGUID());
        if (scene == scenes.end() || !scene->second.visible) return;
        Creature* actor = ObjectAccessor::GetCreature(*player, scene->second.actor);
        if (!actor || !actor->IsAlive() || actor->GetVehicleBase() != player) return;
        // Relocation alone updates the server grid. Publish the passenger's current
        // position and transport attachment to observers, including the local driver.
        WorldPacket movement(SMSG_PLAYER_MOVE);
        actor->WriteMovementInfo(movement);
        actor->SendMessageToSet(&movement, true);
    }
    void OnMovementApplied(Player* player, Unit* mover, MovementInfo const&, uint16) OVERRIDE
    {
        if (mover == player) PublishMovement(player);
    }
    void OnLogin(Player* player, bool) OVERRIDE { Clear(player); }
    void OnLogout(Player* player) OVERRIDE { Clear(player); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == KezanWaltz::Quest) Refresh(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == KezanWaltz::Quest) Clear(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (!KezanWaltz::Active(player))
        {
            if (scenes.count(player->GetGUID()) || player->HasAura(KezanWaltz::Cap)) Clear(player);
            return;
        }
        Scene& scene = scenes[player->GetGUID()];
        scene.tick += diff;
        if (scene.tick < 500) return;
        scene.tick = 0;
        Refresh(player);
        auto current = scenes.find(player->GetGUID());
        if (current == scenes.end()) return;
        if (++current->second.beam < 2) return;
        current->second.beam = 0;
        // The retail cap projects a mook actor and pulses beams to its attachments.
        if (Creature* actor = ObjectAccessor::GetCreature(*player, current->second.actor))
            if (actor->GetVehicleBase() == player)
            {
                uint32 const beams[] = {66999, 91234, 91235, 91236, 91237};
                player->CastSpell(actor, beams[urand(0, 4)], true);
            }
    }
};

class spell_kezan_mook_cap : public SpellScriptLoader
{
public:
    spell_kezan_mook_cap() : SpellScriptLoader("spell_kezan_mook_cap") { }
    class Script : public AuraScript
    {
        PrepareAuraScript(Script)
        void Tick(AuraEffect const*)
        {
            // The old trigger (70467) has no Spell.dbc entry in 5.4.8.
            // The quest player script maintains the retail cosmetic passenger instead.
            PreventDefaultAction();
        }
        void Register() OVERRIDE
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(Script::Tick, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new Script(); }
};


namespace KezanServices
{
    bool MayVisitVinny(Player const* player)
    {
        // Souvenir sales belong to the eruption/wealth-gathering stage, before evacuation.
        return player && Kezan::InCity(player) && player->GetQuestRewardStatus(14120) &&
            !player->GetQuestRewardStatus(14125) && !player->GetQuestRewardStatus(14126);
    }
}

class npc_kezan_vinny_slapchop : public CreatureScript
{
public:
    npc_kezan_vinny_slapchop() : CreatureScript("npc_kezan_vinny_slapchop") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 visibilityTimer = 1000;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return KezanServices::MayVisitVinny(player);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            // Quest rewards and GM quest resets can change visibility without moving grids.
            if (visibilityTimer > diff) { visibilityTimer -= diff; return; }
            visibilityTimer = 1000;
            me->UpdateObjectVisibility();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature*) OVERRIDE
    {
        if (KezanServices::MayVisitVinny(player))
            return false; // Keep the native vendor gossip and inventory path.
        player->CLOSE_GOSSIP_MENU();
        return true;
    }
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

// Quest 14125 (title "447"): personal sabotage effects and the Gasbot finale.
namespace Kezan447
{
    uint32 const Quest = 14125, Evacuation = 14126, Phase = 384;
    uint32 const Panel = 201736, Gasbot = 37598, GasTarget = 37599, Adjuster = 37602, Sassy = 34668;
    uint32 const Objects[] = {201735, 201733, 201734};
    uint32 const Objectives[] = {266731, 266732, 266733, 266734};
    uint32 const Actors[] = {37561, 37590, 37594};
    uint32 const Visuals[] = {70226, 70236, 70250};
    // MoP retail capture: generator, stove, bed, panel, Gasbot and adjuster.
    Position const Effects[] = {
        {-8420.8613f, 1372.6111f, 105.7554f, 0.0f},
        {-8402.4170f, 1371.3733f, 105.6856f, 0.0f},
        {-8402.3096f, 1363.6007f, 118.2752f, 0.0f},
    };
    Position const Start = {-8424.3457f, 1328.0365f, 102.0427f, 1.56f};
    Position const Claim = {-8419.5557f, 1323.3854f, 104.5969f, 1.5f};
    // Grounded crate: terrain 102.069437 + scaled model height 0.986520.
    Position const OutsideSassy = {-8424.7480f, 1322.3298f, 103.05596f, 1.5f};
    Position const Route[] = {
        {-8424.217f, 1341.339f, 102.523f, 0.0f},
        {-8424.147f, 1346.436f, 104.525f, 0.0f},
        {-8424.134f, 1354.351f, 104.662f, 0.0f},
        {-8423.950f, 1364.016f, 104.677f, 0.0f},
    };
    struct Decoration { uint32 entry; Position position; float scale; };
    Decoration const Decorations[] = {
        {201745, {-8435.665039f, 1355.816040f, 104.662643f, 0.000000f}, 1.000000f},
        {201745, {-8434.334961f, 1357.258667f, 112.396690f, 0.000000f}, 1.000000f},
        {201745, {-8431.051758f, 1356.361084f, 133.901642f, 0.000000f}, 1.000000f},
        {201745, {-8428.972656f, 1380.368042f, 112.363632f, 0.000000f}, 1.000000f},
        {201745, {-8426.998047f, 1377.477417f, 148.792648f, 0.000000f}, 1.000000f},
        {201745, {-8425.504883f, 1372.166626f, 113.999687f, 0.000000f}, 1.000000f},
        {201745, {-8425.448242f, 1348.560791f, 114.782562f, 0.000000f}, 1.000000f},
        {201745, {-8424.323242f, 1350.473999f, 104.662643f, 0.000000f}, 1.000000f},
        {201745, {-8424.218750f, 1352.505249f, 131.307159f, 0.000000f}, 1.000000f},
        {201745, {-8424.029297f, 1358.387207f, 125.107903f, 0.000000f}, 1.000000f},
        {201745, {-8423.965820f, 1365.487915f, 104.676247f, 0.000000f}, 1.000000f},
        {201745, {-8423.841797f, 1376.500000f, 130.334946f, 0.000000f}, 1.000000f},
        {201745, {-8423.727539f, 1359.307251f, 117.705063f, 0.000000f}, 1.000000f},
        {201745, {-8423.707031f, 1374.991333f, 125.629562f, 0.000000f}, 1.000000f},
        {201745, {-8419.529297f, 1364.067749f, 116.868858f, 0.000000f}, 1.000000f},
        {201745, {-8417.769531f, 1374.505249f, 134.561874f, 0.000000f}, 1.000000f},
        {201745, {-8417.583008f, 1356.237915f, 134.549622f, 0.000000f}, 1.000000f},
        {201745, {-8410.708008f, 1352.564209f, 108.079910f, 0.000000f}, 1.000000f},
        {201745, {-8407.381836f, 1364.277832f, 104.020813f, 0.000000f}, 1.000000f},
        {201745, {-8406.050781f, 1363.654541f, 117.270264f, 0.000000f}, 1.000000f},
        {201745, {-8405.658203f, 1362.576416f, 129.058914f, 0.000000f}, 1.000000f},
        {201745, {-8404.120117f, 1374.842041f, 108.255386f, 0.000000f}, 1.000000f},
        {201745, {-8399.953125f, 1364.208374f, 124.003937f, 0.000000f}, 1.000000f},
        {207751, {-8419.772461f, 1323.258667f, 101.980766f, 3.141593f}, 0.820000f},
    };
    struct Scene
    {
        uint32 timer = 0;
        uint64 effects[3] = {}, gasbot = 0, adjuster = 0, sassy = 0;
        std::vector<uint64> fire;
    };
    std::map<uint64, Scene> Scenes;
    bool Relevant(Player const* player)
    {
        return player && player->IsInWorld() && player->getRace() == RACE_GOBLIN && Kezan::InCity(player) &&
            !player->GetQuestRewardStatus(Evacuation) &&
            (player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE ||
             player->GetQuestStatus(Quest) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(Quest));
    }
    bool Nearby(Player const* player)
    {
        return player->GetExactDist2d(-8415.0f, 1350.0f) < 110.0f &&
            player->GetPositionZ() > 80.0f && player->GetPositionZ() < 155.0f;
    }
    bool Done(Player const* player, uint32 objective)
    {
        return player->GetQuestRewardStatus(Quest) || player->GetQuestObjectiveCounter(objective) >= 1;
    }
    bool Ready(Player const* player)
    {
        return Done(player, Objectives[0]) && Done(player, Objectives[1]) && Done(player, Objectives[2]);
    }
    bool Active(Player const* player)
    {
        return Relevant(player) && player->IsAlive() && Nearby(player) &&
            player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE;
    }
    void Despawn(Player* player, uint64 guid)
    {
        if (Creature* actor = ObjectAccessor::GetCreature(*player, guid)) actor->DespawnOrUnsummon();
    }
    void Clear(Player* player)
    {
        auto it = Scenes.find(player->GetGUID());
        if (it == Scenes.end()) return;
        for (uint64 guid : it->second.effects) Despawn(player, guid);
        for (uint64 guid : it->second.fire)
            if (GameObject* prop = ObjectAccessor::GetGameObject(*player, guid)) prop->Delete();
        Despawn(player, it->second.gasbot);
        Despawn(player, it->second.adjuster);
        Despawn(player, it->second.sassy);
        Scenes.erase(it);
        if (player->IsInWorld()) player->UpdateObjectVisibility();
    }
    uint64 Spawn(Player* player, uint32 entry, Position const& position)
    {
        if (TempSummon* actor = player->SummonCreature(entry, position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
        {
            // Quest-add hooks may precede the player's phase refresh.
            actor->SetPhased(Phase, true, true);
            return actor->GetGUID();
        }
        return 0;
    }
    void Refresh(Player* player)
    {
        if (!Relevant(player) || !player->IsAlive() || !Nearby(player)) { Clear(player); return; }
        Scene& scene = Scenes[player->GetGUID()];
        if (!ObjectAccessor::GetCreature(*player, scene.sassy))
            scene.sassy = Spawn(player, Sassy, OutsideSassy);
        bool const burned = Done(player, Objectives[3]);
        for (uint32 i = 0; i < 3; ++i)
        {
            if (!burned && Done(player, Objectives[i]))
            {
                if (!ObjectAccessor::GetCreature(*player, scene.effects[i]))
                    scene.effects[i] = Spawn(player, Actors[i], Effects[i]);
            }
            else { Despawn(player, scene.effects[i]); scene.effects[i] = 0; }
        }
        if (!burned) return;
        // Saved objective progress rebuilds the completed scene after a relog.
        if (scene.fire.empty())
            for (Decoration const& decoration : Decorations)
                if (GameObject* prop = player->SummonGameObject(decoration.entry,
                    decoration.position.GetPositionX(), decoration.position.GetPositionY(), decoration.position.GetPositionZ(),
                    decoration.position.GetOrientation(), 0.0f, 0.0f, 0.0f, 1.0f, 0))
                {
                    prop->SetPhased(Phase, false, true);
                    prop->SetObjectScale(decoration.scale);
                    prop->EnableCollision(false);
                    prop->UpdateObjectVisibility();
                    scene.fire.push_back(prop->GetGUID());
                }
        if (!ObjectAccessor::GetCreature(*player, scene.adjuster))
            scene.adjuster = Spawn(player, Adjuster, Claim);
    }
}

class npc_kezan_447_actor : public CreatureScript
{
public:
    npc_kezan_447_actor() : CreatureScript("npc_kezan_447_actor") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 timer = 0;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            // Keep the original indoor quest giver for earlier stages.
            if (me->GetEntry() == Kezan447::Sassy && !owner) return !Kezan447::Relevant(player);
            return owner && owner == player->GetGUID();
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Kezan447::Relevant(player)) { me->DespawnOrUnsummon(1); return; }
            owner = player->GetGUID();
            // This stationary quest giver stands on a prop, above terrain height.
            if (me->GetEntry() == Kezan447::Sassy) me->SetDisableGravity(true);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            if (me->GetEntry() != Kezan447::Adjuster && me->GetEntry() != Kezan447::Sassy) me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            for (uint32 i = 0; i < 3; ++i)
                if (me->GetEntry() == Kezan447::Actors[i]) me->CastSpell(me, Kezan447::Visuals[i], true);
            if (me->GetEntry() == Kezan447::GasTarget) me->CastSpell(me, 70262, true);
            me->UpdateObjectVisibility();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!owner) return; // The persistent indoor Sassy is never a scene summon.
            timer += diff;
            if (timer < 1000) return;
            timer = 0;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!Kezan447::Relevant(player) || !player->IsAlive() || !Kezan447::Nearby(player))
                me->DespawnOrUnsummon();
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE;
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE;
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_447_gasbot : public CreatureScript
{
public:
    npc_kezan_447_gasbot() : CreatureScript("npc_kezan_447_gasbot") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 age = 0, point = 0;
        bool running = false, arrived = false, finished = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!Kezan447::Active(player) || !Kezan447::Ready(player)) { me->DespawnOrUnsummon(1); return; }
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetWalk(false);
            me->SetSpeed(MOVE_RUN, 0.4f);
            me->UpdateObjectVisibility();
        }
        void Move()
        {
            Position const& destination = Kezan447::Route[point];
            me->GetMotionMaster()->MovePoint(point + 1, destination.GetPositionX(), destination.GetPositionY(), destination.GetPositionZ());
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE || !running || finished || id != point + 1) return;
            if (++point == 4) arrived = true;
            else Move();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!Kezan447::Active(player) || !Kezan447::Ready(player)) { me->DespawnOrUnsummon(); return; }
            age += diff;
            if (age >= 45000) { me->DespawnOrUnsummon(); return; } // Failed travel remains retryable.
            if (!running && age >= 1200)
            {
                running = true;
                me->CastSpell(me, 70256, true);
                Move();
            }
            // Retail sends the explosion roughly fifteen seconds after the gas stream starts.
            if (!finished && arrived && age >= 16500)
            {
                finished = true;
                me->RemoveAurasDueToSpell(70256);
                me->CastSpell(me, 70259, true);
                player->KilledMonsterCredit(Kezan447::Gasbot, me->GetGUID());
                Kezan447::Refresh(player);
                me->DespawnOrUnsummon(1500);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_kezan_447_sabotage : public GameObjectScript
{
public:
    go_kezan_447_sabotage() : GameObjectScript("go_kezan_447_sabotage") { }
    static bool Interact(Player* player, GameObject* object)
    {
        // Native interaction spells already perform their cast checks. These models
        // have recessed origins; a second generic +2-yard LOS ray can reject a valid cast.
        if (!Kezan447::Active(player) || !object->isSpawned() || !object->InSamePhase(player) ||
            !object->IsWithinDistInMap(player, INTERACTION_DISTANCE) || player->GetVehicle() || player->IsInCombat()) return true;
        for (uint32 i = 0; i < 3; ++i)
            if (object->GetEntry() == Kezan447::Objects[i])
            {
                if (!Kezan447::Done(player, Kezan447::Objectives[i]))
                {
                    player->KillCreditGO(object->GetEntry(), object->GetGUID());
                    Kezan447::Refresh(player);
                }
                return true;
            }
        if (object->GetEntry() == Kezan447::Panel && Kezan447::Ready(player))
        {
            Kezan447::Scene& scene = Kezan447::Scenes[player->GetGUID()];
            if (!ObjectAccessor::GetCreature(*player, scene.gasbot))
                scene.gasbot = Kezan447::Spawn(player, Kezan447::Gasbot, Kezan447::Start);
        }
        return true; // Suppress the unimplemented native master spells and global GO cooldowns.
    }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE { return Interact(player, object); }
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool GossipHello(Player* player) OVERRIDE { return Interact(player, go); }
    };
    // GAME_OBJ_REPORT_USE calls the AI directly; spell completion also reaches the script hook.
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

class go_kezan_447_scene : public GameObjectScript
{
public:
    go_kezan_447_scene() : GameObjectScript("go_kezan_447_scene") { }
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return go->GetOwnerGUID() && go->GetOwnerGUID() == player->GetGUID();
        }
    };
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

class player_kezan_447 : public PlayerScript
{
public:
    player_kezan_447() : PlayerScript("player_kezan_447") { }
    void OnLogin(Player* player, bool) OVERRIDE { Kezan447::Refresh(player); }
    void OnLogout(Player* player) OVERRIDE { Kezan447::Clear(player); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == Kezan447::Quest)
        { Kezan447::Refresh(player); player->UpdateObjectVisibility(); }
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == Kezan447::Quest)
        { Kezan447::Refresh(player); player->UpdateObjectVisibility(); }
        if (quest->GetQuestId() == Kezan447::Evacuation) Kezan447::Clear(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (!Kezan::InCity(player) && player->IsPhased(Kezan447::Phase))
        {
            player->SetPhased(Kezan447::Phase, false, false);
            player->UpdatePhasing();
        }
        if (!Kezan447::Relevant(player) || !player->IsAlive() || !Kezan447::Nearby(player))
        { Kezan447::Clear(player); return; }
        Kezan447::Scene& scene = Kezan447::Scenes[player->GetGUID()];
        scene.timer += diff;
        if (scene.timer < 1000) return;
        scene.timer = 0;
        Kezan447::Refresh(player);
    }
};

// Quest 14126: Sassy drives to the dock; the boarding mortar reaches the yacht.
namespace KezanSavings
{
    uint32 const Quest = 14126, Car = 37676, Driver = 37680, MovieAura = 91847;
    bool Active(Player const* player)
    {
        if (!player || !player->IsInWorld() || !player->IsAlive() ||
            player->getRace() != RACE_GOBLIN || !Kezan::InCity(player) || player->GetQuestRewardStatus(Quest)) return false;
        QuestStatus status = player->GetQuestStatus(Quest);
        return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
    }
    void Depart(Player* player, Creature* sassy)
    {
        if (!Active(player) || player->IsInCombat() || !sassy ||
            !sassy->IsWithinDistInMap(player, INTERACTION_DISTANCE) ||
            !sassy->IsAIEnabled || !sassy->AI()->CanBeSeenBy(player)) return;
        if (Unit* car = player->GetVehicleBase())
            if (car->GetEntry() == Car) return;
        player->ExitVehicle();
        player->CastSpell(player, 70321, true); // Native summon and seat-one ride aura 66724.
    }
    bool NeedsTransfer(Player const* player)
    {
        return player && player->IsInWorld() && player->getRace() == RACE_GOBLIN &&
            Kezan::InCity(player) && player->GetQuestRewardStatus(Quest);
    }
    void Transfer(Player* player)
    {
        if (!NeedsTransfer(player) || !player->IsAlive()) return;
        player->ExitVehicle();
        player->RemoveAurasDueToSpell(MovieAura);
        player->CastSpell(player, 74100, true); // Native teleport and home bind to Shipwreck Shore.
    }
    void ArrivalPhase(Player* player)
    {
        if (player && player->IsInWorld() && player->IsAlive() && player->getRace() == RACE_GOBLIN &&
            player->GetZoneId() == 4720 && player->GetQuestRewardStatus(Quest) &&
            !player->GetQuestRewardStatus(14239) && !player->HasAura(67851))
            player->CastSpell(player, 67851, true); // Captured Lost Isles Quest Phase 01 (170).
    }
    Position const DriveRoute[] = {
        {-8421.739258f, 1320.237915f, 102.468239f, 0.0f},
        {-8410.167969f, 1328.460449f, 102.301956f, 0.0f},
        {-8397.203125f, 1337.673096f, 102.209015f, 0.0f},
        {-8384.456055f, 1346.730591f, 102.117645f, 0.0f},
        {-8369.579102f, 1348.403564f, 101.086578f, 0.0f},
        {-8342.950195f, 1337.795166f, 89.148422f, 0.0f},
        {-8330.457031f, 1329.067871f, 87.226723f, 0.0f},
        {-8317.763672f, 1319.943237f, 87.773170f, 0.0f},
        {-8305.110352f, 1312.178589f, 82.903160f, 0.0f},
        {-8293.255859f, 1305.998413f, 74.914886f, 0.0f},
        {-8282.540039f, 1301.202759f, 64.768524f, 0.0f},
        {-8270.350586f, 1297.239136f, 55.676590f, 0.0f},
        {-8242.799805f, 1292.695312f, 41.069904f, 0.0f},
        {-8228.319336f, 1291.770996f, 35.778225f, 0.0f},
        {-8213.317383f, 1291.567139f, 31.779392f, 0.0f},
        {-8197.813477f, 1291.898560f, 29.182610f, 0.0f},
        {-8166.768555f, 1295.730469f, 24.992208f, 0.0f},
        {-8137.721191f, 1296.735474f, 20.872149f, 0.0f},
        {-8128.993164f, 1309.821655f, 19.229609f, 0.0f},
        {-8124.812988f, 1324.893921f, 18.010490f, 0.0f},
        {-8121.137695f, 1356.043823f, 18.500309f, 0.0f},
        {-8121.215820f, 1370.792725f, 22.178635f, 0.0f},
        {-8120.568848f, 1386.255493f, 23.702044f, 0.0f},
        {-8115.632324f, 1416.532837f, 16.946747f, 0.0f},
        {-8108.864746f, 1457.717041f, 9.980027f, 0.0f},
        {-8121.100830f, 1472.685791f, 10.543935f, 0.0f},
        {-8122.350830f, 1499.935791f, 11.043935f, 0.0f},
        {-8104.850830f, 1530.185791f, 9.543935f, 0.0f},
        {-8095.600830f, 1572.185791f, 9.043935f, 0.0f},
        {-8095.100830f, 1604.185791f, 8.793935f, 0.0f},
        {-8094.350830f, 1641.435791f, 9.543935f, 0.0f},
        {-8101.600830f, 1686.185791f, 14.793935f, 0.0f},
        {-8112.350830f, 1697.935791f, 18.793935f, 0.0f},
        {-8124.350830f, 1710.185791f, 27.043935f, 0.0f},
        {-8133.850830f, 1725.935791f, 33.043935f, 0.0f},
        {-8137.100830f, 1736.435791f, 34.793935f, 0.0f},
        {-8137.850830f, 1745.685791f, 35.293935f, 0.0f},
        {-8134.100830f, 1759.435791f, 34.043935f, 0.0f},
        {-8126.350830f, 1771.185791f, 31.543935f, 0.0f},
        {-8113.100830f, 1783.685791f, 28.543935f, 0.0f},
        {-8101.350830f, 1795.185791f, 31.293935f, 0.0f},
        {-8085.350830f, 1821.185791f, 39.293935f, 0.0f},
        {-8070.600830f, 1822.935791f, 42.793935f, 0.0f},
        {-8055.600830f, 1822.185791f, 43.043935f, 0.0f},
        {-8040.600830f, 1822.435791f, 41.793935f, 0.0f},
        {-8024.600830f, 1821.685791f, 35.543935f, 0.0f},
        {-8000.850830f, 1821.185791f, 24.793935f, 0.0f},
        {-7976.600830f, 1829.935791f, 14.043935f, 0.0f},
        {-7956.850830f, 1834.685791f, 9.793935f, 0.0f},
        {-7934.600830f, 1834.935791f, 6.543935f, 0.0f},
        {-7902.350830f, 1836.185791f, 5.293935f, 0.0f},
        {-7885.850830f, 1835.685791f, 4.793935f, 0.0f},
    };
}

bool npc_kezan_447_actor::OnGossipHello(Player* player, Creature* creature)
{
    if (creature->GetEntry() != Kezan447::Sassy || !KezanSavings::Active(player)) return false;
    player->PrepareQuestMenu(creature->GetGUID());
    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready. Let's get to the yacht!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 14126);
    player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
    return true;
}

bool npc_kezan_447_actor::OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
{
    if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 14126) return false;
    player->CLOSE_GOSSIP_MENU();
    KezanSavings::Depart(player, creature);
    return true;
}

class npc_kezan_savings_driver : public CreatureScript
{
public:
    npc_kezan_savings_driver() : CreatureScript("npc_kezan_savings_driver") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Creature* car = summoner ? summoner->ToCreature() : nullptr;
            owner = car ? Kezan::Owner(car) : 0;
            if (!owner || !car || car->GetEntry() != KezanSavings::Car || !car->GetVehicleKit())
            { me->DespawnOrUnsummon(1); return; }
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            me->EnterVehicle(car, 0);
            me->UpdateObjectVisibility();
        }
        uint32 check = 0;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            check += diff;
            if (check < 1000) return;
            check = 0;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!KezanSavings::Active(player) || !me->GetVehicleBase() ||
                me->GetVehicleBase()->GetEntry() != KezanSavings::Car) me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_kezan_savings_hot_rod : public CreatureScript
{
public:
    npc_kezan_savings_hot_rod() : CreatureScript("npc_kezan_savings_hot_rod") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0, driver = 0;
        uint32 timer = 0, age = 0;
        bool driving = false, ending = false;
        void OnCharmed(bool) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!KezanSavings::Active(player) || !me->GetVehicleKit()) { me->DespawnOrUnsummon(1); return; }
            owner = player->GetGUID();
            me->setFaction(player->getFaction());
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetPhased(Kezan447::Phase, true, true);
            std::list<Creature*> cars;
            GetCreatureListWithEntryInGrid(cars, me, KezanSavings::Car, 200.0f);
            for (Creature* car : cars)
                if (car != me && Kezan::Owner(car) == owner) car->DespawnOrUnsummon();
            if (TempSummon* sassy = me->SummonCreature(KezanSavings::Driver, *me, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                driver = sassy->GetGUID();
            me->UpdateObjectVisibility();
        }
        void Cleanup()
        {
            if (ending) return;
            ending = true;
            me->StopMoving();
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
                if (player->GetVehicleBase() == me)
                {
                    // Clear the ride's descent before the client reports its landing.
                    if (player->IsAlive()) player->CastSpell(player, 89099, true);
                    player->ExitVehicle();
                    player->SetFallInformation(0, me->GetPositionZ());
                }
            if (Creature* sassy = ObjectAccessor::GetCreature(*me, driver)) sassy->DespawnOrUnsummon();
            me->DespawnOrUnsummon(1000);
        }
        void JustDied(Unit*) OVERRIDE { Cleanup(); }
        void OnSpellClick(Unit* clicker, bool& result) OVERRIDE { result = clicker && clicker->GetGUID() == owner; }
        void PassengerBoarded(Unit* passenger, int8 seat, bool apply) OVERRIDE
        {
            if (ending || !passenger || passenger->GetGUID() != owner) return;
            if (!apply || seat != 1) Cleanup();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (ending) return;
            age += diff; timer += diff;
            if (timer < 200) return;
            timer = 0;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!KezanSavings::Active(player) || !me->GetVehicleKit() ||
                !ObjectAccessor::GetCreature(*me, driver) || age > 100000)
            { Cleanup(); return; }
            if (player->GetVehicleBase() != me)
            {
                if (driving || age > 5000) Cleanup();
                return;
            }
            if (!driving)
            {
                if (age < 1000) return;
                driving = true;
                Movement::MoveSplineInit init(me);
                Movement::PointsArray path;
                for (Position const& point : KezanSavings::DriveRoute)
                    path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
                init.MovebyPath(path);
                // The road spans more than the packed +/-256 yard XY range.
                // Packing this entire spline wraps points into buildings and sky.
                init.SetUncompressed();
                init.SetWalk(false);
                init.SetVelocity(21.98f);
                if (init.Launch() <= 0) Cleanup();
                return;
            }
            if (me->movespline->Finalized()) Cleanup();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_kezan_savings_boarding_mortar : public GameObjectScript
{
public:
    go_kezan_savings_boarding_mortar() : GameObjectScript("go_kezan_savings_boarding_mortar") { }
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return KezanSavings::Active(player); }
    };
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
    bool OnGossipHello(Player* player, GameObject* mortar) OVERRIDE
    {
        if (!KezanSavings::Active(player) || player->IsInCombat() || player->GetVehicleBase() ||
            player->IsInFlight() || player->IsFalling() || !mortar->IsWithinDistInMap(player, INTERACTION_DISTANCE)) return true;
        player->CastSpell(player, 89099, true); // Native vehicle-exit safe fall also protects the launch.
        player->SetFallInformation(0, player->GetPositionZ());
        player->CastSpell(player, 92633, true); // Native boarding-mortar jump to its database destination.
        return true;
    }
};

class player_kezan_life_savings : public PlayerScript
{
public:
    player_kezan_life_savings() : PlayerScript("player_kezan_life_savings") { }
    std::map<uint64, uint32> movieTimers;
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() != KezanSavings::Quest) return;
        player->ExitVehicle();
        // The native reward spell has already started movie 22. A client completion
        // packet normally finishes the handoff; this is only a missing-ack fallback.
        movieTimers[player->GetGUID()] = 125000;
    }
    void OnCinematicComplete(Player* player) OVERRIDE
    {
        if (!KezanSavings::NeedsTransfer(player) || !player->HasAura(KezanSavings::MovieAura)) return;
        movieTimers.erase(player->GetGUID());
        KezanSavings::Transfer(player);
    }
    void OnLogin(Player* player, bool) OVERRIDE
    {
        // Rewarded progress survives a disconnect during the movie.
        if (KezanSavings::NeedsTransfer(player)) movieTimers[player->GetGUID()] = 2000;
        KezanSavings::ArrivalPhase(player);
    }
    void OnLogout(Player* player) OVERRIDE { movieTimers.erase(player->GetGUID()); }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { KezanSavings::ArrivalPhase(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        auto it = movieTimers.find(player->GetGUID());
        if (it == movieTimers.end()) return;
        if (!KezanSavings::NeedsTransfer(player)) { movieTimers.erase(it); KezanSavings::ArrivalPhase(player); return; }
        if (!player->IsAlive()) return;
        if (it->second > diff) { it->second -= diff; return; }
        movieTimers.erase(it);
        KezanSavings::Transfer(player);
    }
};


void AddSC_kezan()
{
    new npc_defiant_troll();
    new npc_kezan_training_dummy();
    new npc_kezan_homie();
    new npc_kezan_hot_rod();
    new npc_kezan_hired_looter();
    new spell_kezan_stolen_loot();
    new player_kezan_robbing_hoods();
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
    new npc_kezan_party_guest();
    new spell_kezan_party_activity();
    new player_kezan_party();
    new npc_kezan_pirate_party_crasher();
    new player_kezan_pirates();
    new npc_kezan_upstairs_gallywix();
    new player_kezan_upstairs_gallywix();
    new npc_kezan_bank_vault();
    new go_kezan_bank_vault();
    new spell_kezan_bank_interact();
    new spell_kezan_bank_tool();
    new spell_kezan_bank_reward();
    new player_kezan_bank();
    new go_kezan_kajamite_deposit();
    new go_kezan_kajamite_chunk();
    new spell_kezan_kablooey_bombs();
    new npc_kezan_villa_patrol();
    new player_kezan_mook_disguise();
    new spell_kezan_mook_cap();
    new npc_kezan_vinny_slapchop();
    new npc_kezan_447_actor();
    new npc_kezan_447_gasbot();
    new go_kezan_447_sabotage();
    new go_kezan_447_scene();
    new player_kezan_447();
    new npc_kezan_savings_driver();
    new npc_kezan_savings_hot_rod();
    new go_kezan_savings_boarding_mortar();
    new player_kezan_life_savings();
    new player_kezan_opening();
}
