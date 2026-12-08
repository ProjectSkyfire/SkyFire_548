/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "MotionMaster.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include <list>
#include <vector>

namespace
{
    uint32 const QuestAxis = 26868;
    uint32 const Representative = 44262;
    uint32 const Pheromones = 82799;
}

class npc_axis_of_awful_actor : public CreatureScript
{
public:
    npc_axis_of_awful_actor() : CreatureScript("npc_axis_of_awful_actor") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 timer = 0;
        bool active = false;
        bool ending = false;
        std::vector<uint64> attackers;

        void ReleaseAttackers()
        {
            std::vector<uint64> actors;
            actors.swap(attackers);
            for (uint64 guid : actors)
                if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                    actor->AI()->EnterEvadeMode();
        }
        void Reset() override
        {
            ReleaseAttackers();
            active = ending = false;
            owner = 0;
            timer = 0;
            me->SetReactState(REACT_PASSIVE);
            me->setFaction(me->GetCreatureTemplate()->faction_A);
            me->SetUInt32Value(UNIT_FIELD_FLAGS, me->GetCreatureTemplate()->unit_flags);
            me->SetFullHealth();
            me->RemoveAurasDueToSpell(Pheromones);
        }
        uint32 GetData(uint32) const override { return active || ending ? 1 : 0; }
        void SetGUID(uint64 guid, int32) override { owner = guid; }
        void SetData(uint32, uint32 value) override { active = value != 0; }

        void DoAction(int32 action) override
        {
            if (action != 1 || active || ending || me->GetEntry() != Representative) return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || player->GetQuestStatus(QuestAxis) != QUEST_STATUS_INCOMPLETE ||
                !player->HasAura(82788) || !me->IsWithinDistInMap(player, 40.0f)) return;
            std::list<Creature*> actors;
            GetCreatureListWithEntryInGrid(actors, me, 44263, 15.0f);
            GetCreatureListWithEntryInGrid(actors, me, 44264, 15.0f);
            for (Creature* actor : actors)
                if (actor->IsAlive() && !actor->IsInCombat()) attackers.push_back(actor->GetGUID());
            if (attackers.empty()) return;

            active = true;
            timer = 12000;
            // These native factions explicitly list each other as enemies.
            me->setFaction(1848);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetReactState(REACT_AGGRESSIVE);
            for (uint64 guid : attackers)
                if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                {
                    actor->AI()->SetData(1, 1);
                    actor->setFaction(1965);
                    actor->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    actor->SetReactState(REACT_AGGRESSIVE);
                    actor->AI()->AttackStart(me);
                    if (!me->GetVictim()) AttackStart(actor);
                }
            player->KilledMonsterCredit(44266, me->GetGUID());
        }
        void DamageTaken(Unit*, uint32& damage) override
        {
            // Keep the brief scripted brawl alive until its escape/reset phase.
            if (active && damage >= me->GetHealth()) damage = me->GetHealth() - 1;
        }
        void UpdateAI(uint32 diff) override
        {
            if (!active) return;
            if (me->GetEntry() == Representative)
            {
                if (timer <= diff)
                {
                    ReleaseAttackers();
                    active = false;
                    ending = true;
                    me->AttackStop();
                    me->CombatStop(true);
                    me->DeleteThreatList();
                    me->SetReactState(REACT_PASSIVE);
                    me->RemoveAurasDueToSpell(Pheromones);
                    me->SetWalk(false);
                    me->GetMotionMaster()->MovePoint(1, me->GetHomePosition().GetPositionX() + 15.0f,
                        me->GetHomePosition().GetPositionY(), me->GetHomePosition().GetPositionZ());
                    me->SetRespawnDelay(30);
                    me->DespawnOrUnsummon(4000);
                    return;
                }
                timer -= diff;
            }
            if (UpdateVictim()) DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const override { return new AI(creature); }
};

class spell_axis_of_awful_pheromones : public SpellScriptLoader
{
public:
    spell_axis_of_awful_pheromones() : SpellScriptLoader("spell_axis_of_awful_pheromones") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        Creature* FindTarget() { return GetCaster()->FindNearestCreature(Representative, 30.0f, true); }
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            Creature* target = FindTarget();
            if (!player || !player->IsAlive() || player->GetQuestStatus(QuestAxis) != QUEST_STATUS_INCOMPLETE ||
                !player->HasAura(82788) || !target || !player->IsWithinLOSInMap(target) || target->AI()->GetData(1))
                return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Select(WorldObject*& target) { target = FindTarget(); }
        void Hit()
        {
            Creature* target = GetHitCreature();
            Player* player = GetCaster()->ToPlayer();
            if (!target || target->GetEntry() != Representative || !player) return;
            target->AI()->SetGUID(player->GetGUID(), 1);
            target->AI()->DoAction(1);
        }
        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::Select, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
            AfterHit += SpellHitFn(Script::Hit);
        }
    };
    SpellScript* GetSpellScript() const override { return new Script(); }
};

void AddSC_quest_axis_of_awful()
{
    new npc_axis_of_awful_actor();
    new spell_axis_of_awful_pheromones();
}
