/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "SpellMgr.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "GameObject.h"
#include "GossipDef.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "Map.h"
#include "MoveSplineInit.h"
#include <map>
#include <mutex>
#include <list>

namespace Everstill
{
    enum : uint32 { Travel = 26616, Prisoners = 26646, Sabotage = 26651, Detonation = 26668,
        DockBoat = 43443, Boat = 43450, Camera = 43618, HoldingKey = 59261 };
    Position const Dock = {-9310.0f, -2360.0f, 56.46f, 4.34f};
    Position const Shore = {-9463.0f, -2829.0f, 65.0f, 1.5f};
    bool WaterLevel(Map* map, float x, float y, float& z)
    {
        map->LoadGrid(x, y);
        LiquidData liquid;
        if (!map->getLiquidStatus(x, y, 90.0f, MAP_LIQUID_TYPE_WATER | MAP_LIQUID_TYPE_OCEAN, &liquid) ||
            liquid.level - liquid.depth_level < 1.0f)
            return false;
        z = liquid.level + 0.3f;
        return true;
    }
    bool InLog(Player* player, uint32 id)
    {
        QuestStatus state = player->GetQuestStatus(id);
        return state == QUEST_STATUS_INCOMPLETE || state == QUEST_STATUS_COMPLETE;
    }
    bool Mission(Player* player) { return InLog(player, Prisoners) || InLog(player, Sabotage); }
    bool Orc(Creature* creature)
    {
        return creature && (creature->GetEntry() == 7013 || creature->GetEntry() == 43535 || creature->GetEntry() == 43533);
    }
    Creature* Owned(Player* player, uint32 entry)
    {
        std::list<Creature*> list;
        GetCreatureListWithEntryInGrid(list, player, entry, 120.0f);
        for (Creature* npc : list)
            if (npc->IsAlive() && npc->GetOwnerGUID() == player->GetGUID()) return npc;
        return nullptr;
    }
    void Offer(Player* player, uint32 id)
    {
        if (player->GetQuestStatus(id) == QUEST_STATUS_COMPLETE)
            if (Quest const* quest = sObjectMgr->GetQuestTemplate(id))
                player->PlayerTalkClass->SendQuestGiverOfferReward(quest, player->GetGUID(), true);
    }
    void StartRide(Player* player, bool camera)
    {
        if (!player->IsAlive() || player->GetVehicle() || player->IsInCombat() || player->GetMapId() != 0) return;
        if (player->GetQuestStatus(camera ? Detonation : Travel) != QUEST_STATUS_INCOMPLETE) return;
        if (camera && !player->FindNearestCreature(43611, 20.0f)) return;
        Position start;
        start.Relocate(player);
        if (!camera)
        {
            Creature* dock = player->FindNearestCreature(DockBoat, 20.0f);
            if (!dock) return;
            start.Relocate(dock);
            if (!WaterLevel(player->GetMap(), start.m_positionX, start.m_positionY, start.m_positionZ)) return;
        }
        if (player->IsMounted()) player->Dismount();
        if (Creature* ride = player->SummonCreature(camera ? Camera : Boat, start.GetPositionX(), start.GetPositionY(),
            start.GetPositionZ(), start.GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000))
            player->EnterVehicle(ride, 0);
    }
}

// Both guided sequences restore control and a safe exit position on cancellation.
class npc_redridge_guided_ride : public CreatureScript
{
public:
    npc_redridge_guided_ride() : CreatureScript("npc_redridge_guided_ride") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        Position origin;
        Position exit;
        uint32 timer = 1000;
        uint32 elapsed = 0;
        uint8 step = 0;
        bool boarded = false, finished = false, cancelled = false;
        bool Camera() const { return me->GetEntry() == Everstill::Camera; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID(); origin.Relocate(summoner); exit.Relocate(origin);
            me->SetOwnerGUID(owner); me->SetReactState(REACT_PASSIVE);
            me->SetDisableGravity(true); me->SetCanFly(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }
        void GetPassengerExitPosition(Unit* passenger, int8, Position& pos) OVERRIDE
        { if (passenger->GetGUID() == owner) pos.Relocate(exit); }
        void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
        {
            if (passenger->GetGUID() != owner || finished) return;
            if (!apply) { cancelled = true; return; }
            boarded = true; timer = 1000;
        }
        void Finish(bool credit)
        {
            if (finished) return;
            finished = true;
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
            {
                if (credit && !Camera())
                {
                    exit.Relocate(Everstill::Shore);
                    float ground = me->GetMap()->GetHeight(me->GetPhaseMask(), exit.GetPositionX(), exit.GetPositionY(), 90.0f);
                    if (ground > INVALID_HEIGHT) exit.m_positionZ = ground + 0.3f;
                }
                if (player->GetVehicleBase() == me) player->ExitVehicle();
                player->SetClientControl(player, 1);
                if (player->GetMapId() == me->GetMapId() && player->IsAlive())
                    player->NearTeleportTo(exit.GetPositionX(), exit.GetPositionY(), exit.GetPositionZ(), exit.GetOrientation());
                uint32 quest = Camera() ? Everstill::Detonation : Everstill::Travel;
                if (credit && player->IsAlive() && player->GetQuestStatus(quest) == QUEST_STATUS_INCOMPLETE)
                    player->AreaExploredOrEventHappens(quest);
            }
            me->DespawnOrUnsummon(100);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished) return;
            elapsed += diff;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || cancelled || elapsed > 150000 ||
                player->GetQuestStatus(Camera() ? Everstill::Detonation : Everstill::Travel) != QUEST_STATUS_INCOMPLETE ||
                (!boarded && elapsed > 5000) || (boarded && player->GetVehicleBase() != me))
            { Finish(false); return; }
            if (!boarded) return;
            if (timer > diff) { timer -= diff; return; }
            if (step == 0)
            {
                player->SetClientControl(me, 0);
                Movement::MoveSplineInit movement(me);
                Movement::PointsArray path;
                path.push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
                if (Camera())
                {
                    path.push_back(G3D::Vector3(-9670.0f, -3380.0f, 185.0f));
                    path.push_back(G3D::Vector3(-9670.0f, -3250.0f, 220.0f));
                    path.push_back(G3D::Vector3(-9600.0f, -3180.0f, 210.0f));
                }
                else
                {
                    path.push_back(G3D::Vector3(-9345.0f, -2450.0f, 58.4f));
                    path.push_back(G3D::Vector3(-9410.0f, -2540.0f, 58.4f));
                    path.push_back(G3D::Vector3(-9470.0f, -2650.0f, 58.4f));
                    path.push_back(G3D::Vector3(-9490.0f, -2760.0f, 58.4f));
                    path.push_back(G3D::Vector3(-9480.0f, -2790.0f, 56.46f));
                }
                if (!Camera())
                    for (size_t i = 1; i < path.size(); ++i)
                    {
                        // Check each segment as well as its endpoints: a liquid
                        // surface may extend underneath the surrounding hillside.
                        G3D::Vector3 from = path[i - 1];
                        G3D::Vector3 to = path[i];
                        uint32 samples = uint32((to - from).length() / 2.0f) + 1;
                        for (uint32 n = 1; n <= samples; ++n)
                        {
                            G3D::Vector3 point = from + (to - from) * (float(n) / samples);
                            if (!Everstill::WaterLevel(me->GetMap(), point.x, point.y, point.z))
                            { Finish(false); return; }
                            if (n == samples) path[i].z = point.z;
                        }
                    }
                movement.MovebyPath(path); movement.SetFly();
                if (Camera()) movement.SetSmooth();
                movement.SetVelocity(Camera() ? 18.0f : 12.0f);
                timer = std::max<int32>(1000, movement.Launch()) + 1000;
                ++step;
                return;
            }
            if (!Camera())
            {
                Finish(me->GetDistance(-9480.0f, -2790.0f, 56.46f) < 15.0f);
                return;
            }
            if (step <= 10)
            {
                // Play the native explosion visuals without applying their damage
                // or knockback to nearby players and unrelated world spawns.
                float x = -9500.0f - (step % 4) * 65.0f;
                float y = -3170.0f - (step % 3) * 55.0f;
                float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, 150.0f);
                if (z <= INVALID_HEIGHT) z = 65.0f;
                if (SpellInfo const* visual = sSpellMgr->GetSpellInfo(step == 10 ? 81639 : 81631))
                    me->SendPlaySpellVisual(visual->SpellVisual[0], x, y, z, 0.0f);
                ++step; timer = 1800;
                return;
            }
            Finish(true);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_redridge_everstill_questgiver : public CreatureScript
{
public:
    npc_redridge_everstill_questgiver() : CreatureScript("npc_redridge_everstill_questgiver") { }
    bool OnGossipHello(Player* player, Creature* npc) OVERRIDE
    {
        if (npc->GetEntry() == Everstill::DockBoat) { Everstill::StartRide(player, false); return true; }
        if (npc->GetEntry() == 43611 && player->GetQuestStatus(Everstill::Detonation) == QUEST_STATUS_INCOMPLETE)
        { Everstill::StartRide(player, true); return true; }
        return !player->GetQuestRewardStatus(26607);
    }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry() == 43607)
                return player->GetQuestRewardStatus(Everstill::Detonation) && !player->GetQuestRewardStatus(26708);
            if (me->GetEntry() == 43733)
            {
                if (!player->GetQuestRewardStatus(26694))
                    return false;
                bool atPost = player->GetQuestStatus(26708) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(26708);
                return (me->GetHomePosition().GetPositionX() > -9400.0f) == atPost;
            }
            return true;
        }
        void Reset() OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            if (me->GetEntry() == Everstill::DockBoat)
            {
                me->SetInhabitType(INHABIT_AIR);
                me->SetDisableGravity(true);
                me->SetControlled(true, UNIT_STATE_ROOT);
                Position const& home = me->GetHomePosition();
                me->GetMap()->LoadGrid(home.GetPositionX(), home.GetPositionY());
                float level;
                if (Everstill::WaterLevel(me->GetMap(), home.GetPositionX(), home.GetPositionY(), level))
                    me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), level, home.GetOrientation());
            }
            else
            {
                float z = me->GetMap()->GetHeight(me->GetPhaseMask(), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 20.0f);
                if (z > INVALID_HEIGHT) me->NearTeleportTo(me->GetPositionX(), me->GetPositionY(), z, me->GetOrientation());
            }
            if (me->GetEntry() == 43508) me->SetStandState(UNIT_STAND_STATE_DEAD);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class go_redridge_everstill_mission : public GameObjectScript
{
public:
    go_redridge_everstill_mission() : GameObjectScript("go_redridge_everstill_mission") { }
    bool OnGossipHello(Player* player, GameObject* go) OVERRIDE
    {
        if (go->GetEntry() == 204424 || go->GetEntry() == 204425)
            return player->GetQuestStatus(26636) != QUEST_STATUS_INCOMPLETE ||
                !player->HasQuestForItem(go->GetEntry() == 204424 ? 59152 : 59153);
        if (go->GetEntry() == 9001001 || go->GetEntry() == 204437)
            return player->GetQuestStatus(Everstill::Prisoners) != QUEST_STATUS_INCOMPLETE || player->HasItemCount(Everstill::HoldingKey);
        if (player->GetQuestStatus(Everstill::Prisoners) != QUEST_STATUS_INCOMPLETE || !player->HasItemCount(Everstill::HoldingKey))
            return true;
        go->UseDoorOrButton(15000);
        for (uint8 i = 0; i != 4; ++i)
            if (Creature* citizen = player->SummonCreature(43571, go->GetPositionX(), go->GetPositionY(), go->GetPositionZ(), 0.0f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 12000))
            {
                citizen->SetReactState(REACT_PASSIVE); citizen->SetWalk(false);
                citizen->GetMotionMaster()->MovePoint(1, go->GetPositionX() + 20.0f + i, go->GetPositionY() + 8.0f, go->GetPositionZ());
            }
        player->KilledMonsterCredit(43574);
        Everstill::Offer(player, Everstill::Prisoners);
        return true;
    }
};

class spell_redridge_field_kit : public SpellScriptLoader
{
public:
    spell_redridge_field_kit() : SpellScriptLoader("spell_redridge_field_kit") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        bool toggleOff = false;
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            uint32 quest = GetSpellInfo()->Id == 82580 ? Everstill::Prisoners : Everstill::Sabotage;
            if (!player || player->GetMapId() != 0 || player->GetZoneId() != 44 || !Everstill::InLog(player, quest))
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            toggleOff = player->HasAura(GetSpellInfo()->Id);
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Hit()
        {
            if (toggleOff) { PreventHitAura(); GetCaster()->RemoveAurasDueToSpell(GetSpellInfo()->Id); }
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); BeforeHit += SpellHitFn(Script::Hit); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class spell_redridge_field_ability : public SpellScriptLoader
{
public:
    spell_redridge_field_ability() : SpellScriptLoader("spell_redridge_field_ability") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        uint32 objective = 0;
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player && GetSpellInfo()->Id == 82577 && GetCaster()->GetEntry() == 43546)
            {
                Unit* owner = GetCaster()->GetOwner();
                Player* leader = owner ? owner->ToPlayer() : nullptr;
                return leader && Everstill::Mission(leader) && leader->HasAura(82577) ?
                    SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_NOT_HERE;
            }
            if (!player || player->GetZoneId() != 44 || !Everstill::Mission(player) ||
                (!player->HasAura(82580) && !player->HasAura(82587)))
                return SpellCastResult::SPELL_FAILED_NOT_HERE;
            if (GetSpellInfo()->Id == 82579)
            {
                Unit* target = GetExplTargetUnit();
                Creature* orc = target ? target->ToCreature() : nullptr;
                if (!Everstill::Orc(orc) || !orc->IsAlive() || !player->IsValidAttackTarget(orc))
                    return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
                if (orc->HasInArc(float(M_PI), player)) return SpellCastResult::SPELL_FAILED_NOT_BEHIND;
            }
            if (GetSpellInfo()->Id == 82585)
            {
                if (player->GetQuestStatus(Everstill::Sabotage) != QUEST_STATUS_INCOMPLETE || !player->HasAura(82587))
                    return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
                for (uint32 id : {43589u, 43590u})
                    if (player->FindNearestCreature(id, 10.0f) &&
                        player->GetQuestObjectiveCounter(id == 43589 ? 254384 : 254385) == 0) { objective = id; break; }
                if (!objective) return SpellCastResult::SPELL_FAILED_NOT_HERE;
            }
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Self(WorldObject*& target) { target = GetCaster(); }
        void Plant(SpellEffIndex)
        {
            if (objective)
                if (Player* player = GetCaster()->ToPlayer())
                {
                    if (!player->FindNearestCreature(objective, 10.0f)) return;
                    player->KilledMonsterCredit(objective);
                    Everstill::Offer(player, Everstill::Sabotage);
                }
        }
        void Register() OVERRIDE
        {
            OnCheckCast += SpellCheckCastFn(Script::Check);
            if (m_scriptSpellId == 82585)
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(Script::Self, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
                OnEffectHitTarget += SpellEffectFn(Script::Plant, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_redridge_distraction : public CreatureScript
{
public:
    npc_redridge_distraction() : CreatureScript("npc_redridge_distraction") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        std::list<uint64> investigating;
        uint32 timer = 8000;
        bool active = false;
        void IsSummonedBy(Unit* owner) OVERRIDE
        {
            Player* player = owner->ToPlayer();
            if (!player || !Everstill::Mission(player)) return;
            active = true;
            if (TempSummon* summon = me->ToTempSummon()) summon->SetTempSummonType(TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetReactState(REACT_PASSIVE);
            for (uint32 id : {7013u, 43535u, 43533u})
            {
                std::list<Creature*> list;
                GetCreatureListWithEntryInGrid(list, me, id, 30.0f);
                for (Creature* orc : list)
                    if (orc->IsAlive() && !orc->IsInCombat() && orc->IsHostileTo(owner))
                    {
                        investigating.push_back(orc->GetGUID());
                        orc->GetMotionMaster()->MovePoint(90, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                    }
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!active) return;
            if (timer > diff) { timer -= diff; return; }
            for (uint64 guid : investigating)
                if (Creature* orc = ObjectAccessor::GetCreature(*me, guid))
                    if (!orc->IsInCombat()) orc->GetMotionMaster()->MoveTargetedHome();
            investigating.clear(); me->DespawnOrUnsummon();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_redridge_field_jorgensen : public CreatureScript
{
public:
    npc_redridge_field_jorgensen() : CreatureScript("npc_redridge_field_jorgensen") { }
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint64 owner = 0;
        uint32 timer = 1000;
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            owner = summoner->GetGUID(); me->SetOwnerGUID(owner);
            me->SetReactState(REACT_PASSIVE); me->SetWalk(false);
            me->GetMotionMaster()->MoveFollow(summoner, 2.0f, 2.5f);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (timer > diff) { timer -= diff; return; } timer = 1000;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || player->GetZoneId() != 44 || !Everstill::Mission(player) || !me->IsWithinDistInMap(player, 100.0f))
            { me->DespawnOrUnsummon(); return; }
            me->SetSpeed(MOVE_RUN, player->GetSpeedRate(MOVE_RUN), true);
            if (player->HasAura(82577) && !me->HasAura(82577)) me->CastSpell(me, 82577, true);
            if (!player->HasAura(82577)) me->RemoveAurasDueToSpell(82577);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_redridge_everstill : public PlayerScript
{
public:
    player_redridge_everstill() : PlayerScript("player_redridge_everstill") { }
    std::mutex mutex;
    std::map<uint64, uint32> timers;
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        {
            std::lock_guard<std::mutex> lock(mutex);
            uint32& time = timers[player->GetGUID()];
            if (time > diff) { time -= diff; return; } time = 5000;
        }
        if (player->IsAlive() && player->GetZoneId() == 44 && Everstill::Mission(player) && !Everstill::Owned(player, 43546))
            player->CastSpell(player, 81447, true);
        if (!player->IsAlive() || player->GetZoneId() != 44 || !Everstill::Mission(player))
        {
            player->RemoveAurasDueToSpell(82580); player->RemoveAurasDueToSpell(82587);
            player->RemoveAurasDueToSpell(82577);
        }
    }
    void OnLogout(Player* player) OVERRIDE { std::lock_guard<std::mutex> lock(mutex); timers.erase(player->GetGUID()); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == Everstill::Detonation) Everstill::StartRide(player, true);
    }
};

void AddSC_redridge_camp_everstill()
{
    new npc_redridge_guided_ride(); new npc_redridge_everstill_questgiver();
    new go_redridge_everstill_mission(); new spell_redridge_field_kit();
    new spell_redridge_field_ability(); new npc_redridge_distraction();
    new npc_redridge_field_jorgensen(); new player_redridge_everstill();
}
