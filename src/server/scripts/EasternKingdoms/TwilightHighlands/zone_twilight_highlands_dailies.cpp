/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CombatAI.h"
#include "Player.h"
#include "GameObject.h"
#include "ObjectAccessor.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include <map>

namespace TwilightDailies
{
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId() == 0 &&
            player->GetZoneId() == 4922 && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }
    bool Hook(Player const* player)
    {
        return player && player->GetTeam() == HORDE && (Active(player, 27929) || Active(player, 28874));
    }
    Creature* Gryphon(Unit* target)
    {
        if (!target) return nullptr;
        if (target->GetEntry() == 46321) target = target->GetVehicleBase();
        return target && target->GetEntry() == 47186 ? target->ToCreature() : nullptr;
    }
}

// Both daily encounters retain their normal world AI; only the summoned reinforcements are personal.
void SummonTwilightDailySupport(Creature* boss, Unit* attacker)
{
    Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    uint32 quest = boss->GetEntry() == 46493 ? 28863 : 28875;
    if (!TwilightDailies::Active(player, quest) || player->GetTeam() != (quest == 28863 ? ALLIANCE : HORDE)) return;
    for (uint32 i = 0; i < 2; ++i)
    {
        Position position; player->GetFirstCollisionPosition(position, 3.0f, i ? 1.5f : -1.5f);
        if (Creature* helper = boss->SummonCreature(quest == 28863 ? 46320 : 46310, position, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000))
        {
            helper->SetOwnerGUID(player->GetGUID()); helper->setFaction(player->getFaction());
            helper->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            helper->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            helper->SetReactState(REACT_PASSIVE); helper->AI()->AttackStart(boss);
        }
    }
}

class npc_twilight_daily_combat : public CreatureScript
{
public:
    npc_twilight_daily_combat() : CreatureScript("npc_twilight_daily_combat") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool Reinforcement() const
        {
            TempSummon* summon = me->ToTempSummon();
            return summon && (GUID_ENPART(summon->GetSummonerGUID()) == 46493 || GUID_ENPART(summon->GetSummonerGUID()) == 46885);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !Reinforcement() || me->GetOwnerGUID() == player->GetGUID(); }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return Reinforcement() ? target->GetGUID() == me->ToTempSummon()->GetSummonerGUID() : CombatAI::CanAIAttack(target);
        }
        void EnterCombat(Unit* who) OVERRIDE
        {
            CombatAI::EnterCombat(who);
            if (me->GetEntry() == 46493 && !me->ToTempSummon()) SummonTwilightDailySupport(me, who);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (Reinforcement())
            {
                Player* player = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
                Creature* boss = ObjectAccessor::GetCreature(*me, me->ToTempSummon()->GetSummonerGUID());
                if (!boss || !boss->IsAlive() || !boss->IsInCombat() ||
                    !TwilightDailies::Active(player, boss->GetEntry() == 46493 ? 28863 : 28875) || !me->IsWithinDistInMap(player, 100.0f))
                { me->DespawnOrUnsummon(); return; }
            }
            CombatAI::UpdateAI(diff);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_hook_target : public CreatureScript
{
public:
    npc_twilight_hook_target() : CreatureScript("npc_twilight_hook_target") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        std::map<uint32, uint32> hooked;
        bool Personal() const { return me->ToTempSummon() && IS_PLAYER_GUID(me->ToTempSummon()->GetSummonerGUID()); }
        uint64 GetGUID(int32 id = 0) const OVERRIDE { return hooked.count(uint32(id)) != 0; }
        void SetGUID(uint64 guid, int32 /*id*/ = 0) OVERRIDE { hooked[GUID_LOPART(guid)] = 90000; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (Unit* vehicle = me->GetVehicleBase())
                if (vehicle->GetEntry() == 47186) return !vehicle->ToCreature()->AI()->GetGUID(player->GetGUIDLow());
            return Personal() ? me->ToTempSummon()->GetSummonerGUID() == player->GetGUID() : !hooked.count(player->GetGUIDLow());
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!Personal()) return;
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!player || player->GetGUID() != me->ToTempSummon()->GetSummonerGUID()) damage = 0;
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return Personal() ? target->GetGUID() == me->ToTempSummon()->GetSummonerGUID() : !me->GetVehicleBase() && CombatAI::CanAIAttack(target);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            for (auto it = hooked.begin(); it != hooked.end();)
                if (it->second <= diff) it = hooked.erase(it); else { it->second -= diff; ++it; }
            if (Personal())
            {
                Player* player = ObjectAccessor::GetPlayer(*me, me->ToTempSummon()->GetSummonerGUID());
                if (!TwilightDailies::Hook(player) || !me->IsWithinDistInMap(player, 100.0f)) { me->DespawnOrUnsummon(); return; }
            }
            if (me->GetEntry() != 47186 && !me->GetVehicleBase()) CombatAI::UpdateAI(diff);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_twilight_fleshhook : public SpellScriptLoader
{
public:
    spell_twilight_fleshhook() : SpellScriptLoader("spell_twilight_fleshhook") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Valid(Player* player, Creature* bird)
        {
            return TwilightDailies::Hook(player) && !player->IsFlying() && !player->IsFalling() && !player->GetVehicleBase() && !player->GetTransport() &&
                bird && bird->IsAlive() && bird->GetVehicleKit() && bird->GetVehicleKit()->GetPassenger(0) &&
                bird->IsPhased(player) && bird->IsWithinDistInMap(player, 40.0f) && bird->IsWithinLOSInMap(player) && !bird->AI()->GetGUID(player->GetGUIDLow());
        }
        SpellCastResult Check()
        {
            return Valid(GetCaster()->ToPlayer(), TwilightDailies::Gryphon(GetExplTargetUnit())) ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_BAD_TARGETS;
        }
        void Pull(SpellEffIndex /*effect*/)
        {
            Player* player = GetCaster()->ToPlayer(); Creature* bird = TwilightDailies::Gryphon(GetHitUnit());
            if (!Valid(player, bird)) return;
            Position position; player->GetFirstCollisionPosition(position, 2.0f, 0.0f);
            if (Creature* rider = player->SummonCreature(46321, position, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000))
            {
                rider->setFaction(14); rider->SetReactState(REACT_AGGRESSIVE);
                rider->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                rider->AI()->AttackStart(player); bird->AI()->SetGUID(player->GetGUID()); player->UpdateVisibilityOf(bird);
                if (Unit* passenger = bird->GetVehicleKit()->GetPassenger(0)) player->UpdateVisibilityOf(passenger);
            }
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHitTarget += SpellEffectFn(Script::Pull, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class go_twilight_thundermar_keg : public GameObjectScript
{
public:
    go_twilight_thundermar_keg() : GameObjectScript("go_twilight_thundermar_keg") { }
    bool OnGossipHello(Player* player, GameObject* go) OVERRIDE
    {
        if (!player->IsAlive() || !go->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !go->IsWithinLOSInMap(player) ||
            !go->IsPhased(player) || go->getLootState() != LootState::GO_READY) return true;
        if (player->GetTeam() == ALLIANCE && (TwilightDailies::Active(player, 27752) || TwilightDailies::Active(player, 28861)))
        {
            if (player->GetItemCount(62330) >= 10 || !player->AddItem(62330, 1)) return true;
            player->CastSpell(player, 86855, true);
        }
        else if (player->GetTeam() == HORDE && (TwilightDailies::Active(player, 27747) || TwilightDailies::Active(player, 28872)))
        {
            player->KilledMonsterCredit(46551); player->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
        }
        else return true;
        go->SetLootState(LootState::GO_JUST_DEACTIVATED); return true;
    }
};

class spell_twilight_ale : public SpellScriptLoader
{
public:
    spell_twilight_ale() : SpellScriptLoader("spell_twilight_ale") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Prevent(SpellEffIndex effect) { PreventHitDefaultEffect(effect); }
        void Register() OVERRIDE
        {
            // The keg grants the item once. Keep Frothing Rage, without the obsolete trigger or area-wide object activation.
            OnEffectHitTarget += SpellEffectFn(Script::Prevent, EFFECT_0, SPELL_EFFECT_CREATE_ITEM);
            OnEffectHitTarget += SpellEffectFn(Script::Prevent, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_twilight_frothing_rage : public SpellScriptLoader
{
public:
    spell_twilight_frothing_rage() : SpellScriptLoader("spell_twilight_frothing_rage") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Prevent(SpellEffIndex effect) { PreventHitDefaultEffect(effect); }
        void Register() OVERRIDE { OnEffectHitTarget += SpellEffectFn(Script::Prevent, EFFECT_0, SPELL_EFFECT_ACTIVATE_OBJECT); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_twilight_highlands_dailies()
{
    new npc_twilight_daily_combat(); new npc_twilight_hook_target(); new spell_twilight_fleshhook();
    new go_twilight_thundermar_keg(); new spell_twilight_ale(); new spell_twilight_frothing_rage();
}
