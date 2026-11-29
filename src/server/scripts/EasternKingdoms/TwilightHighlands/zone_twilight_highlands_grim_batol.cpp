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
#include "CreatureTextMgr.h"
#include "SpellScript.h"

namespace GrimBatol
{
    uint32 GateQuest(Player const* player) { return player->GetTeam() == ALLIANCE ? 28108 : 28092; }
    uint32 AdvanceQuest(Player const* player) { return player->GetTeam() == ALLIANCE ? 28109 : 28093; }
    uint32 PavingQuest(Player const* player) { return player->GetTeam() == ALLIANCE ? 28107 : 28094; }
    bool Chain(Player const* player)
    {
        if (!player || !player->IsAlive() || player->GetMapId() != 0 || player->GetZoneId() != 4922) return false;
        QuestStatus first = player->GetQuestStatus(GateQuest(player));
        return first == QUEST_STATUS_INCOMPLETE || first == QUEST_STATUS_COMPLETE ||
            player->GetQuestRewardStatus(GateQuest(player)) &&
            (!player->GetQuestRewardStatus(AdvanceQuest(player)) || !player->GetQuestRewardStatus(PavingQuest(player)));
    }
    Creature* Root(Creature* actor)
    {
        TempSummon* summon = actor->ToTempSummon(); if (!summon) return nullptr;
        if (IS_PLAYER_GUID(summon->GetSummonerGUID())) return actor->AI()->GetData(98) ? actor : nullptr;
        Creature* parent = ObjectAccessor::GetCreature(*actor, summon->GetSummonerGUID());
        return parent && parent->AI()->GetData(98) ? parent : nullptr;
    }
    Player* Owner(Creature* actor)
    {
        Creature* root = Root(actor);
        return root ? ObjectAccessor::FindPlayer(root->ToTempSummon()->GetSummonerGUID()) : nullptr;
    }
    Creature* Root(Player const* player)
    {
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && (summon->GetEntry() == 47611 || summon->GetEntry() == 47374) && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
    bool Eligible(Unit* candidate, Player* player)
    {
        if (!candidate || !player || !candidate->IsAlive() || candidate->GetTypeId() != TypeID::TYPEID_UNIT ||
            candidate->GetCharmerOrOwnerPlayerOrPlayerItself() || !player->IsWithinDistInMap(candidate,45.0f) || !player->IsValidAttackTarget(candidate)) return false;
        Unit* victim = candidate->GetVictim();
        return (player->IsInCombat() && player->GetVictim() == candidate) ||
            (victim && victim->GetCharmerOrOwnerPlayerOrPlayerItself() == player);
    }
    bool Start(Player* player, Creature* giver, bool replace)
    {
        if (!Chain(player) || player->IsInCombat() || player->IsFlying() || player->GetVehicleBase() || player->GetTransport() ||
            !giver->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !giver->IsWithinLOSInMap(player) || !giver->IsPhased(player)) return false;
        if (Creature* root = Root(player)) { if (!replace) return true; root->AI()->DoAction(0); }
        return player->SummonCreature(player->GetTeam() == ALLIANCE ? 47611 : 47374, *player,
            TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 1205000) != nullptr;
    }
    Position const Gate = {-3970.16f, -3970.2f, 176.872f, 0.0f};
    Position const Entrance = {-4144.29f, -3603.65f, 213.87f, 0.0f};
}

class npc_grim_batol_member : public CreatureScript
{
public:
    npc_grim_batol_member() : CreatureScript("npc_grim_batol_member") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        uint32 role = 0, check = 1000, cast = 3000;
        void SetData(uint32 /*type*/, uint32 value) OVERRIDE { role = value; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !GrimBatol::Root(me) || GrimBatol::Owner(me) == player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            if (Player* player = GrimBatol::Owner(me))
            {
                me->setActive(true); me->SetOwnerGUID(player->GetGUID()); me->setFaction(35); me->SetReactState(REACT_PASSIVE);
                me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0); me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE);
            }
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            if (!GrimBatol::Root(me)) return CombatAI::CanAIAttack(target);
            return GrimBatol::Eligible(const_cast<Unit*>(target), GrimBatol::Owner(me));
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Creature* root = GrimBatol::Root(me);
            if (!root) { CombatAI::UpdateAI(diff); return; }
            Player* player = GrimBatol::Owner(me); if (!GrimBatol::Chain(player)) return;
            if (role == 1 && root->AI()->GetData(1) == 1) return;
            if (check <= diff)
            {
                check = 1000;
                Unit* target = player->GetVictim(); if (!GrimBatol::Eligible(target, player)) target = player->GetSelectedUnit();
                if (!GrimBatol::Eligible(target, player)) target = me->GetVictim();
                if (GrimBatol::Eligible(target, player)) { if (me->GetVictim() != target) AttackStart(target); }
                else
                {
                    me->AttackStop(); me->CombatStop(true); me->SetWalk(player->IsWalking());
                    if (!player->IsFlying()) me->GetMotionMaster()->MoveFollow(player, 3.0f + role, 1.1f + role * 0.9f);
                    else { me->GetMotionMaster()->Clear(); me->GetMotionMaster()->MoveIdle(); }
                }
            }
            else check -= diff;
            if (cast <= diff)
            {
                if (!me->HasUnitState(UNIT_STATE_CASTING))
                {
                    if (role == 2)
                    {
                        Unit* target = player;
                        for (int32 i = 10; i < 14; ++i)
                            if (Creature* ally = ObjectAccessor::GetCreature(*me, root->AI()->GetGUID(i)))
                                if (ally->IsAlive() && ally->GetHealthPct() < target->GetHealthPct()) target = ally;
                        if (root->IsAlive() && root->GetHealthPct() < target->GetHealthPct()) target = root;
                        if (target->GetHealthPct() < 80.0f) me->CastSpell(target, 22167, false);
                    }
                    else if (Unit* target = me->GetVictim()) me->CastSpell(target, role == 3 ? 6660 : 15496, false);
                }
                cast = 4000;
            }
            else cast -= diff;
            if (role != 2 && role != 3) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_grim_batol_attacker : public CreatureScript
{
public:
    npc_grim_batol_attacker() : CreatureScript("npc_grim_batol_attacker") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !GrimBatol::Root(me) || GrimBatol::Owner(me) == player; }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            if (!GrimBatol::Root(me)) return CombatAI::CanAIAttack(target);
            Player* player = GrimBatol::Owner(me); if (!player || !target) return false;
            return target->GetCharmerOrOwnerPlayerOrPlayerItself() == player;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_grim_batol_squad : public CreatureScript
{
public:
    npc_grim_batol_squad() : CreatureScript("npc_grim_batol_squad") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature), summons(me) { }
        SummonList summons;
        uint64 members[4] = {0,0,0,0};
        bool personal = false, finished = false, warned = false;
        uint32 stage = 0, timer = 0, age = 0, check = 1000;
        uint32 demolitionAge = 0;
        Position demolition;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 98 ? personal : type == 99 ? personal && !finished : type == 1 ? stage : 0; }
        uint64 GetGUID(int32 id = 0) const OVERRIDE { return id >= 10 && id < 14 ? members[id-10] : 0; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (personal) return GrimBatol::Owner(me) == player;
            Creature* root = GrimBatol::Root(player);
            return !root || root->GetEntry() != me->GetEntry() || !root->IsWithinDistInMap(me, 100.0f);
        }
        void JustSummoned(Creature* summon) OVERRIDE { if (personal) summons.Summon(summon); }
        void Cleanup()
        {
            if (finished || !personal) return;
            finished = true; summons.DespawnAll(); me->DespawnOrUnsummon(1);
        }
        void DoAction(int32 action) OVERRIDE { if (!action) Cleanup(); }
        void Unsummoned() OVERRIDE { Cleanup(); }
        void JustDied(Unit* /*killer*/) OVERRIDE { Cleanup(); }
        bool CompleteParty(Player* player)
        {
            if (!me->IsAlive() || !me->IsWithinDistInMap(player, 35.0f)) return false;
            for (uint64 guid : members)
            {
                Creature* member = ObjectAccessor::GetCreature(*me, guid);
                if (!member || !member->IsAlive() || !member->IsWithinDistInMap(player, 35.0f)) return false;
            }
            return true;
        }
        void Say(uint8 group)
        {
            if (Player* player = GrimBatol::Owner(me)) sCreatureTextMgr->SendChat(me, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!GrimBatol::Chain(player)) return;
            personal = true; me->setActive(true); me->SetOwnerGUID(player->GetGUID()); me->setFaction(35);
            me->SetReactState(REACT_PASSIVE); me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE);
            uint32 const a[] = {47612,47613,47614,47615}, h[] = {47497,47496,47498,47495};
            for (uint32 i = 0; i < 4; ++i)
            {
                Creature* member = me->SummonCreature(player->GetTeam() == ALLIANCE ? a[i] : h[i], *me, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
                if (!member) { Cleanup(); return; }
                members[i] = member->GetGUID(); member->AI()->SetData(0,i+1);
                member->GetMotionMaster()->MoveFollow(player, 4.0f+i, 1.1f+(i+1)*0.9f);
            }
            stage = player->GetQuestStatus(GrimBatol::GateQuest(player)) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(GrimBatol::GateQuest(player)) ? 2 : 0;
            me->GetMotionMaster()->MoveFollow(player, 3.0f, 2.6f); Say(0);
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return !personal ? CombatAI::CanAIAttack(target) : GrimBatol::Eligible(const_cast<Unit*>(target),GrimBatol::Owner(me));
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!personal) { CombatAI::UpdateAI(diff); return; }
            if (finished) return;
            age += diff; Player* player = GrimBatol::Owner(me);
            if (!GrimBatol::Chain(player) || !player->IsInWorld() || age > 1200000 || !me->IsWithinDistInMap(player, 150.0f) ||
                (player->GetAreaId()!=5461 && player->GetAreaId()!=5462 && player->GetAreaId()!=1037)) { Cleanup(); return; }
            if (stage == 1)
            {
                demolitionAge += diff;
                if (!CompleteParty(player) || player->IsFlying() || player->GetVehicleBase() || player->GetExactDist(&GrimBatol::Gate) > 25.0f)
                { stage = 0; timer = 0; return; }
                if (demolitionAge > 30000)
                { stage = 0; me->MonsterWhisper("The squad cannot reach the work site. Move closer to the front of the gate.",player,true); return; }
                if (timer > diff) { timer -= diff; return; }
                Creature* demolitionist = ObjectAccessor::GetCreature(*me,members[0]);
                if (!demolitionist || demolitionist->GetExactDist(&demolition) > 5.0f) { timer = 1000; return; }
                demolitionist->CastSpell(demolitionist,88649,true);
                player->KilledMonsterCredit(47539); stage = 2; timer = 0; Say(2);
                demolitionist->GetMotionMaster()->MoveFollow(player,4.0f,2.0f);
            }
            if (check > diff) { check -= diff; return; }
            check = 1000;
            bool all = CompleteParty(player);
            if (!all && !warned)
            {
                for (uint64 guid : members)
                    if (Creature* member = ObjectAccessor::GetCreature(*me,guid)) if (!member->IsAlive())
                    { me->MonsterWhisper("A squad member has fallen. Return to your commander for a replacement squad.",player,true); warned = true; break; }
            }
            if (!player->IsFlying())
            {
                Unit* target = player->GetVictim(); if (!GrimBatol::Eligible(target,player)) target = player->GetSelectedUnit();
                if (GrimBatol::Eligible(target,player)) { if (me->GetVictim()!=target) AttackStart(target); DoMeleeAttackIfReady(); }
                else { me->AttackStop(); me->CombatStop(true); me->SetWalk(player->IsWalking()); me->GetMotionMaster()->MoveFollow(player,3.0f,2.6f); }
            }
            else { me->GetMotionMaster()->Clear(); me->GetMotionMaster()->MoveIdle(); }
            if (!all || player->IsFlying() || player->GetVehicleBase()) return;
            if (!stage && player->GetQuestStatus(GrimBatol::GateQuest(player)) == QUEST_STATUS_INCOMPLETE &&
                player->GetExactDist(&GrimBatol::Gate) <= 18.0f && !player->IsInCombat())
            {
                Creature* demo = ObjectAccessor::GetCreature(*me,members[0]);
                if (!demo || demo->IsInCombat()) return;
                stage = 1; timer = 7000; demolitionAge = 0; demolition.Relocate(*player); Say(1);
                demo->GetMotionMaster()->MovePoint(1,demolition.GetPositionX(),demolition.GetPositionY(),demolition.GetPositionZ());
                for (uint32 i=0;i<3;++i)
                {
                    Position spawn;
                    player->GetFirstCollisionPosition(spawn, 6.0f, 1.5f + i * 0.8f);
                    if (Creature* enemy=me->SummonCreature(47406,spawn,TempSummonType::TEMPSUMMON_TIMED_OR_DEAD_DESPAWN,90000)) enemy->AI()->AttackStart(player);
                }
            }
            if (stage == 2 && player->GetQuestStatus(GrimBatol::AdvanceQuest(player)) == QUEST_STATUS_INCOMPLETE && player->GetExactDist(&GrimBatol::Entrance) <= 35.0f)
            { player->KilledMonsterCredit(47566); stage = 3; Say(5); }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==GrimBatol::AdvanceQuest(player) && !GrimBatol::Root(player)) GrimBatol::Start(player,creature,false);
        return false;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->PrepareQuestMenu(creature->GetGUID());
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(28108);
        if (!GrimBatol::Root(creature) && GrimBatol::Chain(player)) player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I need a replacement squad.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID()); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==28108 && !GrimBatol::Root(creature))
        { player->CLOSE_GOSSIP_MENU(); GrimBatol::Start(player,creature,true); }
        return true;
    }
};

class npc_grim_batol_commander : public CreatureScript
{
public:
    npc_grim_batol_commander() : CreatureScript("npc_grim_batol_commander") { }
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==GrimBatol::GateQuest(player)) GrimBatol::Start(player,creature,false);
        return false;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->PrepareQuestMenu(creature->GetGUID());
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(28092);
        if (GrimBatol::Chain(player)) player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Assign a new squad to me.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID()); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender==GOSSIP_SENDER_MAIN && action==GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==28092)
        { player->CLOSE_GOSSIP_MENU(); GrimBatol::Start(player,creature,true); }
        return true;
    }
};

class spell_grim_batol_gate_explosion : public SpellScriptLoader
{
public:
    spell_grim_batol_gate_explosion() : SpellScriptLoader("spell_grim_batol_gate_explosion") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->ToCreature() && GrimBatol::Root(GetCaster()->ToCreature()); }
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* root=GrimBatol::Root(GetCaster()->ToCreature());
            targets.remove_if([root](WorldObject* object)
            {
                Creature* enemy=object->ToCreature(); return !enemy || enemy->GetEntry()!=47406 || GrimBatol::Root(enemy)!=root;
            });
        }
        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_DEST_AREA_ENTRY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_1,TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_grim_batol_cleanup : public PlayerScript
{
public:
    player_grim_batol_cleanup() : PlayerScript("player_grim_batol_cleanup") { }
    void OnLogout(Player* player) OVERRIDE { if (Creature* root=GrimBatol::Root(player)) root->AI()->DoAction(0); }
};

void AddSC_twilight_highlands_grim_batol()
{
    new npc_grim_batol_member(); new npc_grim_batol_attacker(); new npc_grim_batol_squad();
    new npc_grim_batol_commander(); new spell_grim_batol_gate_explosion(); new player_grim_batol_cleanup();
}
