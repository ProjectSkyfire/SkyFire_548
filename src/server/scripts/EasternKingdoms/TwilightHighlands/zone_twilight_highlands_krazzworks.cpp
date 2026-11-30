/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "SpellScript.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "Spell.h"
#include "KrazzCannonTrajectory.h"
#include <deque>
#include <map>

namespace Krazzworks
{
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetTeam() == HORDE &&
            player->GetMapId() == 0 && player->GetZoneId() == 4922 && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }
    Player* Gunner(Unit* unit)
    {
        return unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    }
    Creature* Leak(Player* player)
    {
        if (!Active(player, 28584)) return nullptr;
        std::list<Creature*> candidates;
        GetCreatureListWithEntryInGrid(candidates, player, 49451, 8.0f);
        Creature* nearest = nullptr;
        for (Creature* creature : candidates)
            if (creature->IsAlive() && creature->IsPhased(player) && creature->IsWithinLOSInMap(player) &&
                !creature->AI()->GetGUID(player->GetGUIDLow()) &&
                (!nearest || player->GetExactDist(creature) < player->GetExactDist(nearest))) nearest = creature;
        return nearest;
    }
}

class npc_krazzworks_rescue_target : public CreatureScript
{
public:
    npc_krazzworks_rescue_target() : CreatureScript("npc_krazzworks_rescue_target") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        std::map<uint32, uint32> completed;
        uint64 GetGUID(int32 id = 0) const OVERRIDE { return completed.count(uint32(id)) != 0; }
        void SetGUID(uint64 guid, int32 /*id*/ = 0) OVERRIDE { completed[GUID_LOPART(guid)] = 300000; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry() == 49451 && !Krazzworks::Active(player, 28584)) return false;
            if (TempSummon* summon = me->ToTempSummon())
                if (IS_PLAYER_GUID(summon->GetSummonerGUID())) return summon->GetSummonerGUID() == player->GetGUID();
            return !completed.count(player->GetGUIDLow());
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            for (auto it = completed.begin(); it != completed.end();)
                if (it->second <= diff) it = completed.erase(it); else { it->second -= diff; ++it; }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_krazzworks_valve_visibility : public PlayerScript
{
public:
    player_krazzworks_valve_visibility() : PlayerScript("player_krazzworks_valve_visibility") { }
    std::map<uint64, uint32> questStates;
    void OnUpdate(Player* player, uint32 /*diff*/) OVERRIDE
    {
        if (!player->IsInWorld()) return;
        if (player->GetMapId() != 0 || player->GetZoneId() != 4922)
        { questStates.erase(player->GetGUID()); return; }
        uint32 status = player->GetQuestStatus(28584);
        auto it = questStates.find(player->GetGUID());
        if (it == questStates.end() || it->second != status)
        {
            questStates[player->GetGUID()] = status;
            // Accepting or abandoning the quest need not change the attack phase.
            player->UpdateObjectVisibility();
        }
    }
    void OnLogout(Player* player) OVERRIDE { questStates.erase(player->GetGUID()); }
};

class spell_krazzworks_blast_tape : public SpellScriptLoader
{
public:
    spell_krazzworks_blast_tape() : SpellScriptLoader("spell_krazzworks_blast_tape") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        uint64 leak = 0;
        SpellCastResult Check()
        {
            Creature* target = Krazzworks::Leak(GetCaster()->ToPlayer());
            if (!target) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            leak = target->GetGUID(); return SpellCastResult::SPELL_CAST_OK;
        }
        void Repair()
        {
            Player* player = GetCaster()->ToPlayer();
            Creature* target = ObjectAccessor::GetCreature(*GetCaster(), leak);
            if (!Krazzworks::Active(player, 28584) || !target || target->AI()->GetGUID(player->GetGUIDLow()) ||
                !target->IsPhased(player) || !target->IsWithinDistInMap(player, 8.0f) || !target->IsWithinLOSInMap(player)) return;
            target->AI()->SetGUID(player->GetGUID());
            player->KilledMonsterCredit(49451); player->UpdateVisibilityOf(target);
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); AfterCast += SpellCastFn(Script::Repair); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_krazzworks_pool_pony : public SpellScriptLoader
{
public:
    spell_krazzworks_pool_pony() : SpellScriptLoader("spell_krazzworks_pool_pony") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Valid(Player* player, Creature* target)
        {
            return Krazzworks::Active(player, 28586) && target && !target->ToTempSummon() && target->GetEntry() == 49548 && target->IsAlive() &&
                target->GetPositionZ() < 10.0f && target->IsPhased(player) && target->IsWithinDistInMap(player, 40.0f) &&
                target->IsWithinLOSInMap(player) && !target->AI()->GetGUID(player->GetGUIDLow());
        }
        SpellCastResult Check()
        {
            Unit* target = GetExplTargetUnit();
            return Valid(GetCaster()->ToPlayer(), target ? target->ToCreature() : nullptr) ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_BAD_TARGETS;
        }
        void Rescue(SpellEffIndex /*index*/)
        {
            Player* player = GetCaster()->ToPlayer(); Creature* target = GetHitCreature();
            if (!Valid(player, target)) return;
            target->AI()->SetGUID(player->GetGUID());
            if (Creature* rescued = player->SummonCreature(49548, *target, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 6000))
            {
                rescued->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                rescued->CastSpell(rescued, 92335, true);
            }
            player->KilledMonsterCredit(49548); player->UpdateVisibilityOf(target);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHitTarget += SpellEffectFn(Script::Rescue, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_krazzworks_cannon : public CreatureScript
{
public:
    npc_krazzworks_cannon() : CreatureScript("npc_krazzworks_cannon") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        Position exitPoint;
        uint64 boardingPlayer = 0;
        uint64 leaving = 0;
        uint32 exitDelay = 0;
        struct Shot { Position destination; uint64 target, player; uint32 remaining; };
        std::deque<Shot> shots;
        void RememberShot(Position const& destination, uint64 target, uint64 player)
        {
            shots.push_back({destination, target, player, 30000});
        }
        bool TakeShot(Position const& destination, Shot& result)
        {
            for (auto it = shots.begin(); it != shots.end(); ++it)
                if (it->destination.GetExactDist(&destination) < 0.1f)
                { result = *it; shots.erase(it); return true; }
            return false;
        }
        // Player control must retain this AI: the generic charm handler disables it
        // before PassengerBoarded, losing credit, shot tracking and the safe exit.
        void OnCharmed(bool /*apply*/) OVERRIDE { }
        void Reset() OVERRIDE { me->SetControlled(true, UNIT_STATE_ROOT); }
        void SetGUID(uint64 guid, int32 /*id*/ = 0) OVERRIDE
        {
            if (Player* player = ObjectAccessor::FindPlayer(guid))
                if (!player->GetVehicleBase() && me->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                {
                    boardingPlayer = guid; exitPoint.Relocate(*player);
                    leaving = 0; exitDelay = 0;
                }
        }
        void GetPassengerExitPosition(Unit* passenger, int8 /*seat*/, Position& position) OVERRIDE
        {
            if (passenger->GetGUID() == boardingPlayer) position.Relocate(exitPoint);
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            Player* player = passenger->ToPlayer(); if (!player) return;
            if (!apply)
            {
                if (player->GetGUID() == boardingPlayer) { leaving = player->GetGUID(); exitDelay = 100; }
                return;
            }
            if (!Krazzworks::Active(player, 28589) || player->GetGUID() != boardingPlayer) { player->ExitVehicle(); return; }
            // Re-send the root after movement control passes to the gunner. Rooting
            // prevents translation without disabling the vehicle's yaw or pitch.
            me->ClearUnitState(UNIT_STATE_ROOT);
            me->SetControlled(true, UNIT_STATE_ROOT);
            player->KilledMonsterCredit(49831);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            // Reconcile the objective after boarding has finished, including passengers
            // already seated when the quest is accepted or its progress is reset.
            if (Player* player = Krazzworks::Gunner(me))
                if (player->GetVehicleBase() == me && Krazzworks::Active(player, 28589) &&
                    !player->GetQuestObjectiveCounter(254974))
                    player->KilledMonsterCredit(49831);
            for (auto it = shots.begin(); it != shots.end();)
                if (it->remaining <= diff) it = shots.erase(it); else { it->remaining -= diff; ++it; }
            if (!leaving) return;
            if (exitDelay > diff) { exitDelay -= diff; return; }
            if (Player* player = ObjectAccessor::FindPlayer(leaving))
                if (player->IsInWorld() && player->IsAlive() && !player->GetVehicleBase() && me->IsWithinDistInMap(player, 15.0f))
                    player->NearTeleportTo(exitPoint.GetPositionX(), exitPoint.GetPositionY(), exitPoint.GetPositionZ(), exitPoint.GetOrientation());
            leaving = 0; boardingPlayer = 0;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_krazzworks_board_cannon : public SpellScriptLoader
{
public:
    spell_krazzworks_board_cannon() : SpellScriptLoader("spell_krazzworks_board_cannon") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer(); Unit* target = GetExplTargetUnit();
            if (!Krazzworks::Active(player, 28589) || player->GetVehicleBase() || !target || target->GetEntry() != 49680 ||
                !target->GetVehicleKit() || target->GetVehicleKit()->GetPassenger(0) || !target->IsPhased(player) ||
                !target->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !target->IsWithinLOSInMap(player)) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (player->IsFlying() || player->IsFalling()) return SpellCastResult::SPELL_FAILED_NOT_ON_GROUND;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void RememberBoardingPosition()
        {
            if (Creature* cannon = GetHitCreature())
                if (cannon->GetEntry() == 49680) cannon->AI()->SetGUID(GetCaster()->GetGUID());
        }
        void Credit(SpellEffIndex index) { PreventHitDefaultEffect(index); }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            BeforeHit += SpellHitFn(Script::RememberBoardingPosition);
            OnEffectHitTarget += SpellEffectFn(Script::Credit, EFFECT_2, SPELL_EFFECT_KILL_CREDIT);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_krazzworks_fire_stuff : public SpellScriptLoader
{
public:
    spell_krazzworks_fire_stuff() : SpellScriptLoader("spell_krazzworks_fire_stuff") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->GetEntry() == 49680; }
        Position muzzle, aim;
        float elevation = 0;
        bool haveAim = false, impactChecked = false;
        uint64 aimedTarget = 0, firingPlayer = 0;
        SpellCastResult Check()
        {
            Player* player = Krazzworks::Gunner(GetCaster());
            if (!Krazzworks::Active(player, 28589) || player->GetVehicleBase() != GetCaster())
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (GetSpellInfo()->Id == 92734)
            {
                if (!impactChecked && GetExplTargetDest())
                {
                    impactChecked = true;
                    npc_krazzworks_cannon::AI::Shot shot;
                    auto* ai = CAST_AI(npc_krazzworks_cannon::AI, GetCaster()->ToCreature()->AI());
                    if (ai && ai->TakeShot(*GetExplTargetDest(), shot))
                    {
                        firingPlayer = shot.player;
                        aimedTarget = shot.target;
                    }
                }
            }
            else if (!haveAim && GetExplTargetDest() && GetSpell()->m_targets.HasTraj())
            {
                muzzle.Relocate(*GetSpell()->m_targets.GetSrcPos());
                aim.Relocate(*GetExplTargetDest()); elevation = GetSpell()->m_targets.GetElevation(); haveAim = true;
            }
            if (firingPlayer && firingPlayer != player->GetGUID())
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void AimDestination(SpellDestination& destination)
        {
            Player* player = Krazzworks::Gunner(GetCaster());
            if (!Krazzworks::Active(player, 28589) || player->GetVehicleBase() != GetCaster()) return;
            if (GetSpellInfo()->Id == 92734)
            {
                Creature* target = ObjectAccessor::GetCreature(*GetCaster(), aimedTarget);
                if (target && target->IsAlive() && target->GetEntry() == 49683 && target->IsPhased(GetCaster()) &&
                    target->IsWithinLOSInMap(GetCaster()) && target->IsWithinDistInMap(GetCaster(), GetSpellInfo()->GetMaxRange(false)))
                    destination.Relocate(*target);
                return;
            }
            Creature* nearest = nullptr; float nearestDistance = GetSpellInfo()->GetMaxRange(false);
            if (haveAim)
            {
                SpellInfo const* impact = sSpellMgr->GetSpellInfo(92734);
                float radius = impact ? impact->Effects[EFFECT_0].CalcRadius(GetCaster()) : 0;
                std::list<Creature*> targets; GetCreatureListWithEntryInGrid(targets, GetCaster(), 49683, nearestDistance);
                for (Creature* target : targets)
                {
                    float distance = 0;
                    if (target->IsAlive() && target->IsPhased(GetCaster()) && target->IsWithinLOSInMap(GetCaster()) &&
                        Krazzworks::IsWithinShot({muzzle.GetPositionX(),muzzle.GetPositionY(),muzzle.GetPositionZ()},
                            {aim.GetPositionX(),aim.GetPositionY(),aim.GetPositionZ()}, elevation, GetSpellInfo()->GetMaxRange(false),
                            {target->GetPositionX(),target->GetPositionY(),target->GetPositionZ()}, radius, distance) && distance < nearestDistance)
                    { nearest = target; nearestDistance = distance; }
                }
            }
            if (nearest) destination.Relocate(*nearest);
            // Bind each in-flight shot separately: rapid shots cannot acquire one another's target,
            // and changing gunners cannot transfer the previous gunner's pending impact credit.
            if (auto* ai = CAST_AI(npc_krazzworks_cannon::AI, GetCaster()->ToCreature()->AI()))
                ai->RememberShot(destination._position, nearest ? nearest->GetGUID() : 0, player->GetGUID());
        }
        void Filter(std::list<WorldObject*>& targets)
        {
            targets.remove_if([this](WorldObject* target)
            {
                Creature* creature = target->ToCreature();
                return !creature || creature->GetEntry() != 49683 || !creature->IsAlive() || !creature->IsPhased(GetCaster());
            });
        }
        void FinishHit()
        {
            // Keep the native impact damage and visual. A damaging cannon hit must finish
            // the quest target even when its level or mitigation lets it survive that damage.
            // Finish through normal damage attribution; never grant duplicate credit here.
            Creature* target = GetHitCreature();
            Player* player = Krazzworks::Gunner(GetCaster());
            if (GetSpellInfo()->Id == 92734 && GetHitDamage() > 0 && target && target->GetEntry() == 49683 &&
                target->IsAlive() && target->IsPhased(GetCaster()) && Krazzworks::Active(player, 28589) &&
                player->GetVehicleBase() == GetCaster())
                GetCaster()->DealDamage(target, target->GetHealth(), nullptr, DIRECT_DAMAGE, GetSpellInfo()->GetSchoolMask(), GetSpellInfo(), false);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            AfterHit += SpellHitFn(Script::FinishHit);
            SpellInfo const* spell = sSpellMgr->GetSpellInfo(m_scriptSpellId); if (!spell) return;
            if (m_scriptSpellId == 92734)
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::AimDestination, EFFECT_0, TARGET_DEST_DEST);
            else
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::AimDestination, EFFECT_0, TARGET_DEST_TRAJ);
            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                if (spell->Effects[i].TargetB.GetTarget() == TARGET_UNIT_DEST_AREA_ENTRY)
                    OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, SpellEffIndex(i), TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_twilight_highlands_krazzworks()
{
    new npc_krazzworks_rescue_target(); new spell_krazzworks_blast_tape(); new spell_krazzworks_pool_pony();
    new npc_krazzworks_cannon(); new spell_krazzworks_board_cannon(); new spell_krazzworks_fire_stuff();
    new player_krazzworks_valve_visibility();
}
