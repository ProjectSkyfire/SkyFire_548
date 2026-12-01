/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "DraconicMending.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellScript.h"
#include "SpellInfo.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "Map.h"
#include "QuestDef.h"
#include <cmath>
#include <vector>

namespace
{
    uint32 const QuestMending = 27505;
    uint32 const QuestSeeds = 27506;
    uint32 const Mender = 45746;
    uint32 const Wyrmkiller = 45748;
    uint32 const WoundedAura = 85352;
    uint32 const WoundedSleep = 85408;
    uint32 const MendingSpell = 85340;

    bool IsWoundedDragon(uint32 entry)
    {
        return entry == 45560 || entry == 45857 || entry == 45866;
    }

    bool IsSeedTarget(uint32 entry)
    {
        return IsWoundedDragon(entry) || entry == Mender || entry == Wyrmkiller || entry == 45788 || entry == 45503;
    }

    std::list<Player*> QuestPlayers(Creature* creature, float range)
    {
        std::list<Player*> players;
        GetPlayerListInGrid(players, creature, range);
        players.remove_if([creature, range](Player* player)
        {
            return !player->IsAlive() || player->GetQuestStatus(QuestMending) != QUEST_STATUS_INCOMPLETE ||
                !creature->IsWithinDistInMap(player, range) || !creature->IsPhased(player);
        });
        return players;
    }
}

class npc_vermillion_lirastrasza_intro : public CreatureScript
{
public:
    npc_vermillion_lirastrasza_intro() : CreatureScript("npc_vermillion_lirastrasza_intro") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void MoveInLineOfSight(Unit* unit) OVERRIDE
        {
            Player* player = unit ? unit->ToPlayer() : nullptr;
            if (!player || !player->IsAlive() || !me->IsWithinDistInMap(player, 20.0f) ||
                !me->IsPhased(player) || !me->IsWithinLOSInMap(player))
                return;
            // The client credit spell targets a summoner; this actor is a permanent world spawn.
            if (player->GetQuestStatus(27485) == QUEST_STATUS_INCOMPLETE ||
                player->GetQuestStatus(27486) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(45708);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_vermillion_wounded_dragon : public CreatureScript
{
public:
    npc_vermillion_wounded_dragon() : CreatureScript("npc_vermillion_wounded_dragon") { }

    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }

        std::vector<ObjectGuid> menders;
        std::vector<ObjectGuid> attackers;
        Skyfire::DraconicMending::Encounter progress;
        uint32 tick = 1000;
        uint32 wave = 15000;
        bool active = false;
        bool leaving = false;

        void Cleanup()
        {
            // Leave dead summons long enough for Ruby Seeds; their corpse timer removes them.
            for (auto const& list : {menders, attackers})
                for (ObjectGuid guid : list)
                    if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                        if (summon->IsAlive())
                            summon->DespawnOrUnsummon();
            menders.clear();
            attackers.clear();
        }

        void Reset() OVERRIDE
        {
            Cleanup();
            active = leaving = false;
            tick = 1000;
            wave = 15000;
            progress = Skyfire::DraconicMending::Encounter();
            me->setRegeneratingHealth(false);
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(false);
            me->SetDisableGravity(false);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetHealth(me->CountPctFromMaxHealth(25));
            me->CastSpell(me, WoundedAura, true);
            me->CastSpell(me, WoundedSleep, true);
        }

        void EnterEvadeMode() OVERRIDE { }
        void JustDied(Unit* /*killer*/) OVERRIDE { Cleanup(); }

        void Start()
        {
            active = true;
            for (uint32 i = 0; i < 5; ++i)
            {
                float angle = float(i) * 1.256637f;
                float x = me->GetPositionX() + std::cos(angle) * 10.0f;
                float y = me->GetPositionY() + std::sin(angle) * 10.0f;
                float z = me->GetPositionZ();
                me->UpdateAllowedPositionZ(x, y, z);
                if (Creature* mender = me->SummonCreature(Mender, x, y, z, angle + 3.141593f,
                    TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                {
                    menders.push_back(mender->GetGUID());
                    mender->SetReactState(REACT_PASSIVE);
                    mender->AI()->SetGUID(me->GetGUID());
                }
            }
        }

        std::vector<Creature*> LivingMenders()
        {
            std::vector<Creature*> result;
            for (ObjectGuid guid : menders)
                if (Creature* mender = ObjectAccessor::GetCreature(*me, guid))
                    if (mender->IsAlive())
                        result.push_back(mender);
            return result;
        }

        void SpawnWave(std::vector<Creature*> const& living)
        {
            uint32 alive = 0;
            for (ObjectGuid guid : attackers)
                if (Creature* attacker = ObjectAccessor::GetCreature(*me, guid))
                    if (attacker->IsAlive())
                        ++alive;
            for (uint32 i = 0; i < 2 && alive < 6 && !living.empty(); ++i, ++alive)
            {
                float angle = frand(0.0f, 6.283185f);
                float x = me->GetPositionX() + std::cos(angle) * 23.0f;
                float y = me->GetPositionY() + std::sin(angle) * 23.0f;
                float z = me->GetPositionZ();
                me->UpdateAllowedPositionZ(x, y, z);
                if (Creature* attacker = me->SummonCreature(Wyrmkiller, x, y, z, angle + 3.141593f,
                    TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                {
                    attackers.push_back(attacker->GetGUID());
                    attacker->AI()->AttackStart(living[urand(0, uint32(living.size() - 1))]);
                }
            }
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (leaving)
                return;
            if (tick > diff)
            {
                tick -= diff;
                return;
            }
            uint32 elapsed = 1000 + diff - tick;
            tick = 1000;
            auto players = QuestPlayers(me, 50.0f);
            if (!active)
            {
                if (!players.empty())
                    Start();
                return;
            }

            auto living = LivingMenders();
            auto result = progress.Update(elapsed, !players.empty(), me->HealthAbovePct(99), unsigned(living.size()));
            if (result == Skyfire::DraconicMending::Result::Recovered)
            {
                // Each surviving mender counts once, only for nearby players still on the quest.
                for (Player* player : players)
                    for (size_t i = 0; i < living.size() && player->GetQuestStatus(QuestMending) == QUEST_STATUS_INCOMPLETE; ++i)
                        player->KilledMonsterCredit(Mender);
                Cleanup();
                leaving = true;
                me->RemoveAurasDueToSpell(WoundedAura);
                me->RemoveAurasDueToSpell(WoundedSleep);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->GetMotionMaster()->MovePoint(1, me->GetPositionX() + 40.0f, me->GetPositionY(), me->GetPositionZ() + 50.0f);
                me->DespawnOrUnsummon(8000);
                return;
            }
            if (result != Skyfire::DraconicMending::Result::Running)
            {
                Reset();
                return;
            }
            if (wave <= elapsed)
            {
                SpawnWave(living);
                wave = 15000;
            }
            else
                wave -= elapsed;
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_vermillion_mender : public CreatureScript
{
public:
    npc_vermillion_mender() : CreatureScript("npc_vermillion_mender") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        ObjectGuid dragonGuid;
        uint32 check = 1000;
        void SetGUID(uint64 guid, int32 /*id*/ = 0) OVERRIDE { dragonGuid = guid; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 2000;
            Creature* dragon = ObjectAccessor::GetCreature(*me, dragonGuid);
            if (!dragon || !dragon->IsAlive())
                return;
            if (!me->IsNonMeleeSpellCasted(false))
                DoCast(dragon, MendingSpell);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_vermillion_wyrmkiller : public CreatureScript
{
public:
    npc_vermillion_wyrmkiller() : CreatureScript("npc_vermillion_wyrmkiller") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 breath = 6000;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
                return;
            if (breath <= diff)
            {
                DoCastVictim(85349);
                breath = 8000;
            }
            else
                breath -= diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_vermillion_ruby_seeds : public SpellScriptLoader
{
public:
    spell_vermillion_ruby_seeds() : SpellScriptLoader("spell_vermillion_ruby_seeds") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            Creature* corpse = GetExplTargetUnit() ? GetExplTargetUnit()->ToCreature() : nullptr;
            if (!player || player->GetQuestStatus(QuestSeeds) != QUEST_STATUS_INCOMPLETE ||
                player->GetAreaId() != 5155 || !corpse || corpse->IsAlive() || !IsSeedTarget(corpse->GetEntry()) ||
                corpse->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Plant(SpellEffIndex /*effect*/)
        {
            if (Check() != SpellCastResult::SPELL_CAST_OK)
                return;
            Creature* corpse = GetHitCreature();
            Player* player = GetCaster()->ToPlayer();
            if (!corpse || corpse != GetExplTargetUnit())
                return;
            corpse->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            player->KilledMonsterCredit(45503);
            player->SummonCreature(45833, corpse->GetPositionX(), corpse->GetPositionY(), corpse->GetPositionZ(),
                corpse->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 30000);
            corpse->DespawnOrUnsummon(1000);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnEffectHitTarget += SpellEffectFn(Script::Plant, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

namespace Thundermar
{
    uint32 const DrakeQuest = 28280;
    uint32 const RiderQuest = 28281;
    uint32 const NarkrallQuest = 28282;
    uint32 const Narkrall = 48257;
    uint32 const Torth = 48256;
    uint32 const Drake = 48197;
    uint32 const Skyclaw = 48194;
    uint32 const Dropper = 89557;
    Position const Landing = { -3201.64f, -5013.49f, 120.515f, 3.14f };

    std::list<Player*> Participants(Creature* creature, float range)
    {
        std::list<Player*> players;
        GetPlayerListInGrid(players, creature, range);
        players.remove_if([creature, range](Player* player)
        {
            return !player->IsAlive() || player->GetQuestStatus(NarkrallQuest) != QUEST_STATUS_INCOMPLETE ||
                !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, range);
        });
        return players;
    }
}

class npc_thundermar_colin : public CreatureScript
{
public:
    npc_thundermar_colin() : CreatureScript("npc_thundermar_colin") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        ObjectGuid bossGuid;
        ObjectGuid mountGuid;
        uint32 check = 1000;
        uint32 elapsed = 0;
        uint32 absent = 0;
        bool active = false;
        bool fighting = false;
        bool approaching = false;

        void Cleanup()
        {
            active = fighting = approaching = false;
            ObjectGuid boss = bossGuid;
            ObjectGuid mount = mountGuid;
            bossGuid = mountGuid = 0;
            if (Creature* creature = ObjectAccessor::GetCreature(*me, boss))
                if (creature->IsAlive())
                    creature->DespawnOrUnsummon();
            if (Creature* creature = ObjectAccessor::GetCreature(*me, mount))
                creature->DespawnOrUnsummon();
            if (me->IsAlive())
            {
                me->CombatStop(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetHealth(me->GetMaxHealth());
                me->GetMotionMaster()->MoveTargetedHome();
            }
        }
        void Reset() OVERRIDE
        {
            Cleanup();
            check = 1000;
            elapsed = absent = 0;
        }
        bool Start(Player* player)
        {
            if (active || !player->IsAlive() || player->GetQuestStatus(Thundermar::NarkrallQuest) != QUEST_STATUS_INCOMPLETE)
                return false;
            active = true;
            fighting = approaching = false;
            check = 1000;
            elapsed = absent = 0;
            Creature* mount = me->SummonCreature(Thundermar::Torth, -3280.0f, -5013.49f, 175.0f, 0.0f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 600000);
            Creature* boss = me->SummonCreature(Thundermar::Narkrall, -3280.0f, -5013.49f, 175.0f, 0.0f,
                TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 600000);
            if (mount) mountGuid = mount->GetGUID();
            if (boss) bossGuid = boss->GetGUID();
            if (!mount || !boss || !mount->GetVehicleKit())
            {
                Cleanup();
                return false;
            }
            mount->SetReactState(REACT_PASSIVE);
            mount->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            mount->SetCanFly(true);
            mount->SetDisableGravity(true);
            boss->SetReactState(REACT_PASSIVE);
            boss->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            boss->EnterVehicle(mount, 0);
            return true;
        }
        void DoAction(int32 /*action*/) OVERRIDE { Cleanup(); }
        void JustDied(Unit* /*killer*/) OVERRIDE { Cleanup(); }
        void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
        {
            // Keep the shared quest giver available during the assisted encounter.
            if (active && damage >= me->GetHealth())
                damage = me->GetHealth() - 1;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!active)
                return;
            if (check > diff) { check -= diff; return; }
            uint32 step = 1000 + diff - check;
            check = 1000;
            elapsed += step;
            auto players = Thundermar::Participants(me, 100.0f);
            absent = players.empty() ? absent + step : 0;
            Creature* boss = ObjectAccessor::GetCreature(*me, bossGuid);
            if (!boss || !boss->IsAlive() || absent >= 10000 || elapsed >= 600000)
            {
                Cleanup();
                return;
            }
            if (!fighting)
            {
                Creature* mount = ObjectAccessor::GetCreature(*me, mountGuid);
                if (!mount || !mount->IsAlive() || elapsed >= 30000)
                {
                    Cleanup();
                    return;
                }
                // Vehicle boarding is queued on the passenger's event processor.
                // Begin the approach only after the join event has completed.
                if (!approaching)
                {
                    if (boss->GetVehicleBase() != mount)
                    {
                        if (elapsed >= 5000)
                            Cleanup();
                        return;
                    }
                    approaching = true;
                    Talk(1);
                    mount->GetMotionMaster()->MoveLand(1, Thundermar::Landing);
                    return;
                }
                if (mount->GetDistance(Thundermar::Landing) > 4.0f || players.empty())
                    return;
                fighting = true;
                boss->ExitVehicle(&Thundermar::Landing);
                boss->SetCanFly(false);
                boss->SetDisableGravity(false);
                boss->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                boss->SetReactState(REACT_AGGRESSIVE);
                boss->AI()->AttackStart(players.front());
                me->SetReactState(REACT_AGGRESSIVE);
                AttackStart(boss);
                mount->GetMotionMaster()->MovePoint(2, -3280.0f, -5013.49f, 190.0f);
                mount->DespawnOrUnsummon(10000);
            }
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        if (AI* ai = CAST_AI(AI, creature->AI()))
            if (!ai->active && player->GetQuestStatus(Thundermar::NarkrallQuest) == QUEST_STATUS_INCOMPLETE)
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to fight him!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SendPreparedGossip(creature);
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->PlayerTalkClass->SendCloseGossip();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            if (AI* ai = CAST_AI(AI, creature->AI()))
                ai->Start(player);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_thundermar_narkrall : public CreatureScript
{
public:
    npc_thundermar_narkrall() : CreatureScript("npc_thundermar_narkrall") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        EventMap events;
        void Reset() OVERRIDE { events.Reset(); }
        void EnterCombat(Unit* /*who*/) OVERRIDE
        {
            events.ScheduleEvent(1, 5000);
            events.ScheduleEvent(2, 8000);
            events.ScheduleEvent(3, 4000);
            events.ScheduleEvent(4, 12000);
        }
        void NotifyColin()
        {
            if (TempSummon* summon = me->ToTempSummon())
                if (Creature* colin = ObjectAccessor::GetCreature(*me, summon->GetSummonerGUID()))
                    colin->AI()->DoAction(1);
        }
        void EnterEvadeMode() OVERRIDE { NotifyColin(); }
        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            for (Player* player : Thundermar::Participants(me, 60.0f))
                player->KilledMonsterCredit(Thundermar::Narkrall);
            NotifyColin();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
                return;
            events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
            if (uint32 event = events.ExecuteEvent())
            {
                switch (event)
                {
                    case 1: DoCastVictim(13730); events.ScheduleEvent(1, 20000); break;
                    case 2: DoCastVictim(9080); events.ScheduleEvent(2, 12000); break;
                    case 3: DoCastVictim(57846); events.ScheduleEvent(3, 7000); break;
                    case 4: DoCastVictim(32736); events.ScheduleEvent(4, 14000); break;
                }
            }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_thundermar_assault_drake : public CreatureScript
{
public:
    npc_thundermar_assault_drake() : CreatureScript("npc_thundermar_assault_drake") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void JustDied(Unit* killer) OVERRIDE
        {
            Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!player || (player->GetQuestStatus(Thundermar::DrakeQuest) == QUEST_STATUS_NONE &&
                player->GetQuestStatus(Thundermar::RiderQuest) != QUEST_STATUS_INCOMPLETE))
                return;
            float x = me->GetPositionX();
            float y = me->GetPositionY();
            float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, me->GetPositionZ(), true, 250.0f);
            if (z <= INVALID_HEIGHT)
                return;
            if (Creature* rider = me->SummonCreature(Thundermar::Skyclaw, x, y, z, me->GetOrientation(),
                TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 180000))
                rider->AI()->AttackStart(player);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_thundermar_drake_dropper : public SpellScriptLoader
{
public:
    spell_thundermar_drake_dropper() : SpellScriptLoader("spell_thundermar_drake_dropper") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            Creature* target = GetExplTargetUnit() ? GetExplTargetUnit()->ToCreature() : nullptr;
            if (!player || player->GetQuestStatus(Thundermar::DrakeQuest) != QUEST_STATUS_INCOMPLETE ||
                !target || !target->IsAlive() || target->GetEntry() != Thundermar::Drake || !target->IsPhased(player))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_firebeard_douse_fire : public SpellScriptLoader
{
public:
    spell_firebeard_douse_fire() : SpellScriptLoader("spell_firebeard_douse_fire") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            return player && player->GetQuestStatus(27804) == QUEST_STATUS_INCOMPLETE ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }
        void Filter(std::list<WorldObject*>& targets)
        {
            targets.remove_if([](WorldObject* object)
            {
                Creature* fire = object->ToCreature();
                return !fire || fire->GetEntry() != 46849 || !fire->IsAlive() || !fire->HasAura(87252);
            });
        }
        void Douse(SpellEffIndex index)
        {
            PreventHitDefaultEffect(index);
            Player* player = GetCaster()->ToPlayer();
            Creature* fire = GetHitCreature();
            if (!player || player->GetQuestStatus(27804) != QUEST_STATUS_INCOMPLETE ||
                !fire || fire->GetEntry() != 46849 || !fire->HasAura(87252) || !fire->IsPhased(player))
                return;
            fire->RemoveAurasDueToSpell(87252);
            player->KilledMonsterCredit(46849);
            fire->DespawnOrUnsummon(100);
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
            OnEffectHitTarget += SpellEffectFn(Script::Douse, EFFECT_0, SPELL_EFFECT_REMOVE_AURA);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_firebeard_bucket_supplier : public CreatureScript
{
public:
    npc_firebeard_bucket_supplier() : CreatureScript("npc_firebeard_bucket_supplier") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 check = 3000;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (check > diff) { check -= diff; return; }
            check = 3000;
            std::list<Player*> players;
            GetPlayerListInGrid(players, me, 20.0f);
            for (Player* player : players)
                if (player->IsAlive() && me->IsPhased(player) &&
                    player->GetQuestStatus(27804) == QUEST_STATUS_INCOMPLETE &&
                    !player->HasItemCount(62508, 1, true))
                    player->AddItem(62508, 1);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

namespace Firebeard
{
    Player* Rider(Unit* unit)
    {
        if (!unit)
            return nullptr;
        Unit* mount = unit->GetVehicleBase() ? unit->GetVehicleBase() : unit;
        if ((mount->GetEntry() != 47225 && mount->GetEntry() != 47315 && mount->GetEntry() != 50425) || !mount->GetVehicleKit())
            return nullptr;
        Unit* passenger = mount->GetVehicleKit()->GetPassenger(1);
        return passenger ? passenger->ToPlayer() : nullptr;
    }

    void Return(Player* player)
    {
        player->ExitVehicle();
        player->NearTeleportTo(-4194.79f, -5608.74f, 24.30f, 1.52f);
    }
}

class npc_mullan_challenger : public CreatureScript
{
public:
    npc_mullan_challenger() : CreatureScript("npc_mullan_challenger") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 challenger = 0;
        bool defeated = false;
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Player* player = target ? target->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            return !defeated && challenger && player && player->GetGUID() == challenger;
        }
        void Reset() OVERRIDE
        {
            challenger = 0;
            defeated = false;
            me->RestoreFaction();
            me->SetReactState(REACT_DEFENSIVE);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }
        void Start(Player* player)
        {
            if (challenger != 0 || me->IsInCombat() || !player->IsAlive() ||
                player->GetQuestStatus(27810) != QUEST_STATUS_INCOMPLETE || !me->IsPhased(player))
                return;
            challenger = player->GetGUID();
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->setFaction(14);
            AttackStart(player);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (defeated || !player || player->GetGUID() != challenger || player->GetQuestStatus(27810) != QUEST_STATUS_INCOMPLETE)
            {
                damage = 0;
                return;
            }
            // Surrender before applying lethal damage, including a single high-level hit.
            if (damage >= me->GetHealth() || me->GetHealth() - damage <= me->CountPctFromMaxHealth(10))
            {
                damage = 0;
                defeated = true;
                me->CombatStop(true);
                me->DeleteThreatList();
                me->RestoreFaction();
                me->SetReactState(REACT_PASSIVE);
                player->KilledMonsterCredit(46813);
                me->DespawnOrUnsummon(5000);
            }
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            if (!challenger || defeated)
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, challenger);
            if (!player || !player->IsAlive() || player->GetQuestStatus(27810) != QUEST_STATUS_INCOMPLETE ||
                !me->IsPhased(player) || !me->IsWithinDistInMap(player, 40.0f))
            {
                EnterEvadeMode();
                return;
            }
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(27810) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I challenge you!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1)
            if (AI* ai = CAST_AI(AI, creature->AI()))
                ai->Start(player);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_mullan_rescue_gryphon : public CreatureScript
{
public:
    npc_mullan_rescue_gryphon() : CreatureScript("npc_mullan_rescue_gryphon") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool leaving = false;
        void Reset() OVERRIDE
        {
            leaving = false;
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(false);
            me->SetDisableGravity(false);
            if (me->GetEntry() == 46939)
            {
                me->setRegeneratingHealth(false);
                me->SetHealth(me->CountPctFromMaxHealth(20));
                me->SetStandState(UNIT_STAND_STATE_DEAD);
            }
        }
        bool Eligible(Player* player) const
        {
            return player && player->IsAlive() && me->IsPhased(player) && me->IsWithinDistInMap(player, 30.0f) &&
                player->GetQuestStatus(27811) == QUEST_STATUS_INCOMPLETE && player->HasItemCount(62592, 1);
        }
        bool Bound()
        {
            return me->FindNearestCreature(46975, 6.0f, true) != nullptr;
        }
        void Rescue(Player* player)
        {
            if (leaving || !Eligible(player) || (me->GetEntry() == 46969 && Bound()))
                return;
            leaving = true;
            player->KilledMonsterCredit(46968);
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetAnimTier(ANIM_TIER_FLY);
            me->GetMotionMaster()->MovePoint(1, me->GetPositionX() + 40.0f, me->GetPositionY() + 40.0f, me->GetPositionZ() + 45.0f);
            me->DespawnOrUnsummon(6000);
        }
        void HealReceived(Unit* healer, uint32& heal) OVERRIDE
        {
            if (me->GetEntry() == 46939 && uint64(me->GetHealth()) + heal > me->CountPctFromMaxHealth(25))
                Rescue(healer ? healer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr);
        }
        void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE { damage = 0; }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (AI* ai = CAST_AI(AI, creature->AI()))
            if (ai->Eligible(player) && !ai->leaving && creature->GetEntry() != 46939 && !ai->Bound())
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Let the gryphon smell the charred highland birch.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && creature->GetEntry() != 46939)
            if (AI* ai = CAST_AI(AI, creature->AI()))
                ai->Rescue(player);
        return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_mullan_trapper_binding : public CreatureScript
{
public:
    npc_mullan_trapper_binding() : CreatureScript("npc_mullan_trapper_binding") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void JustDied(Unit* killer) OVERRIDE
        {
            Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (Creature* gryphon = me->FindNearestCreature(46969, 6.0f, true))
                if (npc_mullan_rescue_gryphon::AI* ai = CAST_AI(npc_mullan_rescue_gryphon::AI, gryphon->AI()))
                    ai->Rescue(player);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_firebeard_injured_straggler : public CreatureScript
{
public:
    npc_firebeard_injured_straggler() : CreatureScript("npc_firebeard_injured_straggler") { }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(27813) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Leave this camp while you still can!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1 && creature->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP) &&
            player->GetQuestStatus(27813) == QUEST_STATUS_INCOMPLETE)
        {
            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            player->KilledMonsterCredit(46851);
            creature->DespawnOrUnsummon(1000);
        }
        return true;
    }
};

class npc_firebeard_assault_launcher : public CreatureScript
{
public:
    npc_firebeard_assault_launcher() : CreatureScript("npc_firebeard_assault_launcher") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            if (me->GetPositionZ() > 80.0f)
            {
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetAnimTier(ANIM_TIER_FLY);
            }
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (player->GetQuestStatus(27817) == QUEST_STATUS_INCOMPLETE && creature->GetPositionZ() < 60.0f)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I'm ready to join the attack.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        if (sender != GOSSIP_SENDER_MAIN || action != GOSSIP_ACTION_INFO_DEF + 1 || !player->IsAlive() || player->GetVehicleBase() ||
            player->GetQuestStatus(27817) != QUEST_STATUS_INCOMPLETE || creature->GetPositionZ() >= 60.0f)
            return true;
        uint32 entry = creature->GetEntry() == 47241 ? 47225 : creature->GetEntry() == 50426 ? 50425 : 47315;
        if (Creature* mount = player->SummonCreature(entry, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 900000))
            player->EnterVehicle(mount, 1);
        return true;
    }
};

class npc_firebeard_assault_mount : public CreatureScript
{
public:
    npc_firebeard_assault_mount() : CreatureScript("npc_firebeard_assault_mount") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        ObjectGuid owner = 0;
        uint32 check = 1000;
        uint32 boarding = 0;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || player->GetQuestStatus(27817) != QUEST_STATUS_INCOMPLETE)
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true);
            me->SetDisableGravity(false);
            me->CastSpell(me, 88110, true);
        }
        void PassengerBoarded(Unit* passenger, int8 seat, bool apply) OVERRIDE
        {
            if (Player* player = passenger->ToPlayer())
            {
                if (apply)
                {
                    if (player->GetGUID() != owner || seat != 1)
                        player->ExitVehicle();
                }
                else
                {
                    if (player->IsAlive())
                        player->CastSpell(player, 45472, true);
                    me->DespawnOrUnsummon(1000);
                }
            }
        }
        void DamageTaken(Unit* /*attacker*/, uint32& damage) OVERRIDE
        {
            if (me->HasAura(88027))
                damage /= 2;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            me->SetAnimTier(me->HasUnitMovementFlag(MOVEMENTFLAG_FLYING) ? ANIM_TIER_FLY : ANIM_TIER_GROUND);
            if (check > diff) { check -= diff; return; }
            check = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (player && player->IsAlive() && player->GetQuestStatus(27817) == QUEST_STATUS_COMPLETE && Firebeard::Rider(me) == player)
            {
                Firebeard::Return(player);
                me->DespawnOrUnsummon(1000);
                return;
            }
            if (!player || !player->IsAlive() || player->GetZoneId() != 4922 || player->GetQuestStatus(27817) != QUEST_STATUS_INCOMPLETE)
            {
                if (player && Firebeard::Rider(me) == player)
                    Firebeard::Return(player);
                me->DespawnOrUnsummon(1000);
                return;
            }
            if (Firebeard::Rider(me) != player && (boarding += 1000) >= 5000)
                me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_firebeard_assault_enemy : public CreatureScript
{
public:
    npc_firebeard_assault_enemy() : CreatureScript("npc_firebeard_assault_enemy") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 cast = 3000;
        uint64 challenger = 0;
        bool grounded = false;
        void Reset() OVERRIDE
        {
            cast = 3000;
            challenger = 0;
            grounded = false;
            if (me->GetPositionZ() > 80.0f)
            {
                me->SetCanFly(true);
                me->SetDisableGravity(true);
            }
        }
        void AttackStart(Unit* target) OVERRIDE { AttackStartNoMove(target); }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = Firebeard::Rider(attacker);
            if (grounded && attacker)
                player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
            if (!player || player->GetQuestStatus(27817) != QUEST_STATUS_INCOMPLETE ||
                (me->GetEntry() == 46839 && (player->GetReqKillOrCastCurrentCount(27817, 47199) < 12 ||
                (challenger != 0 && challenger != player->GetGUID()))))
            {
                damage = 0;
                return;
            }
            if (me->GetEntry() == 46839)
            {
                challenger = player->GetGUID();
                uint32 const threshold = me->CountPctFromMaxHealth(30);
                if (!grounded && (damage >= me->GetHealth() || me->GetHealth() - damage <= threshold))
                {
                    damage = me->GetHealth() > threshold ? me->GetHealth() - threshold : 0;
                    grounded = true;
                    me->InterruptNonMeleeSpells(true);
                    me->SetDisableGravity(false);
                    me->SetCanFly(false);
                    me->SetAnimTier(ANIM_TIER_GROUND);
                    player->ExitVehicle();
                    player->NearTeleportTo(me->GetPositionX() + 2.0f, me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                    me->CombatStop(true);
                    me->DeleteThreatList();
                    AttackStart(player);
                }
            }
        }
        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            // Native controlled-vehicle/player kills award credit once, before JustDied.
            if (me->GetEntry() == 46839)
                if (Player* player = ObjectAccessor::GetPlayer(*me, challenger))
                    if (player->GetQuestStatus(27817) == QUEST_STATUS_COMPLETE)
                        Firebeard::Return(player);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
                return;
            if (cast > diff) { cast -= diff; return; }
            cast = 5000;
            DoCastVictim(me->GetEntry() == 46839 ? (grounded ? 88255 : 88209) : 88106);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_firebeard_storm_hammer : public SpellScriptLoader
{
public:
    spell_firebeard_storm_hammer() : SpellScriptLoader("spell_firebeard_storm_hammer") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = Firebeard::Rider(GetCaster());
            Creature* target = GetExplTargetUnit() ? GetExplTargetUnit()->ToCreature() : nullptr;
            if (!player || player->GetQuestStatus(27817) != QUEST_STATUS_INCOMPLETE || !target || !target->IsAlive() ||
                (target->GetEntry() != 47199 && target->GetEntry() != 46839) || !target->IsPhased(player) ||
                (target->GetEntry() == 46839 && player->GetReqKillOrCastCurrentCount(27817, 47199) < 12))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_firebeard_storm_shield : public SpellScriptLoader
{
public:
    spell_firebeard_storm_shield() : SpellScriptLoader("spell_firebeard_storm_shield") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = Firebeard::Rider(GetCaster());
            return player && player->GetQuestStatus(27817) == QUEST_STATUS_INCOMPLETE ?
                SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }
        void LimitDuration()
        {
            if (Aura* aura = GetHitAura())
            {
                aura->SetMaxDuration(6000);
                aura->SetDuration(6000);
            }
        }
        void ShieldTarget(WorldObject*& target)
        {
            if (Player* player = Firebeard::Rider(GetCaster()))
                target = player->GetVehicleBase();
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::ShieldTarget, EFFECT_0, TARGET_UNIT_VEHICLE);
            AfterHit += SpellHitFn(Script::LimitDuration);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

void AddSC_twilight_highlands_intro();
void AddSC_twilight_highlands_traitors_bait();
void AddSC_twilight_highlands_highbank();
void AddSC_twilight_highlands_dailies();
void AddSC_twilight_highlands_horde_highbank();
void AddSC_twilight_highlands_krazzworks();
void AddSC_twilight_highlands_dunwald();
void AddSC_twilight_highlands_elementium();
void AddSC_twilight_highlands_isorath();
void AddSC_twilight_highlands_kirthaven();
void AddSC_twilight_highlands_crucible();
void AddSC_twilight_highlands_citadel();
void AddSC_twilight_highlands_vision();
void AddSC_twilight_highlands_assault();
void AddSC_twilight_highlands_skullcrusher();
void AddSC_twilight_highlands_grim_batol();
void AddSC_twilight_highlands_obsidian();
void AddSC_twilight_highlands_dragons();
void AddSC_twilight_highlands_gullet();
void AddSC_twilight_highlands_bait();

void AddSC_twilight_highlands()
{
    AddSC_twilight_highlands_intro();
    AddSC_twilight_highlands_traitors_bait();
    AddSC_twilight_highlands_highbank();
    AddSC_twilight_highlands_dailies();
    AddSC_twilight_highlands_horde_highbank();
    AddSC_twilight_highlands_krazzworks();
    AddSC_twilight_highlands_dunwald();
    AddSC_twilight_highlands_elementium();
    AddSC_twilight_highlands_isorath();
    AddSC_twilight_highlands_kirthaven();
    AddSC_twilight_highlands_crucible();
    AddSC_twilight_highlands_citadel();
    AddSC_twilight_highlands_vision();
    AddSC_twilight_highlands_assault();
    AddSC_twilight_highlands_skullcrusher();
    AddSC_twilight_highlands_grim_batol();
    AddSC_twilight_highlands_obsidian();
    AddSC_twilight_highlands_dragons();
    AddSC_twilight_highlands_gullet();
    AddSC_twilight_highlands_bait();
    new npc_vermillion_lirastrasza_intro();
    new npc_vermillion_wounded_dragon();
    new npc_vermillion_mender();
    new npc_vermillion_wyrmkiller();
    new spell_vermillion_ruby_seeds();
    new npc_thundermar_colin();
    new npc_thundermar_narkrall();
    new npc_thundermar_assault_drake();
    new spell_thundermar_drake_dropper();
    new spell_firebeard_douse_fire();
    new npc_firebeard_bucket_supplier();
    new npc_mullan_challenger();
    new npc_mullan_rescue_gryphon();
    new npc_mullan_trapper_binding();
    new npc_firebeard_injured_straggler();
    new npc_firebeard_assault_launcher();
    new npc_firebeard_assault_mount();
    new npc_firebeard_assault_enemy();
    new spell_firebeard_storm_hammer();
    new spell_firebeard_storm_shield();
}
