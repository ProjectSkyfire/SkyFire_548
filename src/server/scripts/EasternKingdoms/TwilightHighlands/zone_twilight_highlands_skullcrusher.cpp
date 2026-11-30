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
#include "SpellMgr.h"
#include "MoveSplineInit.h"

namespace Skullcrusher
{
    uint32 Quest(Player const* player) { return player->GetTeam() == ALLIANCE ? 27787 : 27788; }
    uint32 BackhandObjective(Player const* player) { return player->GetTeam() == ALLIANCE ? 252909 : 252893; }
    bool Active(Player const* player)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId() == 0 &&
            player->GetZoneId() == 4922 && player->GetQuestStatus(Quest(player)) == QUEST_STATUS_INCOMPLETE;
    }
    bool Personal(Creature const* actor)
    {
        TempSummon const* summon = actor->ToTempSummon();
        return summon && (actor->GetEntry() == 46904 && IS_PLAYER_GUID(summon->GetSummonerGUID()) ||
            GUID_ENPART(summon->GetSummonerGUID()) == 46904);
    }
    Creature* Controller(Creature* actor)
    {
        if (!Personal(actor)) return nullptr;
        if (actor->GetEntry() == 46904) return actor;
        return ObjectAccessor::GetCreature(*actor, actor->ToTempSummon()->GetSummonerGUID());
    }
    Player* Owner(Creature* actor)
    {
        Creature* root = Controller(actor);
        return root ? ObjectAccessor::FindPlayer(root->ToTempSummon()->GetSummonerGUID()) : nullptr;
    }
    Creature* Controller(Player const* player)
    {
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry() == 46904 && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
    Creature* Boss(Creature* actor)
    {
        Creature* root = Controller(actor);
        return root ? ObjectAccessor::GetCreature(*root, root->AI()->GetGUID(1)) : nullptr;
    }
    bool Helper(uint32 entry) { return entry == 46885 || entry == 46892 || entry == 46893 || entry == 46895 || entry == 46897 || entry == 47039; }
    bool Healer(uint32 entry) { return entry == 46885 || entry == 47039; }
    bool Reinforcement(uint32 entry) { return entry == 50600 || entry == 50603; }
    bool Close(Player* player, Creature* actor)
    {
        return Active(player) && Owner(actor) == player && actor->IsPhased(player) &&
            actor->IsWithinDistInMap(player, INTERACTION_DISTANCE) && actor->IsWithinLOSInMap(player);
    }
    Position const Altar = {-5248.0f, -4829.98f, 444.656f, 0.0f};
    // A walkable ledge checked against the navigation mesh, away from the encounter platform.
    Position const Landing = {-5246.201f, -4671.800f, 377.807f, 4.7f};
    uint32 const Buffs[] = {93822, 93777, 93778, 93780, 93782, 93786, 93787, 93789, 93790};
}

void SummonTwilightDailySupport(Creature* boss, Unit* attacker);

class npc_skullcrusher_ally : public CreatureScript
{
public:
    npc_skullcrusher_ally() : CreatureScript("npc_skullcrusher_ally") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool down = false;
        uint32 heal = 2000, attack = 4000;
        void EnterCombat(Unit* who) OVERRIDE
        {
            CombatAI::EnterCombat(who);
            if (me->GetEntry() == 46885 && !Skullcrusher::Personal(me)) SummonTwilightDailySupport(me, who);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return !Skullcrusher::Personal(me) || Skullcrusher::Owner(me) == player; }
        uint32 GetData(uint32 type) const OVERRIDE { return type == 1 && down ? 1 : 0; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            if (!Skullcrusher::Personal(me)) return;
            me->setActive(true); me->setFaction(35); me->SetReactState(REACT_PASSIVE);
            me->setRegeneratingHealth(false);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0); me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!Skullcrusher::Personal(me)) return;
            if (down || !attacker || attacker != Skullcrusher::Boss(me)) { damage = 0; return; }
            if (Skullcrusher::Helper(me->GetEntry()) && damage >= me->GetHealth()) { damage = 0; DoAction(0); }
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (!Skullcrusher::Personal(me)) return;
            if (!action)
            {
                if (down) return;
                down = true; me->AttackStop(); me->CombatStop(true); me->GetMotionMaster()->Clear();
                me->SetHealth(1); me->SetStandState(UNIT_STAND_STATE_KNEEL);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->CastSpell(me, 94469, true);
            }
            else if (action == 1 && down)
            {
                down = false; me->RemoveAurasDueToSpell(94469); me->RemoveAurasDueToSpell(93799);
                me->SetHealth(me->GetMaxHealth()); me->SetStandState(UNIT_STAND_STATE_STAND);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
                if (Creature* boss = Skullcrusher::Boss(me))
                    if (boss->IsAlive() && boss->AI()->GetData(1) != 2) AttackStart(boss);
            }
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return !Skullcrusher::Personal(me) ? CombatAI::CanAIAttack(target) : !down && target == Skullcrusher::Boss(me);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!Skullcrusher::Personal(me)) { CombatAI::UpdateAI(diff); return; }
            Creature* boss = Skullcrusher::Boss(me); Player* player = Skullcrusher::Owner(me);
            if (!boss || !player || down || !Skullcrusher::Active(player) || boss->AI()->GetData(1) == 2) return;
            if (!me->GetVictim()) AttackStart(boss);
            if (Skullcrusher::Healer(me->GetEntry()))
            {
                if (heal <= diff)
                {
                    Unit* target = player;
                    for (uint32 i = 10; i < 13; ++i)
                        if (Creature* ally = ObjectAccessor::GetCreature(*me, boss->AI()->GetGUID(i)))
                            if (!ally->AI()->GetData(1) && ally->GetHealthPct() < target->GetHealthPct()) target = ally;
                    if (target->GetHealthPct() < 85.0f && !me->HasUnitState(UNIT_STATE_CASTING))
                        me->CastSpell(target, me->GetEntry() == 47039 ? 22167 : 331, false);
                    heal = 2500;
                }
                else heal -= diff;
            }
            if (attack <= diff)
            {
                if (!me->HasUnitState(UNIT_STATE_CASTING))
                    me->CastSpell(boss, Skullcrusher::Healer(me->GetEntry()) ? 79884 :
                        (me->GetEntry() == 46895 || me->GetEntry() == 46897 ? 21008 : 79862), false);
                attack = 6000;
            }
            else attack -= diff;
            if (!Skullcrusher::Healer(me->GetEntry())) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_skullcrusher_prop : public CreatureScript
{
public:
    npc_skullcrusher_prop() : CreatureScript("npc_skullcrusher_prop") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 cooldown = 0, state = 0, invocation = 0;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Skullcrusher::Owner(me) == player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setActive(true); me->setFaction(35); me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            switch (me->GetEntry())
            {
                case 50635: state = 94271; invocation = 93779; break;
                case 50636: state = 94272; invocation = 93781; break;
                case 50638: state = 94275; invocation = 93792; break;
                case 50643: state = 94269; invocation = 93788; break;
                case 50640: state = 94265; break;
                default: break;
            }
            if (state) me->CastSpell(me, state, true);
            if (me->GetEntry() == 50640) { me->CastSpell(me, 93796, true); me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0); }
            else me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK | UNIT_NPC_FLAG_GOSSIP);
        }
        void OnSpellClick(Unit* clicker, bool& result) OVERRIDE
        {
            Player* player = clicker ? clicker->ToPlayer() : nullptr;
            Creature* boss = Skullcrusher::Boss(me);
            result = Skullcrusher::Close(player, me) && boss && boss->IsAlive() && !cooldown;
            if (!result) return;
            if (invocation && (boss->AI()->GetData(1) == 1 || boss->AI()->GetData(1) == 3))
            {
                me->RemoveAurasDueToSpell(state); me->CastSpell(me, invocation, true);
                cooldown = 20000; me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            }
            else if ((me->GetEntry() == 50653 || me->GetEntry() == 50655) && boss->AI()->GetData(1) == 2)
            {
                player->CastSpell(player, me->GetEntry() == 50653 ? 93801 : 93800, true);
                boss->AI()->DoAction(2); me->DespawnOrUnsummon(100);
            }
            else result = false;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!cooldown) return;
            if (cooldown > diff) { cooldown -= diff; return; }
            cooldown = 0; me->RemoveAurasDueToSpell(invocation); me->CastSpell(me, state, true);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK | UNIT_NPC_FLAG_GOSSIP);
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->CLOSE_GOSSIP_MENU(); bool result = false; creature->AI()->OnSpellClick(player, result); return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_skullcrusher_finale_boss : public CreatureScript
{
public:
    npc_skullcrusher_finale_boss() : CreatureScript("npc_skullcrusher_finale_boss") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 allies[3] = {0, 0, 0}, horn = 0;
        uint32 phase = 0, fist = 15000, pound = 10000, hornDeadline = 0;
        bool altars = false;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 1 ? phase : 0; }
        uint64 GetGUID(int32 id = 0) const OVERRIDE { return id >= 10 && id < 13 ? allies[id - 10] : id == 2 ? horn : 0; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Skullcrusher::Owner(me) == player; }
        Creature* Spawn(uint32 entry, Position const& position)
        {
            Creature* root = Skullcrusher::Controller(me);
            return root ? root->SummonCreature(entry, position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN) : nullptr;
        }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setActive(true); me->setFaction(14); me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Player* player = Skullcrusher::Owner(me);
            if (!player || !target || phase == 0 || phase == 2) return false;
            if (target->GetCharmerOrOwnerPlayerOrPlayerItself() == player) return true;
            Creature const* actor = target->ToCreature();
            return actor && (Skullcrusher::Helper(actor->GetEntry()) || Skullcrusher::Reinforcement(actor->GetEntry())) && Skullcrusher::Owner(const_cast<Creature*>(actor)) == player && !actor->AI()->GetData(1);
        }
        void EnterEvadeMode() OVERRIDE
        {
            if (Creature* root = Skullcrusher::Controller(me)) root->AI()->DoAction(0);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!CanAIAttack(attacker) || phase == 0 || phase == 2) { damage = 0; return; }
            if (phase == 1)
            {
                uint32 floor = std::max(1u, me->CountPctFromMaxHealth(10));
                if (me->GetHealth() <= floor || damage >= me->GetHealth() - floor)
                { damage = me->GetHealth() > floor ? me->GetHealth() - floor : 0; DoAction(1); }
            }
        }
        void DoAction(int32 action) OVERRIDE
        {
            Player* player = Skullcrusher::Owner(me);
            if (!player) return;
            if (action == 1 && phase == 1)
            {
                phase = 2; me->AttackStop(); me->GetMotionMaster()->Clear(); me->CastSpell(me, 93835, true);
                for (uint64 guid : allies) if (Creature* ally = ObjectAccessor::GetCreature(*me, guid)) ally->AI()->DoAction(0);
                if (Creature* signal = Spawn(player->GetTeam() == ALLIANCE ? 50653 : 50655, {-5243.42f, -4831.88f, 444.656f, 1.371f})) horn = signal->GetGUID();
                else { EnterEvadeMode(); return; }
                hornDeadline = 60000;
                me->MonsterWhisper(player->GetTeam() == ALLIANCE ? "Blow the Wildhammer horn to call reinforcements!" : "Play the Dragonmaw drums to call reinforcements!", player, true);
            }
            else if (action == 2 && phase == 2)
            {
                phase = 3; me->RemoveAurasDueToSpell(93835);
                for (uint64 guid : allies) if (Creature* ally = ObjectAccessor::GetCreature(*me, guid)) ally->AI()->DoAction(1);
                for (uint32 i = 0; i < 6; ++i)
                    if (Creature* reinforcement = Spawn(player->GetTeam() == ALLIANCE ? 50603 : 50600,
                        {-5258.0f + i * 3.0f, -4840.0f, 445.0f, 1.5f})) reinforcement->AI()->AttackStart(me);
                if (Creature* tank = ObjectAccessor::GetCreature(*me, allies[0])) AttackStart(tank);
            }
        }
        void StartBattle(Player* player)
        {
            uint32 entries[3] = {player->GetTeam() == ALLIANCE ? 46895u : 46897u,
                player->GetTeam() == ALLIANCE ? 46892u : 46893u, player->GetTeam() == ALLIANCE ? 46885u : 47039u};
            for (uint32 i = 0; i < 3; ++i)
            {
                Creature* ally = Spawn(entries[i], {-5254.0f + i * 5.0f, -4836.0f, 444.8f, 1.4f});
                if (!ally) { EnterEvadeMode(); return; }
                allies[i] = ally->GetGUID();
            }
            phase = 1; me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE); me->CastSpell(me, 93822, true);
            for (uint64 guid : allies) if (Creature* ally = ObjectAccessor::GetCreature(*me, guid)) ally->AI()->AttackStart(me);
            if (Creature* tank = ObjectAccessor::GetCreature(*me, allies[0])) { me->AddThreat(tank, 1000000.0f); AttackStart(tank); }
        }
        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            phase = 4;
            if (Player* player = Skullcrusher::Owner(me)) if (Skullcrusher::Active(player)) player->KilledMonsterCredit(46732);
            if (Creature* root = Skullcrusher::Controller(me)) root->AI()->DoAction(3);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Skullcrusher::Owner(me);
            if (!Skullcrusher::Active(player)) { EnterEvadeMode(); return; }
            if (!phase)
            {
                if (me->IsWithinDistInMap(player, 40.0f) && !player->IsFlying() && !player->GetVehicleBase()) StartBattle(player);
                return;
            }
            if (phase == 2)
            {
                if (hornDeadline <= diff) EnterEvadeMode(); else hornDeadline -= diff;
                return;
            }
            if (!altars && me->HealthBelowPct(85))
            {
                altars = true;
                struct Altar { uint32 entry; float x, y, z; };
                Altar const points[] = {{50635,-5269.35f,-4824.57f,445.686f},{50636,-5232.41f,-4847.03f,445.517f},
                    {50638,-5248.51f,-4806.79f,445.585f},{50640,-5226.59f,-4820.46f,445.630f},{50643,-5258.73f,-4848.63f,445.603f}};
                for (Altar const& a : points) if (!Spawn(a.entry, {a.x,a.y,a.z,0})) { EnterEvadeMode(); return; }
                me->MonsterWhisper("The altars awaken. Invoke their powers, and avoid the shadow altar!", player, true);
            }
            if (!me->GetVictim() || !CanAIAttack(me->GetVictim()))
            {
                me->AttackStop();
                for (uint64 guid : allies)
                    if (Creature* ally = ObjectAccessor::GetCreature(*me, guid)) if (!ally->AI()->GetData(1)) { AttackStart(ally); break; }
                if (!me->GetVictim()) AttackStart(player);
            }
            if (me->HasUnitState(UNIT_STATE_CASTING)) return;
            if (fist <= diff)
            {
                std::vector<Creature*> standing;
                for (uint64 guid : allies) if (Creature* ally = ObjectAccessor::GetCreature(*me, guid)) if (!ally->AI()->GetData(1)) standing.push_back(ally);
                if (!standing.empty()) me->CastSpell(standing[urand(0, standing.size() - 1)], 93764, false);
                fist = 20000;
            }
            else fist -= diff;
            if (pound <= diff) { me->CastSpell(me, 93767, false); pound = 18000; } else pound -= diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_skullcrusher_scene_actor : public CreatureScript
{
public:
    npc_skullcrusher_scene_actor() : CreatureScript("npc_skullcrusher_scene_actor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Skullcrusher::Owner(me) == player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setActive(true); me->SetReactState(REACT_PASSIVE); me->setFaction(35);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_skullcrusher_finale : public CreatureScript
{
public:
    npc_skullcrusher_finale() : CreatureScript("npc_skullcrusher_finale") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        uint64 boss = 0, cho = 0, giant = 0, mirror = 0;
        uint32 stage = 0, timer = 1500, age = 0;
        bool finished = false, rooted = false, view = false;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 99 && !finished ? 1 : 0; }
        uint64 GetGUID(int32 id = 0) const OVERRIDE { return id == 1 ? boss : 0; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Skullcrusher::Owner(me) == player; }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        Creature* Actor(uint64 guid) { return ObjectAccessor::GetCreature(*me, guid); }
        Creature* Spawn(uint32 entry, Position const& position) { return me->SummonCreature(entry, position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN); }
        void RestoreView(Player* player)
        {
            if (!player) return;
            if (view && player->GetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT) == me->GetGUID())
            { player->SetViewpoint(me, false); player->SetSeer(player); }
            view = false;
            if (rooted) player->SetControlled(false, UNIT_STATE_ROOT);
            rooted = false; player->UpdateObjectVisibility();
        }
        void Cleanup()
        {
            if (finished) return;
            finished = true; Player* player = Skullcrusher::Owner(me); RestoreView(player);
            if (player)
                for (uint64 guid : summons)
                    for (uint32 spell : Skullcrusher::Buffs) player->RemoveAurasDueToSpell(spell, guid);
            summons.DespawnAll(); me->DespawnOrUnsummon(1);
        }
        void FinishScene()
        {
            Player* player = Skullcrusher::Owner(me);
            RestoreView(player);
            if (!Skullcrusher::Active(player)) { Cleanup(); return; }
            player->NearTeleportTo(Skullcrusher::Landing.GetPositionX(), Skullcrusher::Landing.GetPositionY(), Skullcrusher::Landing.GetPositionZ(), Skullcrusher::Landing.GetOrientation());
            stage = 6; timer = 10000;
        }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            Player* player = Skullcrusher::Owner(me);
            if (!Skullcrusher::Active(player)) { Cleanup(); return; }
            me->setActive(true); me->SetReactState(REACT_PASSIVE); me->setFaction(35);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            if (player->GetQuestObjectiveCounter(Skullcrusher::BackhandObjective(player)))
            {
                Creature* enemy = Spawn(46732, Skullcrusher::Altar);
                if (enemy) { boss = enemy->GetGUID(); stage = 10; } else Cleanup();
                return;
            }
            Creature* speaker = Spawn(46900, {-5248.0f,-4815.0f,445.0f,4.7f});
            Creature* gronn = Spawn(46899, {-5261.0f,-4830.0f,445.0f,0.0f});
            Creature* image = Spawn(46905, *player);
            if (!speaker || !gronn || !image) { Cleanup(); return; }
            cho = speaker->GetGUID(); giant = gronn->GetGUID(); mirror = image->GetGUID();
            me->SetFacingToObject(speaker);
            player->CastSpell(image, 45204, true);
            player->SetControlled(true, UNIT_STATE_ROOT); rooted = true;
            me->SetCanFly(true); me->SetDisableGravity(true);
            player->SetSeer(me); player->UpdateVisibilityOf(me); player->SetViewpoint(me, true);
            if (player->GetViewpoint() != me) { player->SetSeer(player); Cleanup(); return; }
            view = true; player->SetSeer(me); player->UpdateObjectVisibility();
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (!action) Cleanup();
            else if (action == 3) { stage = 11; timer = 8000; }
        }
        void Unsummoned() OVERRIDE { Cleanup(); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished) return;
            age += diff; Player* player = Skullcrusher::Owner(me);
            bool complete = player && player->GetQuestStatus(Skullcrusher::Quest(player)) == QUEST_STATUS_COMPLETE;
            if ((!Skullcrusher::Active(player) && !(stage == 11 && player && player->IsInWorld() && player->IsAlive())) ||
                !player || player->GetMapId() != me->GetMapId() || !me->IsWithinDistInMap(player, 350.0f) || age > 900000)
            { Cleanup(); return; }
            if (stage < 6 && (player->IsInCombat() || player->GetExactDist(&Skullcrusher::Altar) > 40.0f)) { Cleanup(); return; }
            if (stage == 6)
            {
                if (!player->IsBeingTeleportedNear() && player->GetExactDist(&Skullcrusher::Landing) <= 5.0f)
                {
                    player->KilledMonsterCredit(46967);
                    for (uint64 guid : {cho, giant, mirror}) if (Creature* actor = Actor(guid)) actor->DespawnOrUnsummon(1);
                    Creature* enemy = Spawn(46732, Skullcrusher::Altar);
                    if (!enemy) { Cleanup(); return; }
                    boss = enemy->GetGUID(); stage = 10;
                }
                else if (timer <= diff) Cleanup(); else timer -= diff;
                return;
            }
            if (view && age > 2500 && (player->GetViewpoint() != me || player->m_seer != me))
            { if (player->GetViewpoint() == me) FinishScene(); else Cleanup(); return; }
            if (stage == 10) { if (complete) Cleanup(); return; }
            if (timer > diff) { timer -= diff; return; }
            if (stage == 11) { Cleanup(); return; }
            if (stage < 4)
            {
                Creature* speaker = Actor(cho); if (!speaker) { Cleanup(); return; }
                timer = sCreatureTextMgr->SendChat(speaker, stage++, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER) + 750;
                return;
            }
            if (stage == 4)
            {
                Creature* image = Actor(mirror); if (!image) { Cleanup(); return; }
                if (Creature* gronn = Actor(giant)) { gronn->SetFacingToObject(image); gronn->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED); }
                image->GetMotionMaster()->MoveJump(Skullcrusher::Landing.GetPositionX(), Skullcrusher::Landing.GetPositionY(), Skullcrusher::Landing.GetPositionZ(), 35.0f, 30.0f, 1);
                Movement::MoveSplineInit camera(me);
                camera.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
                camera.Path().push_back(G3D::Vector3(-5248.0f,-4760.0f,490.0f));
                camera.Path().push_back(G3D::Vector3(-5246.2f,-4678.0f,391.0f));
                camera.SetFly(); camera.SetSmooth(); camera.SetWalk(false); camera.SetVelocity(35.0f);
                timer = std::max(6500u, uint32(camera.Launch()+500)); stage = 5;
            }
            else FinishScene();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_hammer_finale : public CreatureScript
{
public:
    npc_twilight_hammer_finale() : CreatureScript("npc_twilight_hammer_finale") { }
    void Start(Player* player, Creature* hammer)
    {
        if (!Skullcrusher::Active(player) || player->IsInCombat() || player->IsFlying() || player->GetVehicleBase() || player->GetTransport() ||
            player->HasUnitState(UNIT_STATE_ROOT) || player->GetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT) || Skullcrusher::Controller(player) ||
            !hammer->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !hammer->IsWithinLOSInMap(player) || !hammer->IsPhased(player)) return;
        player->SummonCreature(46904, -5240.0f,-4848.0f,451.0f,1.3f,TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 905000);
    }
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == Skullcrusher::Quest(player)) Start(player,creature);
        return false;
    }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->PrepareQuestMenu(creature->GetGUID());
        player->PlayerTalkClass->GetGossipMenu().SetMenuId(27787);
        if (Skullcrusher::Active(player)) player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I'm ready to face Skullcrusher.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID()); return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF+1 && player->PlayerTalkClass->GetGossipMenu().GetMenuId()==27787)
        { player->CLOSE_GOSSIP_MENU(); Start(player,creature); }
        return true;
    }
};

class spell_skullcrusher_owned_area : public SpellScriptLoader
{
public:
    spell_skullcrusher_owned_area() : SpellScriptLoader("spell_skullcrusher_owned_area") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Load() OVERRIDE { return GetCaster()->ToCreature() && Skullcrusher::Personal(GetCaster()->ToCreature()); }
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* caster = GetCaster()->ToCreature(); Player* player = caster ? Skullcrusher::Owner(caster) : nullptr;
            targets.remove_if([player,this](WorldObject* object)
            {
                Unit* unit = object->ToUnit(); if (!player || !unit) return true;
                if (unit->GetCharmerOrOwnerPlayerOrPlayerItself() == player) return false;
                Creature* ally = unit->ToCreature();
                return GetSpellInfo()->Id == 93797 || !ally || (!Skullcrusher::Helper(ally->GetEntry()) && !Skullcrusher::Reinforcement(ally->GetEntry())) || Skullcrusher::Owner(ally)!=player || ally->AI()->GetData(1);
            });
        }
        void Register() OVERRIDE
        {
            SpellInfo const* spell = sSpellMgr->GetSpellInfo(m_scriptSpellId); if (!spell) return;
            for (uint8 i=0;i<MAX_SPELL_EFFECTS;++i)
                for (Targets target : {TARGET_UNIT_SRC_AREA_ENTRY,TARGET_UNIT_SRC_AREA_ENEMY,TARGET_UNIT_DEST_AREA_ENEMY,TARGET_UNIT_SRC_AREA_ALLY})
                    if (spell->Effects[i].TargetA.GetTarget()==target || spell->Effects[i].TargetB.GetTarget()==target)
                        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter,SpellEffIndex(i),target);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_skullcrusher_revive : public SpellScriptLoader
{
public:
    spell_skullcrusher_revive() : SpellScriptLoader("spell_skullcrusher_revive") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player=GetCaster()->ToPlayer(); Creature* ally=GetExplTargetUnit()?GetExplTargetUnit()->ToCreature():nullptr;
            Creature* boss=ally?Skullcrusher::Boss(ally):nullptr;
            return ally && Skullcrusher::Helper(ally->GetEntry()) && Skullcrusher::Close(player,ally) && ally->AI()->GetData(1) &&
                boss && boss->AI()->GetData(1)!=2 ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_BAD_TARGETS;
        }
        void Revive() { if (Creature* ally=GetHitCreature()) ally->AI()->DoAction(1); }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); AfterHit += SpellHitFn(Script::Revive); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class player_skullcrusher_cleanup : public PlayerScript
{
public:
    player_skullcrusher_cleanup() : PlayerScript("player_skullcrusher_cleanup") { }
    void OnLogout(Player* player) OVERRIDE { if (Creature* root=Skullcrusher::Controller(player)) root->AI()->DoAction(0); }
};

void AddSC_twilight_highlands_skullcrusher()
{
    new npc_skullcrusher_ally(); new npc_skullcrusher_prop(); new npc_skullcrusher_finale_boss();
    new npc_skullcrusher_scene_actor(); new npc_skullcrusher_finale(); new npc_twilight_hammer_finale();
    new spell_skullcrusher_owned_area(); new spell_skullcrusher_revive(); new player_skullcrusher_cleanup();
}
