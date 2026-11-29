/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellInfo.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "CreatureTextMgr.h"
#include "MoveSplineInit.h"

namespace Citadel
{
    bool Rescue(Player const* player)
    {
        return player && player->IsAlive() && (player->GetQuestStatus(27700) == QUEST_STATUS_INCOMPLETE ||
            player->GetQuestStatus(27701) == QUEST_STATUS_INCOMPLETE);
    }
}

class spell_citadel_elementium_axe : public SpellScriptLoader
{
public:
    spell_citadel_elementium_axe() : SpellScriptLoader("spell_citadel_elementium_axe") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!Citadel::Rescue(player) || player->GetMapId() != 0 || player->GetZoneId() != 4922 ||
                player->GetVehicleBase() || player->GetTransport() || player->IsFlying()) return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            Creature* dragon = player->FindNearestCreature(46456, 12.0f, true);
            if (!dragon || !dragon->IsPhased(player) || !dragon->IsWithinLOSInMap(player)) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_citadel_bound_lirastrasza : public CreatureScript
{
public:
    npc_citadel_bound_lirastrasza() : CreatureScript("npc_citadel_bound_lirastrasza") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        uint32 greeting = 0;
        void Reset() OVERRIDE { me->SetControlled(true, UNIT_STATE_ROOT); }
        void MoveInLineOfSight(Unit* unit) OVERRIDE
        {
            Player* player = unit ? unit->ToPlayer() : nullptr;
            if (!greeting && Citadel::Rescue(player) && me->IsPhased(player) && me->IsWithinDistInMap(player, 20.0f) && me->IsWithinLOSInMap(player))
            { sCreatureTextMgr->SendChat(me, 0, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER); greeting = 20000; }
        }
        void UpdateAI(uint32 diff) OVERRIDE { greeting = greeting > diff ? greeting - diff : 0; }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_citadel_freed_lirastrasza : public CreatureScript
{
public:
    npc_citadel_freed_lirastrasza() : CreatureScript("npc_citadel_freed_lirastrasza") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon = me->ToTempSummon();
            return summon && summon->GetSummonerGUID() == player->GetGUID();
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player) { me->DespawnOrUnsummon(1); return; }
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetCanFly(true); me->SetDisableGravity(true); me->SetAnimTier(ANIM_TIER_FLY);
            sCreatureTextMgr->SendChat(me, 0, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
            Movement::MoveSplineInit departure(me);
            departure.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
            departure.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 15.0f));
            departure.Path().push_back(G3D::Vector3(me->GetPositionX() + 25.0f, me->GetPositionY(), me->GetPositionZ() + 30.0f));
            departure.Path().push_back(G3D::Vector3(me->GetPositionX() + 65.0f, me->GetPositionY(), me->GetPositionZ() + 40.0f));
            departure.SetFly(); departure.SetSmooth(); departure.SetWalk(false); departure.SetVelocity(12.0f);
            me->DespawnOrUnsummon(departure.Launch() + 1000);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_citadel_skyterror : public CreatureScript
{
public:
    npc_citadel_skyterror() : CreatureScript("npc_citadel_skyterror") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool Downed() const { return me->GetCreatureData() && me->GetCreatureData()->phaseid == 297; }
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            if (Downed())
            {
                me->SetCanFly(false); me->SetDisableGravity(false); me->SetAnimTier(ANIM_TIER_GROUND);
                me->SetControlled(true, UNIT_STATE_ROOT); me->SetStandState(UNIT_STAND_STATE_SLEEP);
                me->SetHealth(1); me->CastSpell(me, 86540, true);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }
            else
            {
                me->SetCanFly(true); me->SetDisableGravity(true); me->SetAnimTier(ANIM_TIER_FLY);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            }
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!Downed() || !player || (player->GetQuestStatus(27702) != QUEST_STATUS_INCOMPLETE && player->GetQuestStatus(27703) != QUEST_STATUS_INCOMPLETE)) damage = 0;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_citadel_lirastrasza_patrol : public CreatureScript
{
public:
    npc_citadel_lirastrasza_patrol() : CreatureScript("npc_citadel_lirastrasza_patrol") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE); me->SetCanFly(true); me->SetDisableGravity(true); me->SetAnimTier(ANIM_TIER_FLY);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_citadel()
{
    new spell_citadel_elementium_axe();
    new npc_citadel_bound_lirastrasza();
    new npc_citadel_freed_lirastrasza();
    new npc_citadel_skyterror();
    new npc_citadel_lirastrasza_patrol();
}
