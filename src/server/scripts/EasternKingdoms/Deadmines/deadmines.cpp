/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "InstanceScript.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "deadmines.h"
#include "deadmines_teleporter_rules.h"
#include "WorldSession.h"

#define GOSSIP_SENDER_DEADMINES_PORT 36

Position const deadmines_locs[] =
{
    { -64.1528f, -385.99f, 53.192f, 1.85005f },
    { -305.321f, -491.292f, 49.232f, 0.488691f },
    { -201.096f, -606.05f, 19.3022f, 2.74016f },
    { -129.915f, -788.898f, 17.3409f, 0.366518f },
};

// Prototype Reaper 49208
struct npc_deadmines_prototype_reaper : public ScriptedAI
{
    npc_deadmines_prototype_reaper(Creature* creature) : ScriptedAI(creature) { }

    void OnCharmed(bool /*apply*/) OVERRIDE { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
    {
        if (me->HealthBelowPctDamaged(90, damage) && me->GetMap()->GetWorldState(WORLDSTATE_PROTOTYPE_PRODIGY))
            me->GetMap()->SetWorldState(WORLDSTATE_PROTOTYPE_PRODIGY, 0);
    }

    void UpdateAI(uint32 /*diff*/) OVERRIDE { }
};

class go_defias_cannon : public GameObjectScript
{
    public:
        go_defias_cannon() : GameObjectScript("go_defias_cannon") { }

        bool OnGossipHello(Player* /*player*/, GameObject* go) OVERRIDE
        {
            InstanceScript* instance = go->GetInstanceScript();
            if (!instance)
                return false;

            instance->SetData(DATA_CANNON_EVENT, CANNON_BLAST_INITIATED);
            return false;
        }
};

class go_deadmines_teleport : public GameObjectScript
{
    public:
        go_deadmines_teleport() : GameObjectScript("go_deadmines_teleport") { }

        static uint8 CompletedDestinations(InstanceScript* instance)
        {
            uint8 completed = 0;
            uint32 const bosses[] = { DATA_GLUBTOK, DATA_HELIX, DATA_FOEREAPER, DATA_ADMIRAL };
            for (uint8 action = 1; action < 4; ++action)
                if (instance->GetBossState(bosses[action]) == DONE)
                    completed |= 1u << action;
            return completed;
        }

        bool OnGossipHello(Player* player, GameObject* go) OVERRIDE
        {
            if (player->IsInCombat())
            {
                player->GetSession()->SendNotification("You cannot use the teleporter while in combat.");
                return true;
            }
            if (InstanceScript* instance = go->GetInstanceScript())
            {
                char const* const labels[] = { "Teleport to entrance.", "Teleport to The Mast Room.",
                    "Teleport to The Foundry.", "Teleport to Ironclad Cove." };
                uint8 completed = CompletedDestinations(instance);
                for (uint32 action = 0; action < 4; ++action)
                    if (DeadminesTeleporter::Allowed(action, completed, false))
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, labels[action], GOSSIP_SENDER_DEADMINES_PORT, action);
                player->SEND_GOSSIP_MENU(player->GetGossipTextId(go), go->GetGUID());
            }
            return true;
        }

        bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action) OVERRIDE
        {
            player->PlayerTalkClass->ClearMenus();
            player->CLOSE_GOSSIP_MENU();
            if (player->IsInCombat())
            {
                player->GetSession()->SendNotification("You cannot use the teleporter while in combat.");
                return true;
            }
            InstanceScript* instance = go->GetInstanceScript();
            if (sender != GOSSIP_SENDER_DEADMINES_PORT || !instance ||
                !DeadminesTeleporter::Allowed(action, CompletedDestinations(instance), false))
                return true;
            Position const& loc = deadmines_locs[action];
            player->NearTeleportTo(loc.GetPositionX(), loc.GetPositionY(), loc.GetPositionZ(), loc.GetOrientation(), false);
            return true;
        }
};

// Off-line 88348
class spell_deadmines_off_line : public SpellScriptLoader
{
    public:
        spell_deadmines_off_line() : SpellScriptLoader("spell_deadmines_off_line") { }

        class spell_deadmines_off_line_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_deadmines_off_line_AuraScript);

            void OnAuraEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* m_caster = GetOwner()->ToCreature())
                    m_caster->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_NON_ATTACKABLE);
            }

            void OnAuraEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* m_caster = GetOwner()->ToCreature())
                    m_caster->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_NON_ATTACKABLE);
            }

            void Register() OVERRIDE
            {
                OnEffectApply += AuraEffectApplyFn(spell_deadmines_off_line_AuraScript::OnAuraEffectApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(spell_deadmines_off_line_AuraScript::OnAuraEffectRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const OVERRIDE
        {
            return new spell_deadmines_off_line_AuraScript();
        }
};


// The lever must not bypass the cannon that opens the Iron Clad Door.
class go_door_lever_dm : public GameObjectScript
{
public:
    go_door_lever_dm() : GameObjectScript("go_door_lever_dm") { }
    bool OnGossipHello(Player*, GameObject* go) OVERRIDE
    {
        InstanceScript* instance = go->GetInstanceScript();
        return !instance || instance->GetData(DATA_CANNON_EVENT) == CANNON_NOT_USED;
    }
};

// Bloodbath's aura is on the enforcer, but its periodic strike belongs on the
// current victim. The default periodic trigger would try to strike itself.
class spell_deadmines_bloodbath : public SpellScriptLoader
{
public:
    spell_deadmines_bloodbath() : SpellScriptLoader("spell_deadmines_bloodbath") { }
    class Aura : public AuraScript
    {
        PrepareAuraScript(Aura);
        void Tick(AuraEffect const*)
        {
            PreventDefaultAction();
            if (Unit* caster = GetCaster())
                if (Unit* victim = caster->GetVictim())
                    caster->CastSpell(victim, GetSpellInfo()->Effects[EFFECT_1].TriggerSpell, true);
        }
        void Register() OVERRIDE
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(Aura::Tick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new Aura(); }
};


void AddSC_deadmines()
{
    new creature_script<npc_deadmines_prototype_reaper>("npc_deadmines_prototype_reaper");
    new go_defias_cannon();
    new go_door_lever_dm();
    new spell_deadmines_bloodbath();
    new go_deadmines_teleport();
    new spell_deadmines_off_line();
}
