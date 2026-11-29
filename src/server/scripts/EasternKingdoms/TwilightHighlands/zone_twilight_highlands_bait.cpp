/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "SpellScript.h"
#include "SpellMgr.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"

namespace TwilightBait
{
    Position const Bloodgulch={-3697.53f,-5302.33f,35.8668f,0.0f};
    bool Active(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId()==0 && player->GetZoneId()==4922 &&
            player->GetTeam()==HORDE && player->GetQuestStatus(28043)==QUEST_STATUS_INCOMPLETE;
    }
    Player* Owner(Creature* creature)
    {
        TempSummon* summon=creature->ToTempSummon();
        return summon && IS_PLAYER_GUID(summon->GetSummonerGUID()) ? ObjectAccessor::FindPlayer(summon->GetSummonerGUID()) : nullptr;
    }
    Creature* Drake(Player const* player)
    {
        for (TempSummon* summon:player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry()==47422 && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
}

class npc_twilight_baited_drake : public CreatureScript
{
public:
    npc_twilight_baited_drake() : CreatureScript("npc_twilight_baited_drake") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;Position bait,returnPoint;
        uint32 stage=0,age=0,check=1000,breath=6000;bool finished=false;
        uint32 GetData(uint32 id) const OVERRIDE { return id==99 ? !finished : id==1 ? stage : 0; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightBait::Owner(me)==player; }
        void JustSummoned(Creature* creature) OVERRIDE
        {
            summons.Summon(creature);creature->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE|UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC);
        }
        void Cleanup(bool arrival=false)
        {
            if (finished) return;finished=true;
            if (Player* player=TwilightBait::Owner(me))
                if (player->GetVehicleBase()==me)
                {
                    player->ExitVehicle();player->SetClientControl(player,1);
                    if (player->IsInWorld() && player->IsAlive() && player->GetMapId()==0)
                    {
                        Position const& safe=arrival ? TwilightBait::Bloodgulch : returnPoint;
                        player->TeleportTo(0,safe.GetPositionX(),safe.GetPositionY(),safe.GetPositionZ(),safe.GetOrientation());
                    }
                }
            summons.DespawnAll();me->DespawnOrUnsummon(1);
        }
        void Unsummoned() OVERRIDE { Cleanup(); }
        void DoAction(int32 /*action*/) OVERRIDE { Cleanup(); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player=summoner ? summoner->ToPlayer() : nullptr;
            if (!TwilightBait::Active(player)) { Cleanup();return; }
            returnPoint.Relocate(*player);bait.Relocate(*me);bait.m_positionZ-=20.0f;
            me->setActive(true);me->SetReactState(REACT_PASSIVE);me->setFaction(14);me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,0);
            me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE|UNIT_FLAG_DISABLE_MOVE);
            me->SetCanFly(true);me->SetDisableGravity(true);me->setRegeneratingHealth(false);
            me->SummonCreature(47427,bait,TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
            me->GetMotionMaster()->MovePoint(1,bait.GetPositionX(),bait.GetPositionY(),bait.GetPositionZ(),false);
        }
        void MovementInform(uint32 type,uint32 id) OVERRIDE
        {
            if (type==POINT_MOTION_TYPE && id==1 && !stage)
            {
                stage=1;me->SetCanFly(false);me->SetDisableGravity(false);
                if (Player* player=TwilightBait::Owner(me)) AttackStart(player);
            }
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Player* player=TwilightBait::Owner(me);
            return stage==1 && target && player && target->GetCharmerOrOwnerPlayerOrPlayerItself()==player;
        }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            Player* player=TwilightBait::Owner(me);
            if (stage!=1 || !player || !attacker || attacker->GetCharmerOrOwnerPlayerOrPlayerItself()!=player) { damage=0;return; }
            uint32 floor=me->CountPctFromMaxHealth(30);
            if (damage>=me->GetHealth() || me->GetHealth()-damage<=floor)
            {
                damage=0;me->SetHealth(std::max(uint32(1),floor));stage=2;me->AttackStop();me->CombatStop(true);me->RemoveAllAuras();
                me->setFaction(35);me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC);
                me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_GOSSIP);
                me->MonsterWhisper("The weakened drake can now be ridden back to Bloodgulch.",player,true);
            }
        }
        void DoRide(Player* player)
        {
            if (stage!=2 || player!=TwilightBait::Owner(me) || !TwilightBait::Active(player) || player->GetVehicleBase() ||
                player->IsFlying() || !me->IsWithinDistInMap(player,INTERACTION_DISTANCE) || !me->IsWithinLOSInMap(player)) return;
            player->EnterVehicle(me,0);
        }
        void PassengerBoarded(Unit* passenger,int8 /*seat*/,bool apply) OVERRIDE
        {
            Player* player=passenger->ToPlayer();if (!player) return;
            if (apply)
            {
                if (stage!=2 || player!=TwilightBait::Owner(me)) { player->ExitVehicle();return; }
                stage=3;me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,0);player->SetClientControl(me,0);
                me->SetCanFly(true);me->SetDisableGravity(true);
                Movement::MoveSplineInit move(me);
                move.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),300));
                move.Path().push_back(G3D::Vector3(-4060,-5200,300));
                move.Path().push_back(G3D::Vector3(-3740,-5330,180));
                move.Path().push_back(G3D::Vector3(TwilightBait::Bloodgulch.GetPositionX(),TwilightBait::Bloodgulch.GetPositionY(),TwilightBait::Bloodgulch.GetPositionZ()+3));
                move.SetFly();move.SetSmooth();move.SetVelocity(25);move.Launch();
            }
            else if (!finished && player==TwilightBait::Owner(me))
            {
                player->SetClientControl(player,1);
                if (player->IsAlive() && player->IsInWorld() && player->GetMapId()==0)
                    player->TeleportTo(0,returnPoint.GetPositionX(),returnPoint.GetPositionY(),returnPoint.GetPositionZ(),returnPoint.GetOrientation());
                Cleanup();
            }
        }
        void EnterEvadeMode() OVERRIDE { Cleanup(); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished) return;age+=diff;Player* player=TwilightBait::Owner(me);
            if (check<=diff)
            {
                check=1000;
                if (!TwilightBait::Active(player) || age>590000 || !me->IsWithinDistInMap(player,100.0f)) { Cleanup();return; }
            }
            else check-=diff;
            if (stage==1 && UpdateVictim())
            { if (breath<=diff) { DoCastVictim(8873);breath=9000; }else breath-=diff;DoMeleeAttackIfReady(); }
            if (stage==3 && me->movespline->Finalized())
            {
                if (me->GetExactDist(&TwilightBait::Bloodgulch)<10.0f && player && player->GetVehicleBase()==me)
                { player->KilledMonsterCredit(47416);Cleanup(true); }
                else Cleanup();
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player,Creature* creature) OVERRIDE
    {
        if (creature->AI()->GetData(1)==2 && player==TwilightBait::Owner(creature))
        {
            player->PlayerTalkClass->ClearMenus();player->PlayerTalkClass->GetGossipMenu().SetMenuId(28043);
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Ride back to Bloodgulch.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID());
        }
        return true;
    }
    bool OnGossipSelect(Player* player,Creature* creature,uint32 sender,uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==28043)
        { player->CLOSE_GOSSIP_MENU();static_cast<AI*>(creature->AI())->DoRide(player); }
        return true;
    }
};

class spell_twilight_drake_bait : public SpellScriptLoader
{
public:
    spell_twilight_drake_bait() : SpellScriptLoader("spell_twilight_drake_bait") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player=GetCaster()->ToPlayer();
            if (!TwilightBait::Active(player) || player->IsInCombat() || player->IsFlying() || player->GetVehicleBase() || player->GetTransport() || TwilightBait::Drake(player)) return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (player->GetExactDist(-4379.25f,-4959.08f,117.768f)>350.0f) return SpellCastResult::SPELL_FAILED_NOT_HERE;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Summon(SpellEffIndex index)
        {
            PreventHitDefaultEffect(index);Player* player=GetCaster()->ToPlayer();if (!player) return;
            Position point;player->GetFirstCollisionPosition(point,15,0);point.m_positionZ+=20;
            player->SummonCreature(47422,point,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,600000);
        }
        void Register() OVERRIDE { OnCheckCast+=SpellCheckCastFn(Script::Check);OnEffectHit+=SpellEffectFn(Script::Summon,EFFECT_0,SPELL_EFFECT_SUMMON); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_twilight_baited_breath : public SpellScriptLoader
{
public:
    spell_twilight_baited_breath() : SpellScriptLoader("spell_twilight_baited_breath") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->ToCreature() && TwilightBait::Owner(GetCaster()->ToCreature()); }
        void Filter(std::list<WorldObject*>& targets)
        {
            Player* player=TwilightBait::Owner(GetCaster()->ToCreature());
            targets.remove_if([player](WorldObject* object) { return !object->ToUnit() || object->ToUnit()->GetCharmerOrOwnerPlayerOrPlayerItself()!=player; });
        }
        void Register() OVERRIDE
        {
            SpellInfo const* spell=sSpellMgr->GetSpellInfo(m_scriptSpellId);if (!spell) return;
            for (uint8 i=0;i<MAX_SPELL_EFFECTS;++i)
                for (Targets target:{TARGET_UNIT_CONE_ENEMY_24,TARGET_UNIT_CONE_ENEMY_54,TARGET_UNIT_SRC_AREA_ENEMY,TARGET_UNIT_DEST_AREA_ENEMY})
                    if (spell->Effects[i].TargetA.GetTarget()==target || spell->Effects[i].TargetB.GetTarget()==target)
                        OnObjectAreaTargetSelect+=SpellObjectAreaTargetSelectFn(Script::Filter,SpellEffIndex(i),target);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_twilight_bait_cleanup : public PlayerScript
{
public:
    player_twilight_bait_cleanup() : PlayerScript("player_twilight_bait_cleanup") { }
    void OnLogout(Player* player) OVERRIDE { if (Creature* drake=TwilightBait::Drake(player)) drake->AI()->DoAction(0); }
};

class npc_twilight_drake_bait_prop : public CreatureScript
{
public:
    npc_twilight_drake_bait_prop() : CreatureScript("npc_twilight_drake_bait_prop") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon=me->ToTempSummon();if (!summon || GUID_ENPART(summon->GetSummonerGUID())!=47422) return true;
            Creature* drake=ObjectAccessor::GetCreature(*me,summon->GetSummonerGUID());return drake && TwilightBait::Owner(drake)==player;
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_bait()
{
    new npc_twilight_baited_drake();new spell_twilight_drake_bait();new spell_twilight_baited_breath();new player_twilight_bait_cleanup();
    new npc_twilight_drake_bait_prop();
}
