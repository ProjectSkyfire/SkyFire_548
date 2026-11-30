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
        uint64 leaving = 0;
        uint32 exitDelay = 0;
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            Player* player = passenger->ToPlayer(); if (!player) return;
            if (!apply) { leaving = player->GetGUID(); exitDelay = 100; return; }
            exitPoint.Relocate(*player);
            if (!Krazzworks::Active(player, 28589)) { player->ExitVehicle(); return; }
            player->KilledMonsterCredit(49831);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!leaving) return;
            if (exitDelay > diff) { exitDelay -= diff; return; }
            if (Player* player = ObjectAccessor::FindPlayer(leaving))
                if (player->IsInWorld() && player->IsAlive() && !player->GetVehicleBase() && me->IsWithinDistInMap(player, 15.0f))
                    player->NearTeleportTo(exitPoint.GetPositionX(), exitPoint.GetPositionY(), exitPoint.GetPositionZ(), exitPoint.GetOrientation());
            leaving = 0;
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
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Credit(SpellEffIndex index) { PreventHitDefaultEffect(index); }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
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
        SpellCastResult Check()
        {
            Player* player = Krazzworks::Gunner(GetCaster());
            return GetCaster()->GetEntry() == 49680 && Krazzworks::Active(player, 28589) && player->GetVehicleBase() == GetCaster() ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }
        void Filter(std::list<WorldObject*>& targets)
        {
            targets.remove_if([](WorldObject* target) { return !target->ToCreature() || target->GetEntry() != 49683; });
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            SpellInfo const* spell = sSpellMgr->GetSpellInfo(m_scriptSpellId); if (!spell) return;
            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                if (spell->Effects[i].TargetB.GetTarget() == TARGET_UNIT_DEST_AREA_ENEMY)
                    OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, SpellEffIndex(i), TARGET_UNIT_DEST_AREA_ENEMY);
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
