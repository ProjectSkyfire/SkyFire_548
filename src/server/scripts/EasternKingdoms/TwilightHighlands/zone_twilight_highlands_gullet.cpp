/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CombatAI.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "SpellScript.h"

namespace Gullet
{
    bool Active(Player const* player,uint32 quest)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId()==0 &&
            player->GetTeam()==HORDE && player->GetZoneId()==4922 && player->GetQuestStatus(quest)==QUEST_STATUS_INCOMPLETE;
    }
    Creature* Root(Creature* actor)
    {
        TempSummon* summon=actor->ToTempSummon();if (!summon) return nullptr;
        if (actor->GetEntry()==47671 && IS_PLAYER_GUID(summon->GetSummonerGUID())) return actor;
        return GUID_ENPART(summon->GetSummonerGUID())==47671 ? ObjectAccessor::GetCreature(*actor,summon->GetSummonerGUID()) : nullptr;
    }
    Player* Owner(Creature* actor)
    {
        Creature* root=Root(actor);return root ? ObjectAccessor::FindPlayer(root->ToTempSummon()->GetSummonerGUID()) : nullptr;
    }
    Creature* Root(Player const* player)
    {
        for (TempSummon* summon:player->GetSummons()) if (summon->IsInWorld() && summon->GetEntry()==47671 && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
    bool Belongs(Unit const* target,Player* player)
    {
        return target && player && (target==player || target->GetCharmerOrOwnerPlayerOrPlayerItself()==player);
    }
}

class npc_gullet_zaela : public CreatureScript
{
public:
    npc_gullet_zaela() : CreatureScript("npc_gullet_zaela") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature), summons(me) { }
        SummonList summons;uint64 boss=0;uint32 check=1000,chain=2000,age=0;bool personal=false,finished=false;
        uint32 GetData(uint32 id) const OVERRIDE { return id==99 && personal && !finished; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return personal ? Gullet::Owner(me)==player : !Gullet::Root(player); }
        void JustSummoned(Creature* summon) OVERRIDE { if (personal) summons.Summon(summon); }
        void Cleanup()
        {
            if (!personal || finished) return;finished=true;summons.DespawnAll();me->DespawnOrUnsummon(1);
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (action==1)
                if (Player* player=Gullet::Owner(me))
                    if (Gullet::Active(player,28133) && me->IsWithinDistInMap(player,100.0f)) player->KilledMonsterCredit(47669);
            Cleanup();
        }
        void Unsummoned() OVERRIDE { Cleanup(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (!summoner || !Gullet::Active(summoner->ToPlayer(),28133)) return;
            personal=true;me->setActive(true);me->setFaction(35);me->SetReactState(REACT_PASSIVE);me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,0);
            me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC);me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
            if (Creature* dragon=me->SummonCreature(47669,-3473.09f,-4418.13f,228.951f,1.5f,TempSummonType::TEMPSUMMON_MANUAL_DESPAWN)) boss=dragon->GetGUID();else Cleanup();
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE { return personal ? target && target->GetGUID()==boss : CombatAI::CanAIAttack(target); }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            if (!personal) return;
            if (!attacker || attacker->GetGUID()!=boss) damage=0;
            // Zaela anchors the staged encounter; the player dying or leaving resets it.
            else if (damage>=me->GetHealth()) damage=me->GetHealth()-1;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!personal) { CombatAI::UpdateAI(diff);return; }if (finished) return;age+=diff;
            if (check<=diff)
            {
                check=1000;Player* player=Gullet::Owner(me);
                if (!Gullet::Active(player,28133) || age>300000 || !me->IsWithinDistInMap(player,100.0f)) { Cleanup();return; }
            }
            else check-=diff;
            Creature* dragon=ObjectAccessor::GetCreature(*me,boss);if (!dragon || !dragon->IsAlive()) return;
            if (dragon->AI()->GetData(1))
            {
                if (!me->GetVictim()) AttackStart(dragon);
                if (chain<=diff) { me->CastSpell(dragon,88780,true);chain=15000; }else chain-=diff;
                DoMeleeAttackIfReady();
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player,Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();player->PrepareQuestMenu(creature->GetGUID());player->PlayerTalkClass->GetGossipMenu().SetMenuId(28133);
        if (!Gullet::Root(creature) && Gullet::Active(player,28133)) player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I am ready to face Torth.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID());return true;
    }
    bool OnGossipSelect(Player* player,Creature* creature,uint32 sender,uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==28133 &&
            Gullet::Active(player,28133) && !Gullet::Root(player) && !Gullet::Root(creature) && !player->IsInCombat() && !player->IsFlying() &&
            !player->GetVehicleBase() && creature->IsPhased(player) && creature->IsWithinLOSInMap(player) && creature->IsWithinDistInMap(player,INTERACTION_DISTANCE))
        { player->CLOSE_GOSSIP_MENU();player->SummonCreature(47671,*creature,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,305000); }
        return true;
    }
};

class npc_gullet_torth : public CreatureScript
{
public:
    npc_gullet_torth() : CreatureScript("npc_gullet_torth") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool landed=false;uint32 breath=8000;
        uint32 GetData(uint32 /*id*/) const OVERRIDE { return landed; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !Gullet::Root(me) || Gullet::Owner(me)==player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            if (!Gullet::Root(me)) return;
            me->setActive(true);me->setFaction(14);me->SetReactState(REACT_PASSIVE);me->SetCanFly(true);me->SetDisableGravity(true);
            me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
            me->GetMotionMaster()->MovePoint(1,-3477.8667f,-4387.2002f,201.8647f,false);
        }
        void MovementInform(uint32 type,uint32 id) OVERRIDE
        {
            if (type!=POINT_MOTION_TYPE || id!=1 || !Gullet::Root(me)) return;
            landed=true;me->SetCanFly(false);me->SetDisableGravity(false);AttackStart(Gullet::Root(me));
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return !Gullet::Root(me) ? CombatAI::CanAIAttack(target) : target && landed && (target==Gullet::Root(me) || Gullet::Belongs(target,Gullet::Owner(me)));
        }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            if (Gullet::Root(me) && (!landed || (attacker!=Gullet::Root(me) && !Gullet::Belongs(attacker,Gullet::Owner(me))))) damage=0;
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { if (Creature* root=Gullet::Root(me)) root->AI()->DoAction(1); }
        void EnterEvadeMode() OVERRIDE { if (Creature* root=Gullet::Root(me)) root->AI()->DoAction(0);else CombatAI::EnterEvadeMode(); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!Gullet::Root(me)) { CombatAI::UpdateAI(diff);return; }if (!landed || !UpdateVictim()) return;
            if (breath<=diff) { DoCastVictim(37638);breath=10000; }else breath-=diff;DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_gullet_uchek : public CreatureScript
{
public:
    npc_gullet_uchek() : CreatureScript("npc_gullet_uchek") { }
    bool OnGossipHello(Player* player,Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();player->PlayerTalkClass->GetGossipMenu().SetMenuId(28170);
        if (Gullet::Active(player,28170)) player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,player->HasAura(88981)?"Bring me back to the waking world.":"I am ready to enter the spirit realm.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID());return true;
    }
    bool OnGossipSelect(Player* player,Creature* creature,uint32 sender,uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==28170 &&
            Gullet::Active(player,28170) && !player->IsInCombat() && creature->IsWithinDistInMap(player,INTERACTION_DISTANCE) && creature->IsWithinLOSInMap(player) && creature->IsPhased(player))
        { player->CLOSE_GOSSIP_MENU();if (player->HasAura(88981)) player->RemoveAurasDueToSpell(88981);else creature->CastSpell(player,88981,true); }
        return true;
    }
};

class npc_gullet_spirit : public CreatureScript
{
public:
    npc_gullet_spirit() : CreatureScript("npc_gullet_spirit") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        { return target && target->ToPlayer() && Gullet::Active(target->ToPlayer(),28170) && target->HasAura(88981); }
        void DamageTaken(Unit* /*attacker*/,uint32& damage) OVERRIDE { damage=0; }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_gullet_shrine : public CreatureScript
{
public:
    npc_gullet_shrine() : CreatureScript("npc_gullet_shrine") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            Player* player=who->ToPlayer();
            if (Gullet::Active(player,28170) && player->HasAura(88981) && me->IsPhased(player) && me->IsWithinDistInMap(player,5.0f) && me->IsWithinLOSInMap(player))
            { player->KilledMonsterCredit(me->GetEntry());if (player->GetQuestStatus(28170)==QUEST_STATUS_COMPLETE) player->RemoveAurasDueToSpell(88981); }
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_gullet_purifying_light : public SpellScriptLoader
{
public:
    spell_gullet_purifying_light() : SpellScriptLoader("spell_gullet_purifying_light") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        { return Gullet::Active(GetCaster()->ToPlayer(),28170) && GetCaster()->HasAura(88981) ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW; }
        void Filter(std::list<WorldObject*>& targets)
        {
            targets.remove_if([this](WorldObject* target)
            { return !target->ToCreature() || (target->GetEntry()!=47823 && target->GetEntry()!=47824) || !target->IsPhased(GetCaster()); });
        }
        void Purify(SpellEffIndex /*index*/)
        {
            if (Creature* spirit=GetHitCreature())
                if ((spirit->GetEntry()==47823 || spirit->GetEntry()==47824) && Gullet::Active(GetCaster()->ToPlayer(),28170) && GetCaster()->HasAura(88981)) GetCaster()->Kill(spirit);
        }
        void Register() OVERRIDE
        {
            OnCheckCast+=SpellCheckCastFn(Script::Check);
            OnObjectAreaTargetSelect+=SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_SRC_AREA_ENTRY);
            OnEffectHitTarget+=SpellEffectFn(Script::Purify,EFFECT_0,SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_gullet_cleanup : public PlayerScript
{
public:
    player_gullet_cleanup() : PlayerScript("player_gullet_cleanup") { }
    void OnUpdate(Player* player,uint32 /*diff*/) OVERRIDE
    { if (player->HasAura(88981) && (!Gullet::Active(player,28170) || player->GetAreaId()!=5139)) player->RemoveAurasDueToSpell(88981); }
    void OnLogout(Player* player) OVERRIDE
    { player->RemoveAurasDueToSpell(88981);if (Creature* root=Gullet::Root(player)) root->AI()->DoAction(0); }
};

class spell_gullet_torth_breath : public SpellScriptLoader
{
public:
    spell_gullet_torth_breath() : SpellScriptLoader("spell_gullet_torth_breath") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->ToCreature() && Gullet::Root(GetCaster()->ToCreature()); }
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* actor=GetCaster()->ToCreature();
            targets.remove_if([actor](WorldObject* target)
            { return target!=Gullet::Root(actor) && !Gullet::Belongs(target->ToUnit(),Gullet::Owner(actor)); });
        }
        void Register() OVERRIDE { OnObjectAreaTargetSelect+=SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_CONE_ENEMY_24); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_twilight_highlands_gullet()
{
    new npc_gullet_zaela();new npc_gullet_torth();new npc_gullet_uchek();new npc_gullet_spirit();new npc_gullet_shrine();
    new spell_gullet_purifying_light();new player_gullet_cleanup();
    new spell_gullet_torth_breath();
}
