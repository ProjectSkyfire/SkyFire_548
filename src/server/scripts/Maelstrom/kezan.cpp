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
#include "KezanOpeningRules.h"
#include <array>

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
            me->AddUnitState(UNIT_STATE_ROOT);
            me->SetFullHealth();
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            reset = 5000;
        }
        void SpellHit(Unit* caster, SpellInfo const* spell) OVERRIDE
        {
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
            if (reset > diff) { reset -= diff; return; }
            EnterEvadeMode();
            Reset();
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
    new player_kezan_opening();
}
