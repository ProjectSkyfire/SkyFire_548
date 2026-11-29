/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CombatAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "SpellScript.h"
#include "GameObject.h"
#include "CreatureTextMgr.h"
#include "SpellAuraEffects.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"

namespace Obsidian
{
    Position const Lair = {-5351.42f,-4804.44f,37.92f,0.0f};
    Position const Tree = {-4894.5f,-5804.0f,20.0f,0.0f};
    // Ground route reconstructed against the navigation mesh, including the cave entrance.
    Position const HatchlingRoute[] = {
        {-5105.1899f,-5644.4102f,28.8476f,0.0f},
        {-5104.2671f,-5640.5332f,29.1649f,0.0f},
        {-5109.3335f,-5556.7998f,32.8982f,0.0f},
        {-5109.6001f,-5554.3999f,33.6982f,0.0f},
        {-5110.6670f,-5551.7334f,33.1649f,0.0f},
        {-5116.0000f,-5541.0664f,33.6982f,0.0f},
        {-5120.0000f,-5525.3330f,32.6315f,0.0f},
        {-5134.6670f,-5444.5332f,27.5649f,0.0f},
        {-5136.8003f,-5418.6665f,24.6315f,0.0f},
        {-5136.0000f,-5416.2666f,24.6315f,0.0f},
        {-5134.4004f,-5413.6001f,24.3649f,0.0f},
        {-5099.7334f,-5366.9331f,22.4982f,0.0f},
        {-5098.6670f,-5354.6665f,23.5649f,0.0f},
        {-5090.9336f,-5340.2666f,25.1649f,0.0f},
        {-5088.8003f,-5333.3335f,27.2982f,0.0f},
        {-5087.4668f,-5329.3335f,26.7897f,0.0f},
        {-5086.9336f,-5326.9336f,27.0564f,0.0f},
        {-5086.6670f,-5325.8667f,27.8564f,0.0f},
        {-5084.8003f,-5320.8003f,27.8564f,0.0f},
        {-5084.5337f,-5312.5337f,27.8564f,0.0f},
        {-5081.0669f,-5308.2666f,27.5897f,0.0f},
        {-5081.3335f,-5305.0669f,29.1897f,0.0f},
        {-5080.8003f,-5302.4004f,29.7230f,0.0f},
        {-5080.2671f,-5301.6001f,29.1897f,0.0f},
        {-5079.2002f,-5293.6001f,30.5230f,0.0f},
        {-5078.1338f,-5272.5337f,32.9230f,0.0f},
        {-5078.1338f,-5269.3335f,33.1897f,0.0f},
        {-5078.4004f,-5265.3335f,33.7230f,0.0f},
        {-5078.6670f,-5262.4004f,33.9897f,0.0f},
        {-5085.0669f,-5230.9336f,36.3897f,0.0f},
        {-5086.9336f,-5226.6670f,37.7230f,0.0f},
        {-5092.0000f,-5217.8667f,38.7897f,0.0f},
        {-5095.2002f,-5215.4668f,38.7897f,0.0f},
        {-5098.6670f,-5205.3335f,39.8564f,0.0f},
        {-5097.0669f,-5187.4668f,44.6564f,0.0f},
        {-5095.2002f,-5180.8003f,44.3897f,0.0f},
        {-5090.9336f,-5168.5337f,47.3230f,0.0f},
        {-5090.4004f,-5155.2002f,48.1230f,0.0f},
        {-5090.4004f,-5153.6001f,47.8564f,0.0f},
        {-5091.4668f,-5147.2002f,47.8564f,0.0f},
        {-5097.8667f,-5127.7334f,51.8564f,0.0f},
        {-5120.0000f,-5098.6670f,56.9230f,0.0f},
        {-5162.6670f,-5056.0000f,70.2564f,0.0f},
        {-5204.2671f,-5027.7334f,74.2564f,0.0f},
        {-5205.3335f,-5013.3335f,75.8564f,0.0f},
        {-5269.3335f,-4947.7334f,76.9230f,0.0f},
        {-5269.3335f,-4928.0005f,69.4564f,0.0f},
        {-5267.7334f,-4926.4004f,68.6564f,0.0f},
        {-5256.8003f,-4918.9336f,65.7230f,0.0f},
        {-5252.5337f,-4913.8672f,64.3897f,0.0f},
        {-5248.2671f,-4906.6670f,62.7897f,0.0f},
        {-5248.2671f,-4902.6670f,61.4564f,0.0f},
        {-5262.4004f,-4802.4004f,53.9897f,0.0f},
        {-5263.7334f,-4802.1338f,52.6564f,0.0f},
        {-5304.8003f,-4806.6670f,38.5230f,0.0f},
        {-5306.4004f,-4806.6670f,38.7897f,0.0f},
        {-5351.4199f,-4804.4399f,37.8665f,0.0f},
    };
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId()==0 &&
            player->GetZoneId()==4922 && player->GetQuestStatus(quest)==QUEST_STATUS_INCOMPLETE;
    }
    Creature* Root(Creature* actor)
    {
        TempSummon* summon=actor->ToTempSummon(); if (!summon) return nullptr;
        if (actor->GetEntry()==47905 && IS_PLAYER_GUID(summon->GetSummonerGUID())) return actor;
        return GUID_ENPART(summon->GetSummonerGUID())==47905 ? ObjectAccessor::GetCreature(*actor,summon->GetSummonerGUID()) : nullptr;
    }
    Player* Owner(Creature* actor)
    {
        Creature* root=Root(actor); return root ? ObjectAccessor::FindPlayer(root->ToTempSummon()->GetSummonerGUID()) : nullptr;
    }
    Creature* Root(Player const* player)
    {
        for (TempSummon* summon:player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry()==47905 && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
    bool Belongs(Unit* target, Player* player)
    {
        return target && player && (target==player || target->GetCharmerOrOwnerPlayerOrPlayerItself()==player);
    }
    void Say(Creature* actor,uint8 group)
    {
        if (Player* player=Owner(actor)) sCreatureTextMgr->SendChat(actor,group,player,ChatMsg::CHAT_MSG_MONSTER_WHISPER);
    }
    bool Start(Player* player, Creature* giver)
    {
        if (!Active(player,28247) || Root(player) || player->IsInCombat() || player->IsFlying() ||
            player->GetVehicleBase() || !giver->IsWithinDistInMap(player,INTERACTION_DISTANCE) ||
            giver->GetExactDist(&Lair)>40.0f || !giver->IsPhased(player) || !giver->IsWithinLOSInMap(player)) return false;
        return player->SummonCreature(47905,*giver,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,600000)!=nullptr;
    }
}

class npc_obsidian_battle : public CreatureScript
{
public:
    npc_obsidian_battle() : CreatureScript("npc_obsidian_battle") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature), summons(me) { }
        SummonList summons;
        uint64 boss=0; uint32 age=0, check=1000; bool personal=false, finished=false;
        uint32 GetData(uint32 id) const OVERRIDE { return id==99 && personal && !finished; }
        uint64 GetGUID(int32 /*id*/=0) const OVERRIDE { return boss; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (personal) return Obsidian::Owner(me)==player;
            return !Obsidian::Root(player) || me->GetExactDist(&Obsidian::Lair)>40.0f;
        }
        void JustSummoned(Creature* creature) OVERRIDE { if (personal) summons.Summon(creature); }
        void Cleanup()
        {
            if (!personal || finished) return;
            finished=true; summons.DespawnAll(); me->DespawnOrUnsummon(1);
        }
        void Unsummoned() OVERRIDE { Cleanup(); }
        void DoAction(int32 action) OVERRIDE
        {
            if (!action) { Cleanup(); return; }
            if (action==1)
            {
                if (Player* player=Obsidian::Owner(me))
                    if (Obsidian::Active(player,28247) && player->IsWithinDistInMap(me,80.0f)) player->AreaExploredOrEventHappens(28247);
                me->CombatStop(true); me->DespawnOrUnsummon(8000);
            }
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player=summoner ? summoner->ToPlayer() : nullptr; if (!Obsidian::Active(player,28247)) return;
            personal=true; me->setActive(true); me->setFaction(35); me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC); me->setRegeneratingHealth(false);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,0);
            me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
            if (Creature* enemy=me->SummonCreature(47929,-5380.96f,-4818.08f,37.1672f,0.0f,TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
            {
                boss=enemy->GetGUID(); me->AI()->AttackStart(enemy); enemy->AI()->AttackStart(me);
                enemy->AddThreat(me,1000000.0f);
            }
            else Cleanup();
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return personal ? target && target->GetGUID()==boss : CombatAI::CanAIAttack(target);
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { if (personal) Cleanup(); }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (personal && (!attacker || (attacker->GetGUID()!=boss &&
                (!attacker->ToCreature() || Obsidian::Root(attacker->ToCreature())!=me)))) damage=0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!personal) { CombatAI::UpdateAI(diff); return; }
            age+=diff; if (finished) return;
            if (check<=diff)
            {
                check=1000; Player* player=Obsidian::Owner(me);
                if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId()!=me->GetMapId() ||
                    player->GetZoneId()!=4922 || !me->IsWithinDistInMap(player,100.0f) || age>590000 ||
                    (player->GetQuestStatus(28247)!=QUEST_STATUS_INCOMPLETE && player->GetQuestStatus(28247)!=QUEST_STATUS_COMPLETE)) { Cleanup(); return; }
            }
            else check-=diff;
            if (UpdateVictim()) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==28247) Obsidian::Start(player,creature); return false;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->PrepareQuestMenu(creature->GetGUID());
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(28247);
        if (!Obsidian::Root(creature) && Obsidian::Active(player,28247) && creature->GetExactDist(&Obsidian::Lair)<40.0f)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I am ready to confront Obsidia.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID()); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==28247)
        { player->CLOSE_GOSSIP_MENU(); Obsidian::Start(player,creature); }
        return true;
    }
};

class npc_obsidia : public CreatureScript
{
public:
    npc_obsidia() : CreatureScript("npc_obsidia") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        uint32 breath=6000,whelps=20000,lava=12000;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !Obsidian::Root(me) || Obsidian::Owner(me)==player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            if (!Obsidian::Root(me)) return;
            me->setActive(true); me->setFaction(14); me->SetReactState(REACT_PASSIVE); me->SetCanFly(false); me->SetDisableGravity(false);
            me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
            me->setRegeneratingHealth(false);
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Creature* root=Obsidian::Root(me);
            return !root ? CombatAI::CanAIAttack(target) : target &&
                (target==root || Obsidian::Belongs(const_cast<Unit*>(target),Obsidian::Owner(me)));
        }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            Creature* root=Obsidian::Root(me); if (!root) return;
            if (attacker!=root && !Obsidian::Belongs(attacker,Obsidian::Owner(me))) damage=0;
        }
        void EnterCombat(Unit* /*who*/) OVERRIDE { if (Obsidian::Root(me)) Obsidian::Say(me,0); }
        void EnterEvadeMode() OVERRIDE
        {
            if (Creature* root=Obsidian::Root(me)) root->AI()->DoAction(0); else CombatAI::EnterEvadeMode();
        }
        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            me->RemoveAllDynObjects();
            if (Creature* root=Obsidian::Root(me)) { Obsidian::Say(me,2); root->AI()->DoAction(1); }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Creature* root=Obsidian::Root(me); if (!root) { CombatAI::UpdateAI(diff); return; }
            if (!UpdateVictim()) return;
            if (breath<=diff) { if (!me->HasUnitState(UNIT_STATE_CASTING)) DoCastVictim(51219); breath=9000; } else breath-=diff;
            if (lava<=diff)
            {
                if (Player* player=Obsidian::Owner(me)) me->CastSpell(player->GetPositionX(),player->GetPositionY(),player->GetPositionZ(),93721,true);
                lava=15000;
            }
            else lava-=diff;
            if (whelps<=diff)
            {
                Obsidian::Say(me,1);
                for (uint32 i=0;i<3;++i)
                {
                    Position spawn; me->GetFirstCollisionPosition(spawn,4.0f,i*2.0f);
                    if (Creature* whelp=root->SummonCreature(47853,spawn,TempSummonType::TEMPSUMMON_TIMED_OR_DEAD_DESPAWN,45000))
                        if (Player* player=Obsidian::Owner(me)) whelp->AI()->AttackStart(player);
                }
                whelps=30000;
            }
            else whelps-=diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_obsidian_whelp : public CreatureScript
{
public:
    npc_obsidian_whelp() : CreatureScript("npc_obsidian_whelp") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        uint64 guideOwner=0; uint32 waypoint=0,age=0,check=1000; bool moving=false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return guideOwner ? player->GetGUID()==guideOwner : !Obsidian::Root(me) || Obsidian::Owner(me)==player; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (Obsidian::Root(me)) { me->setFaction(14); me->SetReactState(REACT_PASSIVE); }
            else if (summoner && summoner->ToPlayer() && Obsidian::Active(summoner->ToPlayer(),28176))
            {
                guideOwner=summoner->GetGUID(); me->setActive(true); me->setFaction(35); me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC);
                me->SetCanFly(false); me->SetDisableGravity(false); me->SetWalk(false);
                float distance=100000.0f;
                for (uint32 i=0;i<sizeof(Obsidian::HatchlingRoute)/sizeof(Position);++i)
                    if (me->GetExactDist(&Obsidian::HatchlingRoute[i])<distance) { distance=me->GetExactDist(&Obsidian::HatchlingRoute[i]);waypoint=i; }
            }
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            if (guideOwner) return false;
            Creature* root=Obsidian::Root(me);
            return !root ? CombatAI::CanAIAttack(target) : target &&
                (target==root || Obsidian::Belongs(const_cast<Unit*>(target),Obsidian::Owner(me)));
        }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            if (guideOwner) { damage=0;return; }
            Creature* root=Obsidian::Root(me);
            if (root && attacker!=root && !Obsidian::Belongs(attacker,Obsidian::Owner(me))) damage=0;
        }
        void MovementInform(uint32 type,uint32 id) OVERRIDE
        {
            if (guideOwner && type==POINT_MOTION_TYPE && id==waypoint+1)
            { moving=false;++waypoint; }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!guideOwner) { CombatAI::UpdateAI(diff);return; }
            age+=diff; if (check>diff) { check-=diff;return; }check=1000;
            Player* player=ObjectAccessor::FindPlayer(guideOwner);
            if (!Obsidian::Active(player,28176) || age>900000 || !me->IsWithinDistInMap(player,100.0f)) { me->DespawnOrUnsummon();return; }
            if (player->GetExactDist(&Obsidian::Lair)<=30.0f && player->GetQuestObjectiveCounter(251794))
            { player->KilledMonsterCredit(47874);me->DespawnOrUnsummon(5000);return; }
            if (me->IsWithinDistInMap(player,35.0f))
            {
                if (!moving && waypoint<sizeof(Obsidian::HatchlingRoute)/sizeof(Position))
                {
                    Position const& point=Obsidian::HatchlingRoute[waypoint];moving=true;
                    me->GetMotionMaster()->MovePoint(waypoint+1,point.GetPositionX(),point.GetPositionY(),point.GetPositionZ());
                }
            }
            else if (moving) { me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();moving=false; }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_obsidian_mother_flame : public SpellScriptLoader
{
public:
    spell_obsidian_mother_flame() : SpellScriptLoader("spell_obsidian_mother_flame") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player=GetCaster()->ToPlayer(); GameObject* egg=GetExplTargetGObj();
            if (!Obsidian::Active(player,28176) || player->IsFlying() || player->GetVehicleBase()) return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (!egg || (egg->GetEntry()!=206846 && egg->GetEntry()!=206847 && egg->GetEntry()!=206848) ||
                !egg->IsWithinDistInMap(player,15.0f) || !egg->IsWithinLOSInMap(player) || !egg->IsPhased(player)) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            for (TempSummon* summon:player->GetSummons())
                if (summon->IsInWorld() && summon->GetEntry()==47853) return SpellCastResult::SPELL_FAILED_NOT_READY;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Hatch(SpellEffIndex index)
        {
            PreventHitDefaultEffect(index);
            Player* player=GetCaster()->ToPlayer(); GameObject* egg=GetExplTargetGObj();
            if (player && egg && player->SummonCreature(47853,*egg,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,900000))
                player->KilledMonsterCredit(47855);
        }
        void Prevent(SpellEffIndex index) { PreventHitDefaultEffect(index); }
        void Register() OVERRIDE
        {
            OnCheckCast+=SpellCheckCastFn(Script::Check);
            OnEffectHitTarget+=SpellEffectFn(Script::Hatch,EFFECT_0,SPELL_EFFECT_ACTIVATE_OBJECT);
            OnEffectHitTarget+=SpellEffectFn(Script::Prevent,EFFECT_1,SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_obsidia_lava : public SpellScriptLoader
{
public:
    spell_obsidia_lava() : SpellScriptLoader("spell_obsidia_lava") { }
    class Script : public AuraScript
    {
        PrepareAuraScript(Script);
        bool Load() OVERRIDE { return GetCaster() && GetCaster()->ToCreature() && Obsidian::Root(GetCaster()->ToCreature()); }
        bool Check(Unit* target)
        {
            Creature* actor=GetCaster() ? GetCaster()->ToCreature() : nullptr;
            return actor && (target==Obsidian::Root(actor) || Obsidian::Belongs(target,Obsidian::Owner(actor)));
        }
        void Register() OVERRIDE { DoCheckAreaTarget+=AuraCheckAreaTargetFn(Script::Check); }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new Script(); }
};

class spell_obsidia_breath : public SpellScriptLoader
{
public:
    spell_obsidia_breath() : SpellScriptLoader("spell_obsidia_breath") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->ToCreature() && Obsidian::Root(GetCaster()->ToCreature()); }
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* actor=GetCaster()->ToCreature();
            targets.remove_if([actor](WorldObject* target)
            { return target!=Obsidian::Root(actor) && !Obsidian::Belongs(target->ToUnit(),Obsidian::Owner(actor)); });
        }
        void Register() OVERRIDE { OnObjectAreaTargetSelect+=SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_CONE_ENEMY_24); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_obsidian_tear : public SpellScriptLoader
{
public:
    spell_obsidian_tear() : SpellScriptLoader("spell_obsidian_tear") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player=GetCaster()->ToPlayer();
            if (!Obsidian::Active(player,28175)) return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (player->IsFlying() || player->GetVehicleBase() || player->GetExactDist(&Obsidian::Tree)>20.0f)
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Visual(SpellEffIndex /*index*/)
        {
            GetCaster()->CastSpell(GetCaster(),61023,true);
        }
        void Register() OVERRIDE
        {
            OnCheckCast+=SpellCheckCastFn(Script::Check);
            OnEffectHit+=SpellEffectFn(Script::Visual,EFFECT_0,SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_obsidian_hooks : public SpellScriptLoader
{
public:
    spell_obsidian_hooks() : SpellScriptLoader("spell_obsidian_hooks") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player=GetCaster()->ToPlayer(); Unit* target=GetExplTargetUnit();
            if (!Obsidian::Active(player,28173) || player->GetVehicleBase() || player->GetTransport()) return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (!target || target->GetEntry()!=46141 || !target->IsAlive() || !target->GetVehicleKit() ||
                target->GetVehicleKit()->GetPassenger(0) || !target->IsWithinDistInMap(player,40.0f) ||
                !target->IsWithinLOSInMap(player) || !target->IsPhased(player)) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast+=SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_obsidian_pyrewing : public CreatureScript
{
public:
    npc_obsidian_pyrewing() : CreatureScript("npc_obsidian_pyrewing") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        uint64 rider=0; bool circling=false;
        void Circle()
        {
            me->SetCanFly(true); me->SetDisableGravity(true);me->SetReactState(REACT_PASSIVE);
            if (me->GetWaypointPath()) me->GetMotionMaster()->MovePath(me->GetWaypointPath(),true);
            else me->GetMotionMaster()->MoveIdle();
            circling=true;
        }
        void Reset() OVERRIDE { CombatAI::Reset();rider=0;circling=false; }
        void PassengerBoarded(Unit* passenger,int8 /*seat*/,bool apply) OVERRIDE
        {
            Player* player=passenger->ToPlayer();if (!player) return;
            if (apply)
            {
                if (!Obsidian::Active(player,28173)) { player->ExitVehicle();return; }
                rider=player->GetGUID();me->AttackStop();me->CombatStop(true);me->GetMotionMaster()->Clear();
                me->StopMoving();circling=false;me->SetReactState(REACT_PASSIVE);
                player->Attack(me,true);
            }
            else
            {
                player->CastSpell(player,88947,true);rider=0;circling=false;
            }
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE { return !rider && CombatAI::CanAIAttack(target); }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            Player* player=attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if ((rider && (!player || player->GetGUID()!=rider)) ||
                (player && Obsidian::Active(player,28173) && player->GetGUID()!=rider)) damage=0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (rider)
            {
                Player* player=ObjectAccessor::FindPlayer(rider);
                if (!Obsidian::Active(player,28173) || player->GetVehicleBase()!=me)
                { if (player && player->GetVehicleBase()==me) player->ExitVehicle();rider=0;circling=false; }
                return;
            }
            if (!me->IsInCombat()) { if (!circling) Circle();return; }
            circling=false;CombatAI::UpdateAI(diff);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_obsidian_cleanup : public PlayerScript
{
public:
    player_obsidian_cleanup() : PlayerScript("player_obsidian_cleanup") { }
    void OnLogout(Player* player) OVERRIDE { if (Creature* root=Obsidian::Root(player)) root->AI()->DoAction(0); }
};

void AddSC_twilight_highlands_obsidian()
{
    new npc_obsidian_battle(); new npc_obsidia(); new npc_obsidian_whelp();
    new spell_obsidia_lava(); new spell_obsidia_breath(); new spell_obsidian_tear(); new spell_obsidian_mother_flame(); new player_obsidian_cleanup();
    new spell_obsidian_hooks();new npc_obsidian_pyrewing();
}
