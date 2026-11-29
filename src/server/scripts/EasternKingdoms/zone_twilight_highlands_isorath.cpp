/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CombatAI.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "TemporarySummon.h"
#include "CreatureTextMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Group.h"
#include "QuestDef.h"
#include <array>
#include <cmath>
#include "Map.h"
#include "Vehicle.h"

namespace Isorath
{
    Player* Owner(Creature* creature)
    {
        TempSummon* summon = creature->ToTempSummon();
        return summon && summon->GetSummoner() ? summon->GetSummoner()->ToPlayer() : nullptr;
    }
    Creature* Owned(Player const* player, uint32 entry)
    {
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && summon->IsAlive() && summon->GetEntry() == entry)
                return summon;
        return nullptr;
    }
    bool Inside(Player const* player)
    {
        return player->GetMapId() == 0 && player->GetZoneId() == 4922 && player->GetPositionZ() < -70.0f &&
            player->GetDistance2d(-2664.59f, -4985.37f) < 200.0f;
    }
    bool Active(Player const* player, uint32 quest)
    {
        return player && player->IsAlive() && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE;
    }
    bool NeedsFlight(Player const* player)
    {
        return player->IsAlive() && !player->GetQuestRewardStatus(27380) && player->GetQuestStatus(27380) != QUEST_STATUS_COMPLETE &&
            (player->GetQuestStatus(27376) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(27376) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(27376));
    }
    bool NeedsNightmare(Player const* player)
    {
        return (player->GetQuestStatus(27377) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(27377)) &&
            player->GetQuestStatus(27378) != QUEST_STATUS_COMPLETE && !player->GetQuestRewardStatus(27378);
    }
    void ClearScene(Player* player)
    {
        for (uint32 spell : {89203u, 89204u, 89210u, 89444u, 89458u, 89470u, 89471u, 89487u, 89655u, 89656u, 89657u, 89658u, 89659u})
            player->RemoveAurasDueToSpell(spell);
    }
    void ClearAcid(Player* player)
    {
        for (uint32 spell : {90782u, 90803u, 90804u, 90805u})
            player->RemoveAurasDueToSpell(spell);
    }
    void Tell(Creature* creature, uint8 group, Player* player)
    {
        sCreatureTextMgr->SendChat(creature, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
    }
}

class npc_isorath_gryphon : public CreatureScript
{
public:
    npc_isorath_gryphon() : CreatureScript("npc_isorath_gryphon") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), started(false), falling(false), finished(false), timer(100000)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        bool started;
        bool falling;
        bool finished;
        uint32 timer;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            return me->GetEntry() == 45435 ? Isorath::NeedsFlight(player) : Isorath::Owner(me) == player;
        }
        void SetData(uint32 type, uint32 /*value*/) OVERRIDE
        {
            if (type != 1 || started)
                return;
            Player* player = Isorath::Owner(me);
            if (!player || player->GetVehicleBase() != me)
                return;
            started = true;
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetAnimTier(ANIM_TIER_FLY);
            Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
            if (me->GetEntry() == 48327)
            {
                init.Path().push_back(G3D::Vector3(-2668.0f, -4988.0f, -80.0f));
                init.Path().push_back(G3D::Vector3(-2668.0f, -4988.0f, 50.0f));
                init.Path().push_back(G3D::Vector3(-2668.0f, -4988.0f, 220.0f));
                init.Path().push_back(G3D::Vector3(-2580.0f, -4870.0f, 230.0f));
                init.Path().push_back(G3D::Vector3(-2530.0f, -4784.1f, 181.0f));
            }
            else
            {
                init.Path().push_back(G3D::Vector3(-2535.0f, -4810.0f, 205.0f));
                init.Path().push_back(G3D::Vector3(-2575.0f, -4870.0f, 230.0f));
                init.Path().push_back(G3D::Vector3(-2630.0f, -4940.0f, 230.0f));
                init.Path().push_back(G3D::Vector3(-2668.04f, -4988.63f, 195.0f));
            }
            init.SetFly();
            init.SetVelocity(24.0f);
            init.Launch();
        }
        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (!apply && started && !falling && !finished && passenger->GetTypeId() == TypeID::TYPEID_PLAYER)
            {
                passenger->CastSpell(passenger, 45472, true);
                finished = true;
                me->DespawnOrUnsummon(1);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!started || finished)
                return;
            Player* player = Isorath::Owner(me);
            if (!player || !player->IsAlive() || timer <= diff || (me->GetEntry() != 48327 && !Isorath::NeedsFlight(player)))
            {
                finished = true;
                if (player && player->GetVehicleBase() == me)
                {
                    player->ExitVehicle();
                    if (player->IsAlive())
                        player->CastSpell(player, 45472, true);
                }
                me->DespawnOrUnsummon(1);
                return;
            }
            timer -= diff;
            if (falling)
            {
                if (Isorath::Inside(player))
                {
                    if (Isorath::Active(player, 27376))
                        player->KilledMonsterCredit(48281);
                    player->RemoveAurasDueToSpell(89203);
                    player->RemoveAurasDueToSpell(89204);
                    player->RemoveAurasDueToSpell(89210);
                    finished = true;
                    me->DespawnOrUnsummon(1);
                }
                else if (timer < 10000 && !player->IsBeingTeleported())
                {
                    // Recover a blocked fall at the ritual's intended landing point.
                    player->NearTeleportTo(-2668.04f, -4988.63f, -128.0f, 0.0f);
                }
                return;
            }
            if (!me->movespline->Finalized())
                return;
            if (me->GetEntry() == 48327)
            {
                finished = true;
                player->ExitVehicle();
                player->NearTeleportTo(-2530.04f, -4784.1f, 180.007f, 1.0f);
                Isorath::ClearScene(player);
                Isorath::ClearAcid(player);
                me->DespawnOrUnsummon(1);
            }
            else
            {
                falling = true;
                timer = 70000;
                player->ExitVehicle();
                player->CastSpell(player, 89204, true);
                player->CastSpell(player, 89210, true);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (creature->GetEntry() != 45435 || !Isorath::NeedsFlight(player) || player->GetVehicleBase() || player->GetTransport() ||
            !creature->IsPhased(player) || !creature->IsWithinDistInMap(player, INTERACTION_DISTANCE) ||
            Isorath::Owned(player, 47973) || Isorath::Owned(player, 48327))
            return true;
        if (Creature* flight = player->SummonCreature(47973, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(),
            creature->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 115000))
        {
            player->EnterVehicle(flight, 0);
            if (player->GetVehicleBase() == flight)
                flight->AI()->SetData(1, 1);
            else
                flight->DespawnOrUnsummon(1);
        }
        return true;
    }
};

class spell_isorath_death_prevention : public SpellScriptLoader
{
public:
    spell_isorath_death_prevention() : SpellScriptLoader("spell_isorath_death_prevention") { }
    class Script : public AuraScript
    {
        PrepareAuraScript(Script);
        void Calculate(AuraEffect const* /*effect*/, int32& amount, bool& recalculate)
        {
            amount = -1;
            recalculate = false;
        }
        void Absorb(AuraEffect* /*effect*/, DamageInfo& damage, uint32& absorbed)
        {
            absorbed = 0;
            Player* player = GetTarget()->ToPlayer();
            if (!player)
                return;
            if (GetId() == 89655)
            {
                if (player->GetMapId() == 730 && Isorath::NeedsNightmare(player))
                    absorbed = damage.GetDamage();
            }
            else if (Isorath::Inside(player) && Isorath::Active(player, 27377) && damage.GetDamage() >= player->GetHealth())
            {
                absorbed = damage.GetDamage();
                player->SetHealth(1);
                if (!player->HasAura(89458))
                    player->CastSpell(player, 89458, true);
            }
        }
        void Register() OVERRIDE
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(Script::Calculate, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            OnEffectAbsorb += AuraEffectAbsorbFn(Script::Absorb, EFFECT_0);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new Script(); }
};

class npc_isorath_devoured : public CreatureScript
{
public:
    npc_isorath_devoured() : CreatureScript("npc_isorath_devoured") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), timer(45000), wave(1)
        {
            me->SetReactState(REACT_PASSIVE);
        }
        uint32 timer;
        uint32 wave;
        bool CanBeSeenBy(Player const* /*player*/) const OVERRIDE { return false; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Isorath::Owner(me);
            if (!Isorath::Active(player, 27377) || !Isorath::Inside(player))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            if (!player->HasAura(89444))
                player->CastSpell(player, 89444, true);
            if (timer <= diff)
            {
                player->SetHealth(1);
                player->CastSpell(player, 89458, true);
                me->DespawnOrUnsummon(1);
                return;
            }
            timer -= diff;
            if (wave > diff) { wave -= diff; return; }
            wave = 10000;
            uint32 alive = 0;
            for (TempSummon* summon : player->GetSummons())
                if (summon->IsInWorld() && summon->IsAlive() && summon->GetEntry() == 47994)
                    ++alive;
            for (uint32 i = 0; i < 3 && alive < 6; ++i, ++alive)
            {
                float angle = float(i) * 2.0943951f;
                float x = player->GetPositionX() + 8.0f * std::cos(angle);
                float y = player->GetPositionY() + 8.0f * std::sin(angle);
                float z = player->GetMap()->GetHeight(player->GetPhaseMask(), x, y, player->GetPositionZ() + 5.0f, true, 20.0f);
                if (z <= INVALID_HEIGHT)
                    continue;
                if (Creature* blood = player->SummonCreature(47994, x, y, z, angle, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 55000))
                    blood->AI()->AttackStart(player);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_isorath_nightmare_actor : public CreatureScript
{
public:
    npc_isorath_nightmare_actor() : CreatureScript("npc_isorath_nightmare_actor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->setActive(true);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Isorath::Owner(me) == player; }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            if (me->GetEntry() == 48005)
            {
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetAnimTier(ANIM_TIER_FLY);
            }
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            Player* player = Isorath::Owner(me);
            if (!player || player->GetMapId() != 730 || !Isorath::NeedsNightmare(player))
                me->DespawnOrUnsummon(1);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_isorath_thrall : public CreatureScript
{
public:
    npc_isorath_thrall() : CreatureScript("npc_isorath_thrall") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), timer(1000), step(0), started(false), finished(false)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->setActive(true);
        }
        uint32 timer;
        uint8 step;
        bool started;
        bool finished;
        std::array<uint64, 4> actors = {};
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Isorath::Owner(me) == player; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (Player* player = summoner->ToPlayer())
            {
                player->RemoveAurasDueToSpell(89471);
                player->RemoveAurasDueToSpell(89487);
                player->RemoveAurasDueToSpell(89203);
                player->SetHealth(player->GetMaxHealth());
                player->CastSpell(player, 89655, true);
                me->CastSpell(player, 89474, true);
                Isorath::Tell(me, 0, player);
            }
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        }
        void Cleanup()
        {
            for (uint64 guid : actors)
                if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                    actor->DespawnOrUnsummon(1);
            actors.fill(0);
        }
        void Start(Player* player)
        {
            started = true;
            step = 0;
            timer = 1000;
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            struct Actor { uint32 entry; float x; float y; float z; };
            Actor const positions[] =
            {
                {48005, 928.285f, 826.519f, 52.9494f},
                {48079, 822.359f, 653.179f, -8.43734f},
                {48076, 1089.45f, 776.464f, 72.7129f},
                {48084, 721.634f, 822.92f, 129.037f}
            };
            for (uint8 i = 0; i < std::size(positions); ++i)
                if (Creature* actor = player->SummonCreature(positions[i].entry, positions[i].x, positions[i].y, positions[i].z,
                    0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000))
                {
                    actors[i] = actor->GetGUID();
                    actor->SetFacingToObject(player);
                }
        }
        void Fall(uint8 index)
        {
            if (Creature* actor = ObjectAccessor::GetCreature(*me, actors[index]))
                actor->SetStandState(UNIT_STAND_STATE_DEAD);
            if (Creature* deathwing = ObjectAccessor::GetCreature(*me, actors[0]))
                deathwing->CastSpell(deathwing, 89580, true);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Isorath::Owner(me);
            if (!player || !player->IsAlive() || player->GetMapId() != 730 || !Isorath::NeedsNightmare(player))
            {
                Cleanup();
                me->DespawnOrUnsummon(1);
                return;
            }
            if (finished)
                return;
            if (!Isorath::Active(player, 27378))
            {
                if (started)
                {
                    Cleanup();
                    started = false;
                    me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                }
                return;
            }
            if (!started)
                Start(player);
            if (timer > diff) { timer -= diff; return; }
            timer = 5000;
            switch (step++)
            {
                case 0: Isorath::Tell(me, 2, player); break;
                case 1: Fall(1); Isorath::Tell(me, 1, player); break;
                case 2: Fall(2); Isorath::Tell(me, 3, player); break;
                case 3: Isorath::Tell(me, 4, player); break;
                case 4: Fall(3); Isorath::Tell(me, 5, player); break;
                case 5: Isorath::Tell(me, 6, player); break;
                case 6:
                    Isorath::Tell(me, 7, player);
                    player->SetHealth(1);
                    player->CastSpell(player, 89656, true);
                    finished = true;
                    Cleanup();
                    me->DespawnOrUnsummon(2000);
                    break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        if (Isorath::Owner(creature) == player)
        {
            player->PrepareGossipMenu(creature, 0, true);
            player->SendPreparedGossip(creature);
        }
        return true;
    }
};

class npc_isorath_blood : public CreatureScript
{
public:
    npc_isorath_blood() : CreatureScript("npc_isorath_blood") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool Eligible(Player const* player) const
        {
            if (me->ToTempSummon())
                return player == Isorath::Owner(me) && Isorath::Active(player, 27377);
            return Isorath::Active(player, 27379) || Isorath::Active(player, 27380);
        }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Eligible(player); }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Player const* player = target->GetCharmerOrOwnerPlayerOrPlayerItself();
            return player && Eligible(player);
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!player || !Eligible(player))
                damage = 0;
        }
        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/) OVERRIDE
        {
            Player* player = victim ? victim->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!player || !Eligible(player))
                damage = 0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->ToTempSummon())
            {
                Player* player = Isorath::Owner(me);
                if (!player || !Eligible(player) || !Isorath::Inside(player))
                {
                    me->DespawnOrUnsummon(1);
                    return;
                }
            }
            CombatAI::UpdateAI(diff);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

namespace Isorath
{
    struct Rescue { uint32 tentacle; uint32 captive; uint32 guardian; uint32 objective; uint32 spell; uint32 vehicle; };
    Rescue const Rescues[] =
    {
        {48739, 48743, 48731, 257866, 90813, 1347},
        {48790, 48789, 48732, 257867, 90820, 1352},
        {48794, 48793, 48733, 257868, 90822, 1353},
        {48796, 48795, 48734, 257869, 90823, 1354}
    };
    Rescue const* RescueFor(uint32 entry)
    {
        for (Rescue const& rescue : Rescues)
            if (entry == rescue.tentacle || entry == rescue.captive)
                return &rescue;
        return nullptr;
    }
    bool RescueEligible(Player const* player, Rescue const* rescue)
    {
        return rescue && Active(player, 27379) && !player->GetQuestObjectiveCounter(rescue->objective);
    }
    void RecoverGuardians(Player* player)
    {
        if (!player->IsAlive() || !Inside(player) || player->GetQuestRewardStatus(27380) || player->GetQuestStatus(27380) == QUEST_STATUS_COMPLETE)
            return;
        for (Rescue const& rescue : Rescues)
            if ((player->GetQuestObjectiveCounter(rescue.objective) || player->GetQuestRewardStatus(27379)) && !Owned(player, rescue.guardian))
                player->CastSpell(player, rescue.spell, true);
    }
}

class npc_isorath_captive : public CreatureScript
{
public:
    npc_isorath_captive() : CreatureScript("npc_isorath_captive") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Isorath::RescueEligible(player, Isorath::RescueFor(me->GetEntry())); }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_isorath_tentacle : public CreatureScript
{
public:
    npc_isorath_tentacle() : CreatureScript("npc_isorath_tentacle") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Isorath::RescueEligible(player, Isorath::RescueFor(me->GetEntry())); }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            return Isorath::RescueEligible(target->GetCharmerOrOwnerPlayerOrPlayerItself(), Isorath::RescueFor(me->GetEntry()));
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            Player* player = attacker ? attacker->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!Isorath::RescueEligible(player, Isorath::RescueFor(me->GetEntry())))
                damage = 0;
            else if (damage >= me->GetHealth() && me->GetVehicleKit())
                if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                    if (Creature* captive = passenger->ToCreature())
                        captive->DespawnOrUnsummon(1);
        }
        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/) OVERRIDE
        {
            if (!victim || !Isorath::RescueEligible(victim->GetCharmerOrOwnerPlayerOrPlayerItself(), Isorath::RescueFor(me->GetEntry())))
                damage = 0;
        }
        void JustDied(Unit* killer) OVERRIDE
        {
            CombatAI::JustDied(killer);
            Isorath::Rescue const* rescue = Isorath::RescueFor(me->GetEntry());
            Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (!player || !rescue)
                return;
            auto reward = [this, rescue](Player* member)
            {
                if (member && Isorath::RescueEligible(member, rescue) && me->IsWithinDistInMap(member, 100.0f) && me->IsPhased(member))
                {
                    member->KilledMonsterCredit(rescue->guardian);
                    if (!Isorath::Owned(member, rescue->guardian))
                        member->CastSpell(member, rescue->spell, true);
                    member->UpdateObjectVisibility();
                }
            };
            if (Group* group = player->GetGroup())
                for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
                    reward(reference->GetSource());
            else
                reward(player);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_isorath_guardian : public CreatureScript
{
public:
    npc_isorath_guardian() : CreatureScript("npc_isorath_guardian") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature), heal(4000)
        {
            me->SetReactState(REACT_DEFENSIVE);
        }
        uint32 heal;
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Isorath::Owner(me) == player; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (!summoner->ToPlayer())
                return;
            me->SetOwnerGUID(summoner->GetGUID());
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->GetMotionMaster()->MoveFollow(summoner, 3.0f, 1.0f + float(me->GetEntry() - 48731));
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Player* player = Isorath::Owner(me);
            Creature const* creature = target->ToCreature();
            return player && creature && (Isorath::Active(player, 27379) || Isorath::Active(player, 27380)) &&
                (creature->GetEntry() == 48816 || (creature->GetEntry() == 47960 && Isorath::Active(player, 27380)));
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Isorath::Owner(me);
            if (!player || !player->IsAlive() || !Isorath::Inside(player) || player->GetQuestStatus(27380) == QUEST_STATUS_COMPLETE ||
                player->GetQuestRewardStatus(27380) || !me->IsWithinDistInMap(player, 150.0f))
            {
                me->DespawnOrUnsummon(1);
                return;
            }
            if (heal <= diff)
            {
                heal = me->GetEntry() == 48733 ? 4000 : 10000;
                if (player->HealthBelowPct(me->GetEntry() == 48733 ? 85 : 40))
                    me->CastSpell(player, me->GetEntry() == 48733 ? 91017 : 91018, true);
            }
            else
                heal -= diff;
            if (!me->GetVictim())
                if (Unit* target = player->getAttackerForHelper())
                    if (CanAIAttack(target))
                        AttackStart(target);
            CombatAI::UpdateAI(diff);
            if (!me->IsInCombat() && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                me->GetMotionMaster()->MoveFollow(player, 3.0f, 1.0f + float(me->GetEntry() - 48731));
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_isorath_ward : public CreatureScript
{
public:
    npc_isorath_ward() : CreatureScript("npc_isorath_ward") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), timer(1000) { me->SetReactState(REACT_PASSIVE); }
        uint32 timer;
        bool CanBeSeenBy(Player const* /*player*/) const OVERRIDE { return false; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = Isorath::Owner(me);
            if (!player || !player->IsAlive() || !Isorath::Inside(player) || (!Isorath::Active(player, 27379) && !Isorath::Active(player, 27380)))
            {
                if (player)
                    Isorath::ClearAcid(player);
                me->DespawnOrUnsummon(1);
                return;
            }
            if (timer > diff) { timer -= diff; return; }
            timer = 2000;
            Creature* shelter = nullptr;
            for (uint32 entry : {48059u, 47990u, 47996u})
                if (Creature* shaman = player->FindNearestCreature(entry, 12.0f))
                    if (shaman->IsPhased(player))
                    {
                        shelter = shaman;
                        break;
                    }
            if (shelter)
            {
                Isorath::ClearAcid(player);
                player->SetPower(POWER_ALTERNATE_POWER, 0);
                if (player->HealthBelowPct(95))
                    shelter->CastSpell(player, 91017, true);
            }
            else
            {
                if (!player->HasAura(90782))
                    player->CastSpell(player, 90782, true);
                uint32 power = player->GetPower(POWER_ALTERNATE_POWER);
                uint32 screen = power >= 90 ? 90805 : power >= 60 ? 90804 : power >= 30 ? 90803 : 0;
                for (uint32 aura : {90803u, 90804u, 90805u})
                    if (aura != screen)
                        player->RemoveAurasDueToSpell(aura);
                if (screen && !player->HasAura(screen))
                    player->CastSpell(player, screen, true);
            }
            Isorath::RecoverGuardians(player);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_isorath_healing : public SpellScriptLoader
{
public:
    spell_isorath_healing() : SpellScriptLoader("spell_isorath_healing") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool Applies(Player* player)
        {
            Creature* caster = GetCaster()->ToCreature();
            if (!caster || !player || !Isorath::Inside(player) || (!Isorath::Active(player, 27379) && !Isorath::Active(player, 27380)))
                return false;
            uint32 entry = caster->GetEntry();
            return (entry >= 48731 && entry <= 48734 && Isorath::Owner(caster) == player) ||
                ((entry == 48059 || entry == 47990 || entry == 47996) && caster->IsWithinDistInMap(player, 12.0f));
        }
        void Drain(SpellEffIndex effect)
        {
            Player* player = GetHitPlayer();
            if (Applies(player))
            {
                // Generic energize rejects negative values outside Eclipse.
                PreventHitDefaultEffect(effect);
                player->ModifyPower(POWER_ALTERNATE_POWER, GetEffectValue());
            }
        }
        void Heal()
        {
            Player* player = GetHitPlayer();
            if (Applies(player))
                SetHitHeal(std::max(GetHitHeal(), int32(player->CountPctFromMaxHealth(10))));
        }
        void Register() OVERRIDE
        {
            OnEffectHitTarget += SpellEffectFn(Script::Drain, EFFECT_1, SPELL_EFFECT_ENERGIZE);
            OnHit += SpellHitFn(Script::Heal);
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_isorath_brain : public CreatureScript
{
public:
    npc_isorath_brain() : CreatureScript("npc_isorath_brain") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return Isorath::Active(player, 27380); }
        bool CanAIAttack(Unit const* target) const OVERRIDE { return Isorath::Active(target->GetCharmerOrOwnerPlayerOrPlayerItself(), 27380); }
        void AttackStart(Unit* target) OVERRIDE
        {
            if (target && CanAIAttack(target) && me->Attack(target, true))
                me->GetMotionMaster()->MoveIdle();
        }
        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*type*/) OVERRIDE
        {
            if (!victim || !Isorath::Active(victim->GetCharmerOrOwnerPlayerOrPlayerItself(), 27380))
                damage = 0;
        }
        void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
        {
            if (!attacker || !Isorath::Active(attacker->GetCharmerOrOwnerPlayerOrPlayerItself(), 27380))
                damage = 0;
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_isorath_recovery : public PlayerScript
{
public:
    player_isorath_recovery() : PlayerScript("player_isorath_recovery") { }
    void Recover(Player* player)
    {
        if (!player->IsInWorld() || player->IsBeingTeleported() || !player->IsAlive())
            return;
        if (player->GetMapId() == 730)
        {
            if (player->GetQuestStatus(27378) == QUEST_STATUS_COMPLETE ||
                ((player->HasAura(89655) || player->HasAura(89471) || player->HasAura(89656)) && !Isorath::NeedsNightmare(player)))
            {
                player->RemoveAurasDueToSpell(89656);
                player->RemoveAurasDueToSpell(89657);
                player->CastSpell(player, 89659, true);
            }
            else if (Isorath::NeedsNightmare(player))
            {
                if (!player->HasAura(89655))
                    player->CastSpell(player, 89655, true);
                if (!Isorath::Owned(player, 48051))
                    player->SummonCreature(48051, player->GetPositionX() + 2.0f, player->GetPositionY(), player->GetPositionZ(),
                        player->GetOrientation() + float(M_PI), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000);
            }
            return;
        }
        if (!Isorath::Inside(player))
        {
            if (player->HasAura(90782))
                Isorath::ClearAcid(player);
            player->RemoveAurasDueToSpell(89444);
            if (player->HasAura(89655) || player->HasAura(89471) || player->HasAura(89659) || player->HasAura(89458) || player->HasAura(89470))
                Isorath::ClearScene(player);
            if (player->GetMapId() == 0 && player->GetZoneId() == 4922 && player->HasAura(89204) && !Isorath::Owned(player, 47973))
            {
                Isorath::ClearScene(player);
                player->NearTeleportTo(-2530.04f, -4784.1f, 180.007f, 1.0f);
            }
            return;
        }
        if (Isorath::NeedsNightmare(player))
        {
            for (uint32 spell : {89444u, 89458u, 89470u, 89487u, 89656u, 89657u, 89658u, 89659u})
                player->RemoveAurasDueToSpell(spell);
            player->CastSpell(player, 89471, true);
            return;
        }
        if (!Isorath::Active(player, 27377))
            for (uint32 aura : {89444u, 89458u, 89470u, 89487u})
                player->RemoveAurasDueToSpell(aura);
        if (player->HasAura(89659) || player->HasAura(89471) || player->HasAura(89655))
        {
            Isorath::ClearScene(player);
            player->SetHealth(player->GetMaxHealth());
            if (Creature* yevaa = player->FindNearestCreature(48059, 30.0f))
                Isorath::Tell(yevaa, 0, player);
        }
        if (Isorath::Active(player, 27376) && player->HasAura(89204))
        {
            player->KilledMonsterCredit(48281);
            player->RemoveAurasDueToSpell(89203);
            player->RemoveAurasDueToSpell(89204);
            player->RemoveAurasDueToSpell(89210);
        }
        if (Isorath::Active(player, 27377) && !Isorath::Owned(player, 48108))
        {
            player->CastSpell(player, 89444, true);
            player->SummonCreature(48108, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 60000);
        }
        if ((Isorath::Active(player, 27379) || Isorath::Active(player, 27380)) && !Isorath::Owned(player, 48161))
            player->SummonCreature(48161, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000);
        if (player->GetQuestStatus(27380) == QUEST_STATUS_COMPLETE && !player->GetVehicleBase() && !player->GetTransport() && !Isorath::Owned(player, 48327))
        {
            Isorath::ClearAcid(player);
            if (Creature* flight = player->SummonCreature(48327, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ() + 1.0f,
                0.0f, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 100000))
            {
                player->EnterVehicle(flight, 0);
                if (player->GetVehicleBase() == flight)
                    flight->AI()->SetData(1, 1);
                else
                    flight->DespawnOrUnsummon(1);
            }
        }
    }
    void OnLogin(Player* player, bool /*first*/) OVERRIDE
    {
        if (player->GetMapId() == 0 && player->GetZoneId() == 4922 && !Isorath::Inside(player) &&
            player->GetQuestStatus(27380) == QUEST_STATUS_COMPLETE && player->GetDistance2d(-2664.59f, -4985.37f) < 400.0f)
        {
            Isorath::ClearScene(player);
            Isorath::ClearAcid(player);
            player->NearTeleportTo(-2530.04f, -4784.1f, 180.007f, 1.0f);
        }
        else
            Recover(player);
    }
    void OnUpdate(Player* player, uint32 /*diff*/) OVERRIDE
    {
        if (player->GetMapId() == 730 || player->GetZoneId() == 4922 || player->HasAura(90782) || player->HasAura(89655) || player->HasAura(89444))
            Recover(player);
    }
    void OnUpdateZone(Player* player, uint32 /*zone*/, uint32 /*area*/) OVERRIDE { Recover(player); }
};


class npc_isorath_shaman : public CreatureScript
{
public:
    npc_isorath_shaman() : CreatureScript("npc_isorath_shaman") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        void Reset() OVERRIDE
        {
            if (me->GetEntry() != 47991)
                me->CastSpell(me, 79949, true);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

void AddSC_twilight_highlands_isorath()
{
    new npc_isorath_shaman();
    new npc_isorath_gryphon();
    new spell_isorath_death_prevention();
    new npc_isorath_devoured();
    new npc_isorath_nightmare_actor();
    new npc_isorath_thrall();
    new npc_isorath_blood();
    new npc_isorath_captive();
    new npc_isorath_tentacle();
    new npc_isorath_guardian();
    new npc_isorath_ward();
    new spell_isorath_healing();
    new npc_isorath_brain();
    new player_isorath_recovery();
}
