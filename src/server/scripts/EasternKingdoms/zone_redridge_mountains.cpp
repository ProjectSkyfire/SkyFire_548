/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "MotionMaster.h"
#include "TemporarySummon.h"
#include "ObjectMgr.h"
#include "GossipDef.h"
#include <cmath>
#include <list>
#include <map>
#include <mutex>
#include "GameObject.h"
#include "Map.h"

namespace OslowRescue
{
    enum : uint32 { Quest = 26520, CanyonEttin = 43094, SubduedEttin = 43197,
        Foreman = 341, Boulder = 43196, ControlOrb = 80704, Approach = 1 };

    Creature* Companion(Player* player)
    {
        std::list<Creature*> ettins;
        GetCreatureListWithEntryInGrid(ettins, player, SubduedEttin, 100.0f);
        for (Creature* ettin : ettins)
            if (ettin->IsAlive() && ettin->GetOwnerGUID() == player->GetGUID())
                return ettin;
        return nullptr;
    }
}

// The static foreman serializes the shared bridge scene and restores its actors.
class npc_redridge_foreman_oslow : public CreatureScript
{
public:
    npc_redridge_foreman_oslow() : CreatureScript("npc_redridge_foreman_oslow") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 ettin = 0;
        uint64 boulder = 0;
        uint32 resetTimer = 0;

        void Reset() OVERRIDE
        {
            if (Creature* rock = ObjectAccessor::GetCreature(*me, boulder))
            {
                rock->GetMotionMaster()->Clear();
                Position const& home = rock->GetHomePosition();
                rock->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
                rock->SetVisible(true);
            }
            ettin = boulder = 0;
            resetTimer = 0;
            me->SetStandState(UNIT_STAND_STATE_DEAD);
            me->SetReactState(REACT_PASSIVE);
        }
        uint64 GetGUID(int32 /*id*/) const OVERRIDE { return ettin; }
        void SetGUID(uint64 guid, int32 /*id*/) OVERRIDE
        {
            if (ettin)
                return;
            ettin = guid;
            if (Creature* rock = me->FindNearestCreature(OslowRescue::Boulder, 10.0f))
                boulder = rock->GetGUID();
            resetTimer = 60000;
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (action == 1)
                resetTimer = 30000;
            else if (action == 2)
                Reset();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!resetTimer)
                return;
            if (resetTimer <= diff)
                Reset();
            else
                resetTimer -= diff;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_redridge_subdued_ettin : public CreatureScript
{
public:
    npc_redridge_subdued_ettin() : CreatureScript("npc_redridge_subdued_ettin") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint64 foreman = 0;
        uint64 boulder = 0;
        uint32 timer = 0;
        uint32 ownerCheck = 1000;
        uint8 stage = 0;
        bool prompted = false;

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID();
            me->SetOwnerGUID(owner);
            me->setFaction(summoner->getFaction());
            me->SetReactState(REACT_DEFENSIVE);
            me->SetWalk(false);
            me->GetMotionMaster()->MoveFollow(summoner, 4.0f, 2.5f);
        }
        void Release()
        {
            if (Creature* oslow = ObjectAccessor::GetCreature(*me, foreman))
                if (oslow->AI()->GetGUID() == me->GetGUID())
                    oslow->AI()->DoAction(2);
            foreman = 0;
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { Release(); }
        void EnterEvadeMode() OVERRIDE
        {
            me->CombatStop(true);
            me->DeleteThreatList();
            if (!stage)
                if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
                    me->GetMotionMaster()->MoveFollow(player, 4.0f, 2.5f);
        }
        void DoAction(int32 /*action*/) OVERRIDE
        {
            if (stage)
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            Creature* oslow = me->FindNearestCreature(OslowRescue::Foreman, 35.0f);
            Creature* rock = me->FindNearestCreature(OslowRescue::Boulder, 35.0f);
            if (!player || player->GetQuestStatus(OslowRescue::Quest) != QUEST_STATUS_INCOMPLETE ||
                !oslow || !rock || oslow->AI()->GetGUID() || !player->IsWithinDistInMap(oslow, 35.0f))
                return;
            foreman = oslow->GetGUID();
            boulder = rock->GetGUID();
            oslow->AI()->SetGUID(me->GetGUID());
            me->CombatStop(true);
            me->DeleteThreatList();
            me->SetReactState(REACT_PASSIVE);
            stage = 1;
            timer = 20000; // Abort an unreachable approach without granting credit.
            float x, y, z;
            rock->GetClosePoint(x, y, z, me->GetObjectSize(), 0.0f, rock->GetAngle(me));
            me->GetMotionMaster()->MovePoint(OslowRescue::Approach, x, y, z);
        }
        void MovementInform(uint32 type, uint32 id) OVERRIDE
        {
            if (type != POINT_MOTION_TYPE || id != OslowRescue::Approach || stage != 1)
                return;
            Creature* rock = ObjectAccessor::GetCreature(*me, boulder);
            if (!rock || !me->IsWithinDistInMap(rock, 8.0f))
                return;
            me->SetFacingToObject(rock);
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
            stage = 2;
            timer = 3000;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (ownerCheck <= diff)
            {
                ownerCheck = 1000;
                if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 100.0f) ||
                    player->GetQuestStatus(OslowRescue::Quest) != QUEST_STATUS_INCOMPLETE)
                {
                    if (stage != 5)
                        Release();
                    me->DespawnOrUnsummon();
                    return;
                }
                if (!stage && !prompted && me->FindNearestCreature(OslowRescue::Foreman, 30.0f))
                {
                    prompted = true;
                    me->MonsterSay("Use your Ettin Control Orb to make me lift the boulder!", Language::LANG_UNIVERSAL, player);
                }
            }
            else
                ownerCheck -= diff;

            if (stage)
            {
                if (timer > diff) { timer -= diff; return; }
                Creature* oslow = ObjectAccessor::GetCreature(*me, foreman);
                Creature* rock = ObjectAccessor::GetCreature(*me, boulder);
                if (stage == 1 || !player || !oslow || !rock || oslow->AI()->GetGUID() != me->GetGUID())
                {
                    Release();
                    me->DespawnOrUnsummon();
                    return;
                }
                if (stage == 2)
                {
                    // Lift first, then throw the boulder into Lake Everstill.
                    rock->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 5.0f, me->GetOrientation());
                    oslow->SetStandState(UNIT_STAND_STATE_STAND);
                    stage = 3;
                    timer = 2000;
                }
                else if (stage == 3)
                {
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                    rock->GetMotionMaster()->MoveJump(-9275.0f, -2325.0f, 58.0f, 20.0f, 10.0f);
                    stage = 4;
                    timer = 3000;
                }
                else
                {
                    rock->SetVisible(false);
                    oslow->MonsterSay("I'm free! Thank you!", Language::LANG_UNIVERSAL, player);
                    if (player->IsWithinDistInMap(oslow, 50.0f) && player->GetQuestStatus(OslowRescue::Quest) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(OslowRescue::Foreman);
                    oslow->AI()->DoAction(1);
                    stage = 5;
                    foreman = 0; // Oslow now owns the delayed reset.
                    me->DespawnOrUnsummon(3000);
                    timer = 60000;
                }
                return;
            }
            if (player && !me->GetVictim())
                if (Unit* enemy = player->getAttackerForHelper())
                    if (me->IsValidAttackTarget(enemy) && me->IsWithinDistInMap(enemy, 30.0f))
                        AttackStart(enemy);
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_redridge_ettin_control_orb : public SpellScriptLoader
{
public:
    spell_redridge_ettin_control_orb() : SpellScriptLoader("spell_redridge_ettin_control_orb") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || player->GetQuestStatus(OslowRescue::Quest) != QUEST_STATUS_INCOMPLETE)
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (OslowRescue::Companion(player))
                return player->FindNearestCreature(OslowRescue::Foreman, 35.0f) ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_HERE;
            Creature* target = player->GetSelectedUnit() ? player->GetSelectedUnit()->ToCreature() : nullptr;
            if (!target || target->GetEntry() != OslowRescue::CanyonEttin || !target->IsAlive())
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (!player->IsWithinDistInMap(target, 20.0f))
                return SpellCastResult::SPELL_FAILED_OUT_OF_RANGE;
            return player->IsWithinLOSInMap(target) ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_LINE_OF_SIGHT;
        }
        void Target(WorldObject*& target) { target = GetCaster(); }
        void Handle(SpellEffIndex /*index*/)
        {
            PreventHitDefaultEffect(EFFECT_0);
            Player* player = GetCaster()->ToPlayer();
            if (!player || player->GetQuestStatus(OslowRescue::Quest) != QUEST_STATUS_INCOMPLETE)
                return;
            if (Creature* ettin = OslowRescue::Companion(player))
            {
                ettin->AI()->DoAction(1);
                return;
            }
            Creature* target = player->GetSelectedUnit() ? player->GetSelectedUnit()->ToCreature() : nullptr;
            if (!target || target->GetEntry() != OslowRescue::CanyonEttin || !target->IsAlive() || !player->IsWithinDistInMap(target, 20.0f))
                return;
            if (player->SummonCreature(OslowRescue::SubduedEttin, target->GetPositionX(), target->GetPositionY(),
                target->GetPositionZ(), target->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 900000))
                target->DespawnOrUnsummon();
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::Target, EFFECT_1, TARGET_UNIT_NEARBY_ENTRY);
            OnEffectHitTarget += SpellEffectFn(Script::Handle, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

// Tuning the Gnomecorder is a remote conversation through the quest portrait UI.
class at_redridge_gnomecorder_transmission : public AreaTriggerScript
{
public:
    at_redridge_gnomecorder_transmission() : AreaTriggerScript("at_redridge_gnomecorder_transmission") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) OVERRIDE
    {
        constexpr uint32 questId = 26512;
        if (!player->IsAlive() || player->GetQuestStatus(questId) != QUEST_STATUS_INCOMPLETE)
            return true;

        // This hook receives both entry and exit notifications. Only start while
        // inside the graveyard volume, including its vertical bounds.
        double const rotation = -trigger->box_orientation;
        double const dx = player->GetPositionX() - trigger->x;
        double const dy = player->GetPositionY() - trigger->y;
        double const localX = dx * std::cos(rotation) - dy * std::sin(rotation);
        double const localY = dy * std::cos(rotation) + dx * std::sin(rotation);
        if (player->GetMapId() != trigger->mapid ||
            std::fabs(localX) > trigger->box_x * 0.5f + 5.0f ||
            std::fabs(localY) > trigger->box_y * 0.5f + 5.0f ||
            std::fabs(player->GetPositionZ() - trigger->z) > trigger->box_z * 0.5f + 5.0f)
            return true;

        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest)
            return true;

        player->CastSpell(player, 81769, true); // Receiver static, private to this player.
        player->AreaExploredOrEventHappens(questId);
        if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
            player->PlayerTalkClass->SendQuestGiverOfferReward(quest, player->GetGUID(), true);
        return true;
    }
};

// Keep quest-only supplies closed once the player no longer needs their loot.
class go_redridge_supply_crate : public GameObjectScript
{
public:
    go_redridge_supply_crate() : GameObjectScript("go_redridge_supply_crate") { }
    bool OnGossipHello(Player* player, GameObject* /*crate*/) OVERRIDE
    {
        return player->GetQuestStatus(26513) != QUEST_STATUS_INCOMPLETE || !player->HasQuestForItem(58896);
    }
};

namespace BravoCompany
{
    uint32 const RescueQuests[4] = {26587, 26560, 26561, 26562};
    uint32 const Companions[4] = {43300, 43305, 43303, 43302};
    uint32 const Summons[4] = {80893, 80940, 80941, 80943};
    uint32 const Detection[4] = {81004, 81010, 81019, 81080};

    bool Rewarded(Player* player, uint32 quest) { return player->GetQuestRewardStatus(quest); }
    bool InLog(Player* player, uint32 quest)
    {
        QuestStatus status = player->GetQuestStatus(quest);
        return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
    }
    Creature* Owned(Player* player, uint32 entry)
    {
        std::list<Creature*> list;
        GetCreatureListWithEntryInGrid(list, player, entry, 120.0f);
        for (Creature* creature : list)
            if (creature->IsAlive() && creature->GetOwnerGUID() == player->GetGUID())
                return creature;
        return nullptr;
    }
    bool Active(Player* player)
    {
        return player->GetZoneId() == 44 && player->IsAlive() && !Rewarded(player, 26563) &&
            (InLog(player, 26586) || Rewarded(player, 26586) || InLog(player, 26587) || Rewarded(player, 26587));
    }
    void Sync(Player* player)
    {
        bool active = Active(player);
        for (uint8 i = 0; i != 4; ++i)
        {
            Creature* member = Owned(player, Companions[i]);
            bool rescued = active && Rewarded(player, RescueQuests[i]);
            if (rescued && !member)
                player->CastSpell(player, Summons[i], true);
            else if (!rescued && member)
                member->DespawnOrUnsummon();

            bool visible = active && !Rewarded(player, RescueQuests[i]) &&
                (i == 0 || Rewarded(player, RescueQuests[i - 1]));
            if (i == 3 && Owned(player, 43275))
                visible = false; // The freed, personal Danforth replaces the suspended actor.
            if (visible && !player->HasAura(Detection[i]))
                player->CastSpell(player, Detection[i], true);
            else if (!visible)
                player->RemoveAurasDueToSpell(Detection[i]);
        }

        // Keep the rescued foreman available at the bridge for his follow-up.
        if (player->IsAlive() && player->GetMapId() == 0 && Rewarded(player, 26520) && !Rewarded(player, 26569) &&
            player->GetDistance(-9273.9f, -2287.73f, 68.25f) < 80.0f && !Owned(player, 43194))
            if (Creature* oslow = player->SummonCreature(43194, -9268.0f, -2282.0f, 68.25f, 3.0f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 300000))
                oslow->SetOwnerGUID(player->GetGUID());
    }
}

class player_redridge_bravo_company : public PlayerScript
{
public:
    player_redridge_bravo_company() : PlayerScript("player_redridge_bravo_company") { }
    std::map<uint64, uint32> timers;
    std::mutex timerMutex;
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        {
            std::lock_guard<std::mutex> lock(timerMutex);
            uint32& timer = timers[player->GetGUID()];
            if (timer > diff) { timer -= diff; return; }
            timer = 5000;
        }
        BravoCompany::Sync(player);
    }
    void OnLogout(Player* player) OVERRIDE
    {
        std::lock_guard<std::mutex> lock(timerMutex);
        timers.erase(player->GetGUID());
    }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() >= 26560 && quest->GetQuestId() <= 26587)
            BravoCompany::Sync(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object* giver) OVERRIDE
    {
        uint32 id = quest->GetQuestId();
        if (id == 26587 || id == 26560)
            if (giver && giver->ToCreature())
                if (GameObject* cage = giver->ToCreature()->FindNearestGameObject(id == 26587 ? 204383 : 204393, 15.0f))
                    cage->UseDoorOrButton(10000);
        if (id == 26562 && giver && giver->ToCreature() && giver->ToCreature()->ToTempSummon())
            giver->ToCreature()->DespawnOrUnsummon(1000);
        if (id == 26520 || id == 26569 || (id >= 26560 && id <= 26587))
            BravoCompany::Sync(player);
    }
};

class npc_redridge_bravo_companion : public CreatureScript
{
public:
    npc_redridge_bravo_companion() : CreatureScript("npc_redridge_bravo_companion") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        return creature->GetOwnerGUID() && creature->GetOwnerGUID() != player->GetGUID();
    }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 1000;
        uint32 fireball = 1000;
        uint32 flamestrike = 6000;
        void Follow(Player* player)
        {
            uint8 slot = 0;
            for (uint8 i = 0; i != 4; ++i)
                if (me->GetEntry() == BravoCompany::Companions[i]) slot = i;
            me->SetWalk(false);
            me->SetSpeed(MOVE_RUN, player->GetSpeedRate(MOVE_RUN), true);
            me->GetMotionMaster()->MoveFollow(player, 3.0f + slot, 1.0f + slot * 1.4f);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID();
            me->SetOwnerGUID(owner);
            me->setFaction(summoner->getFaction());
            me->SetReactState(REACT_DEFENSIVE);
            if (Player* player = summoner->ToPlayer()) Follow(player);
        }
        void EnterEvadeMode() OVERRIDE
        {
            me->CombatStop(true);
            me->DeleteThreatList();
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner)) Follow(player);
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { me->DespawnOrUnsummon(1000); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (check <= diff)
            {
                check = 1000;
                if (!player || !BravoCompany::Active(player) || !me->IsWithinDistInMap(player, 120.0f))
                { me->DespawnOrUnsummon(); return; }
                if (!me->IsInCombat()) Follow(player);
            }
            else check -= diff;
            if (player && !me->GetVictim())
                if (Unit* target = player->getAttackerForHelper())
                    if (me->IsValidAttackTarget(target) && me->IsWithinDistInMap(target, 40.0f)) AttackStart(target);
            if (!UpdateVictim()) return;
            if (me->GetEntry() == 43300)
            {
                if (me->HasUnitState(UNIT_STATE_CASTING)) return;
                if (fireball > diff) fireball -= diff; else fireball = 0;
                if (flamestrike > diff) flamestrike -= diff; else flamestrike = 0;
                if (!flamestrike) { DoCastVictim(81030); flamestrike = 12000; }
                else if (!fireball) { DoCastVictim(81029); fireball = 3000; }
            }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

// Only the released, owned Danforth accepts the turn-in. Other prisoners retain
// the native quest dialogue and become companions when their rescue is rewarded.
class npc_redridge_bravo_prisoner : public CreatureScript
{
public:
    npc_redridge_bravo_prisoner() : CreatureScript("npc_redridge_bravo_prisoner") { }
    bool OnGossipHello(Player* player, Creature* prisoner) OVERRIDE
    {
        if (prisoner->GetOwnerGUID())
            return prisoner->GetOwnerGUID() != player->GetGUID();
        return prisoner->GetEntry() == 43275;
    }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 check = 1000;
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            if (me->GetEntry() == 43275 && !me->ToTempSummon())
            {
                // The captive must remain above the pool until the lever is used.
                me->SetInhabitType(INHABIT_AIR);
                me->SetDisableGravity(true);
                me->SetHover(true);
                me->SetControlled(true, UNIT_STATE_ROOT);
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                Position const& home = me->GetHomePosition();
                me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
            }
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID();
            me->SetOwnerGUID(owner);
            me->SetInhabitType(INHABIT_GROUND | INHABIT_WATER);
            me->SetControlled(false, UNIT_STATE_ROOT);
            me->SetHover(false);
            me->SetDisableGravity(false);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            me->RemoveAurasDueToSpell(81079);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->SetReactState(REACT_PASSIVE);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!owner) return;
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 100.0f) ||
                !BravoCompany::InLog(player, 26562)) me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_redridge_bravo_rescue : public GameObjectScript
{
public:
    go_redridge_bravo_rescue() : GameObjectScript("go_redridge_bravo_rescue") { }
    bool OnGossipHello(Player* player, GameObject* object) OVERRIDE
    {
        switch (object->GetEntry())
        {
            case 204388:
                return player->GetQuestStatus(26573) != QUEST_STATUS_INCOMPLETE ||
                    (!player->HasQuestForItem(58956) && !player->HasQuestForItem(58957));
            case 204389:
                return player->GetQuestStatus(26587) != QUEST_STATUS_INCOMPLETE || !player->HasQuestForItem(58950);
            case 204383:
            case 204393:
            {
                uint32 quest = object->GetEntry() == 204383 ? 26587 : 26560;
                uint32 key = object->GetEntry() == 204383 ? 58950 : 58969;
                if (BravoCompany::InLog(player, quest) && player->HasItemCount(key))
                    object->UseDoorOrButton(10000);
                return true;
            }
            case 204403:
            {
                if (!BravoCompany::InLog(player, 26562) || !player->HasItemCount(59033) || BravoCompany::Owned(player, 43275))
                    return true;
                Creature* bound = nullptr;
                std::list<Creature*> prisoners;
                GetCreatureListWithEntryInGrid(prisoners, object, 43275, 40.0f);
                for (Creature* prisoner : prisoners)
                    if (!prisoner->GetOwnerGUID() && prisoner->IsAlive()) { bound = prisoner; break; }
                if (!bound) return true;
                object->UseDoorOrButton(10000);
                if (Creature* freed = player->SummonCreature(43275, bound->GetPositionX(), bound->GetPositionY(),
                    bound->GetPositionZ(), bound->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 300000))
                {
                    float z = player->GetMap()->GetWaterOrGroundLevel(bound->GetPositionX(),
                        bound->GetPositionY(), bound->GetPositionZ());
                    if (z > INVALID_HEIGHT && z < bound->GetPositionZ())
                        freed->GetMotionMaster()->MoveJump(bound->GetPositionX(), bound->GetPositionY(), z, 5.0f, 3.0f);
                    player->RemoveAurasDueToSpell(81080);
                    freed->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                }
                return true;
            }
        }
        return false;
    }
};

class npc_redridge_rescued_oslow : public CreatureScript
{
public:
    npc_redridge_rescued_oslow() : CreatureScript("npc_redridge_rescued_oslow") { }
    bool OnGossipHello(Player* player, Creature* oslow) OVERRIDE
    {
        return oslow->GetOwnerGUID() != player->GetGUID() || !BravoCompany::Rewarded(player, 26520);
    }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 1000;
        void Reset() OVERRIDE { me->SetReactState(REACT_PASSIVE); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
            if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 100.0f) || BravoCompany::Rewarded(player, 26569))
                me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_redridge_mountains()
{
    new player_redridge_bravo_company();
    new npc_redridge_bravo_companion();
    new npc_redridge_bravo_prisoner();
    new npc_redridge_rescued_oslow();
    new go_redridge_bravo_rescue();
    new go_redridge_supply_crate();
    new at_redridge_gnomecorder_transmission();
    new npc_redridge_foreman_oslow();
    new npc_redridge_subdued_ettin();
    new spell_redridge_ettin_control_orb();
}
