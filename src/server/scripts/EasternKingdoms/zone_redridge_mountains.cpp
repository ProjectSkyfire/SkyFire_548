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

void AddSC_redridge_mountains()
{
    new go_redridge_supply_crate();
    new at_redridge_gnomecorder_transmission();
    new npc_redridge_foreman_oslow();
    new npc_redridge_subdued_ettin();
    new spell_redridge_ettin_control_orb();
}
