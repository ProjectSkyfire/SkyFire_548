/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "GameObject.h"
#include "Map.h"
#include "Player.h"

#include <vector>

namespace
{
    uint32 const Greench = 54499;
    uint32 const Metzen = 15664;
    uint32 const StolenTreats = 17662;
    uint32 const RescueWindow = 5 * MINUTE * IN_MILLISECONDS;
    uint32 const MetzenFreedText = 900513;

    enum Actions { CaptureMetzen = 1, FreeMetzen = 2 };
    enum Data { MetzenIsFree = 1 };
    enum Events { Cleave = 1, ShrinkHeart, Snowman, Tree, Crush };

    uint32 GetDaily(Player const* player)
    {
        return player->GetTeam() == ALLIANCE ? 7043 : 6983;
    }

    bool CanRescue(Player const* player)
    {
        return player->IsAlive() && player->GetQuestStatus(GetDaily(player)) == QUEST_STATUS_INCOMPLETE;
    }
}

class npc_winter_veil_metzen : public CreatureScript
{
public:
    npc_winter_veil_metzen() : CreatureScript("npc_winter_veil_metzen") { }

    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            _freeFor = 0;
            me->SetReactState(REACT_PASSIVE);
        }

        void DoAction(int32 action) override
        {
            _freeFor = action == FreeMetzen ? RescueWindow : 0;
        }

        uint32 GetData(uint32 type) const override
        {
            return type == MetzenIsFree && _freeFor ? 1 : 0;
        }

        void UpdateAI(uint32 diff) override
        {
            _freeFor = _freeFor > diff ? _freeFor - diff : 0;
        }

    private:
        uint32 _freeFor = 0;
    };

    CreatureAI* GetAI(Creature* creature) const override { return new AI(creature); }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PlayerTalkClass->ClearMenus();
        bool const freed = creature->AI()->GetData(MetzenIsFree) != 0;
        if (freed && CanRescue(player))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "You're free, Metzen. The bad greench can't hurt you anymore.",
                GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        player->SEND_GOSSIP_MENU(freed ? MetzenFreedText : 8076, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (sender == GOSSIP_SENDER_MAIN && action == GOSSIP_ACTION_INFO_DEF + 1
            && creature->AI()->GetData(MetzenIsFree) && CanRescue(player)
            && !creature->FindNearestCreature(Greench, 100.0f, true))
            player->KilledMonsterCredit(Metzen, creature->GetGUID());
        player->CLOSE_GOSSIP_MENU();
        return true;
    }
};

class go_winter_veil_stolen_treats : public GameObjectScript
{
public:
    go_winter_veil_stolen_treats() : GameObjectScript("go_winter_veil_stolen_treats") { }

    bool OnGossipHello(Player* player, GameObject* object) override
    {
        uint32 const quest = object->GetEntry() == 209497 ? 7043 : 6983;
        if (quest != GetDaily(player) || !CanRescue(player) || player->HasItemCount(StolenTreats, 1))
            return true;

        Creature* metzen = object->FindNearestCreature(Metzen, 100.0f, true);
        if (!metzen || !metzen->AI()->GetData(MetzenIsFree)
            || object->FindNearestCreature(Greench, 100.0f, true))
            return true;

        // The native create-item effect handles inventory errors and quest updates.
        player->CastSpell(player, 102781, true);
        return true;
    }
};

class npc_winter_veil_snowman : public CreatureScript
{
public:
    npc_winter_veil_snowman() : CreatureScript("npc_winter_veil_snowman") { }

    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void Reset() override
        {
            _castIn = 500;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }
        void UpdateAI(uint32 diff) override
        {
            if (!_castIn)
                return;
            if (_castIn > diff)
                _castIn -= diff;
            else
            {
                _castIn = 0;
                DoCastAOE(101907);
            }
        }
    private:
        uint32 _castIn = 0;
    };
    CreatureAI* GetAI(Creature* creature) const override { return new AI(creature); }
};

class npc_winter_veil_greench : public CreatureScript
{
public:
    npc_winter_veil_greench() : CreatureScript("npc_winter_veil_greench") { }

    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), _summons(me) { }

        void Reset() override
        {
            _events.Reset();
            _summons.DespawnAll();
            _tree = 0;
            for (uint64 guid : _treats)
                if (GameObject* object = me->GetMap()->GetGameObject(guid))
                    object->Delete();
            _treats.clear();
            if (Creature* metzen = me->FindNearestCreature(Metzen, 100.0f))
                metzen->AI()->DoAction(CaptureMetzen);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _events.ScheduleEvent(Cleave, 6000);
            _events.ScheduleEvent(ShrinkHeart, 16000);
            _events.ScheduleEvent(Snowman, 10000);
            _events.ScheduleEvent(Tree, 23000);
        }

        void JustSummoned(Creature* summon) override { _summons.Summon(summon); }

        void JustDied(Unit* /*killer*/) override
        {
            _events.Reset();
            _summons.DespawnAll();
            if (Creature* metzen = me->FindNearestCreature(Metzen, 100.0f))
            {
                metzen->AI()->DoAction(FreeMetzen);
                // Separate faction objects preserve quest sparkle and eligibility.
                struct TreatSpawn { uint32 Entry; float X; float Y; float Z; };
                TreatSpawn const spawns[] = {
                    {209497, 225.609f, -259.333f, 145.006f},
                    {209497, 232.154f, -266.674f, 145.929f},
                    {209497, 224.170f, -278.483f, 146.675f},
                    {209506, 226.833f, -263.111f, 145.776f},
                    {209506, 226.441f, -280.302f, 146.928f},
                    {209506, 228.601f, -270.087f, 146.318f}
                };
                for (TreatSpawn const& spawn : spawns)
                    if (GameObject* object = metzen->SummonGameObject(spawn.Entry, spawn.X, spawn.Y, spawn.Z,
                        0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 5 * MINUTE))
                        _treats.push_back(object->GetGUID());
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;
            if (me->GetDistance2d(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY()) > 100.0f)
            {
                EnterEvadeMode();
                return;
            }

            _events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 event = _events.ExecuteEvent())
                switch (event)
                {
                    case Cleave:
                        DoCastVictim(40504);
                        _events.ScheduleEvent(Cleave, 8000);
                        break;
                    case ShrinkHeart:
                        DoCastAOE(101873);
                        _events.ScheduleEvent(ShrinkHeart, 25000);
                        break;
                    case Snowman:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                            me->SummonCreature(54523, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                                0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 10000);
                        _events.ScheduleEvent(Snowman, 18000);
                        break;
                    case Tree:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true))
                            if (Creature* tree = me->SummonCreature(54519, target->GetPositionX(), target->GetPositionY(),
                                target->GetPositionZ(), 0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 10000))
                            {
                                tree->SetReactState(REACT_PASSIVE);
                                _tree = tree->GetGUID();
                                _events.ScheduleEvent(Crush, 3000);
                            }
                        _events.ScheduleEvent(Tree, 25000);
                        break;
                    case Crush:
                        if (Creature* tree = me->GetMap()->GetCreature(_tree))
                            me->CastSpell(tree->GetPositionX(), tree->GetPositionY(), tree->GetPositionZ(), 101885, false);
                        _tree = 0;
                        break;
                }
            DoMeleeAttackIfReady();
        }

    private:
        EventMap _events;
        SummonList _summons;
        std::vector<uint64> _treats;
        uint64 _tree = 0;
    };
    CreatureAI* GetAI(Creature* creature) const override { return new AI(creature); }
};

void AddSC_winter_veil()
{
    new npc_winter_veil_greench();
    new npc_winter_veil_metzen();
    new npc_winter_veil_snowman();
    new go_winter_veil_stolen_treats();
}
