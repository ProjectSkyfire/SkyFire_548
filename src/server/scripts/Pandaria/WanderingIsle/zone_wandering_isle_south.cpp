/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Chat.h"
#include "Creature.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "HostileRefManager.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "Object.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "zone_wandering_isle.h"
#include "zone_wandering_isle_south.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <set>
#include <unordered_map>

namespace PeiWu
{
void SetInjuredSailorState(Creature& sailor)
{
    // The capture has 99/396 health, standing bytes and the feign-death flag.
    // Restore the health pool zeroed by the loader's DISABLE_POWERS handling.
    sailor.RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS);
    sailor.SetMaxHealth(sailor.GetCreateHealth());
    sailor.SetHealth(sailor.CountPctFromMaxHealth(25));
    sailor.SetStandState(UNIT_STAND_STATE_STAND);
    sailor.SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS | UNIT_FLAG_STUNNED);
    sailor.SetFlag(UNIT_FIELD_FLAGS2,UNIT_FLAG2_FEIGN_DEATH);
    // The generic permanent-death aura adds this, but the native sailor has none.
    sailor.RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS,UNIT_DYNFLAG_DEAD);
    sailor.SetFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
}
void ClearInjuredSailorState(Creature& sailor)
{
    sailor.RemoveAurasDueToSpell(130966);
    sailor.RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISABLE_POWERS | UNIT_FLAG_STUNNED);
    sailor.RemoveFlag(UNIT_FIELD_FLAGS2,UNIT_FLAG2_FEIGN_DEATH);
    sailor.RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS,UNIT_DYNFLAG_DEAD);
    sailor.ClearUnitState(UNIT_STATE_DIED | UNIT_STATE_STUNNED);
    sailor.SetStandState(UNIT_STAND_STATE_STAND);
    sailor.RemoveFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
}
bool ResumeWoundHealing(Creature& healer)
{
    if (!healer.IsAlive()) return false;
    if (!healer.IsInCombat()) return true;
    if (!healer.getAttackers().empty() ||
        !healer.getThreatManager().isThreatListEmpty() ||
        !healer.getHostileRefManager().isEmpty()) return false;

    // Passive creatures have no player/pet combat timeout. Once the last
    // hostile reference is gone, resume in place without an evade reset,
    // healing to full or sending the rescued actor back to its original home.
    healer.ClearInCombat();
    return true;
}
}

// Gates
namespace WanderingIsleSouth
{
namespace Gates
{
using WanderingIsle::SummonerGuid;
namespace
{
using namespace WanderingIsle;
uint32 const GateQuest = 29792;
uint32 const ActorEntries[] = {59986, 59988, 59989};
uint32 const DoorEntries[] = {211294, 211298};
uint32 const CreditEntries[] = {59946, 59947};
Position const Gates[] = {
    {695.260f, 3601.000f, 142.381f, 3.03626f},
    {566.524f, 3583.470f, 92.1576f, 3.124123f}
};
Position const InitialActors[] = {
    {698.0434f, 3601.7883f, 142.99327f, 3.25483f},
    {698.0643f, 3599.3394f, 142.7882f, 2.66879f},
    {702.78644f, 3603.5815f, 142.17516f, 3.43361f}
};
Position const ForestActors[] = {
    {571.2014f, 3584.5955f, 94.919464f, 3.31249f},
    {573.7743f, 3577.9192f, 95.11148f, 2.55168f},
    {580.21674f, 3579.1633f, 95.156425f, 2.85339f}
};
bool Eligible(Player const* player)
{
    QuestStatus status = player->GetQuestStatus(GateQuest);
    return player->GetMapId() == 860 && player->IsAlive() && !player->GetQuestRewardStatus(GateQuest) &&
        (status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE);
}
bool Done(Player* player, unsigned gate)
{
    return player->GetQuestRewardStatus(GateQuest) || player->GetReqKillOrCastCurrentCount(GateQuest, CreditEntries[gate]) != 0;
}

enum class Stage { Waiting, Mandori, Following, Forest, Finished };
struct Scene
{
    Stage stage = Stage::Waiting;
    uint64 actors[3] = {}, doors[2] = {};
    uint32 elapsed = 0, poll = 0;
    unsigned next = 0;
};
std::unordered_map<uint64, Scene> scenes;
Creature* Actor(Player* player, Scene const& scene, unsigned actor)
{
    Creature* result = ObjectAccessor::GetCreature(*player, scene.actors[actor]);
    return result && SummonerGuid(result) == player->GetGUID() ? result : nullptr;
}
GameObject* Door(Player const* player, unsigned gate)
{
    auto scene = scenes.find(player->GetGUID());
    if (scene == scenes.end()) return nullptr;
    GameObject* door = ObjectAccessor::GetGameObject(*player, scene->second.doors[gate]);
    return door && door->GetOwnerGUID() == player->GetGUID() ? door : nullptr;
}
void Say(Creature* actor, Player* player, char const* text)
{
    if (!actor) return;
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
}
void Move(Creature* actor, Position const& position, uint32 duration)
{
    if (!actor) return;
    actor->GetMotionMaster()->Clear();
    actor->StopMoving();
    Movement::MoveSplineInit move(actor);
    move.MoveTo(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(), false);
    move.SetFacing(position.GetOrientation());
    move.SetVelocity(std::min(8.0f, std::max(0.1f, actor->GetExactDist(&position) * 1000.0f / duration)));
    move.Launch();
}
void Stop(Player* player)
{
    auto itr = scenes.find(player->GetGUID());
    if (itr == scenes.end()) return;
    Scene scene = itr->second;
    scenes.erase(itr);
    for (unsigned i = 0; i < 3; ++i)
        if (Creature* actor = Actor(player, scene, i)) actor->DespawnOrUnsummon();
    for (uint64 guid : scene.doors)
        if (GameObject* door = ObjectAccessor::GetGameObject(*player, guid))
            if (door->GetOwnerGUID() == player->GetGUID()) player->RemoveGameObject(door, true);
    if (player->IsInWorld()) player->UpdateObjectVisibility();
}
bool EnsureActors(Player* player, Scene& scene)
{
    for (unsigned i = 0; i < 3; ++i)
    {
        if (Actor(player, scene, i)) continue;
        Position position = InitialActors[i];
        if (Done(player, 0))
            player->GetPosition(&position);
        if (Creature* actor = player->SummonCreature(ActorEntries[i], position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
        {
            scene.actors[i] = actor->GetGUID();
            actor->AI()->DoAction(1); // Only actors created by this controller belong to its cleanup.
        }
        if (!Actor(player, scene, i)) return false;
    }
    return true;
}
void EnsureDoors(Player* player, Scene& scene)
{
    for (unsigned i = 0; i < 2; ++i)
    {
        if (Door(player, i) || player->GetExactDist(&Gates[i]) > 80.0f) continue;
        Position const& pos = Gates[i];
        if (GameObject* door = player->SummonGameObject(DoorEntries[i], pos.GetPositionX(), pos.GetPositionY(),
            pos.GetPositionZ(), pos.GetOrientation(), 0, 0, std::sin(pos.GetOrientation()/2), std::cos(pos.GetOrientation()/2), 0))
        {
            scene.doors[i] = door->GetGUID();
            door->SetGoState(Done(player, i) ? GOState::GO_STATE_ACTIVE : GOState::GO_STATE_READY);
            door->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NODESPAWN);
        }
    }
    player->UpdateObjectVisibility();
}
void Follow(Player* player, Scene& scene)
{
    for (unsigned i = 0; i < 3; ++i)
        if (Creature* actor = Actor(player, scene, i))
        {
            actor->GetMotionMaster()->Clear();
            actor->SetWalk(false);
            actor->SetSpeed(MOVE_RUN, 8.0f / (actor->GetSpeed(MOVE_RUN) / actor->GetSpeedRate(MOVE_RUN)));
            actor->GetMotionMaster()->MoveFollow(player, 2.5f + i, 2.0f + i*0.9f);
        }
}
void Credit(Player* player, Scene& scene, unsigned gate)
{
    Creature* actor = Actor(player, scene, gate == 0 ? 0 : 2);
    GameObject* door = Door(player, gate);
    if (Eligible(player) && actor && door && !Done(player, gate) && (gate == 0 || Done(player, 0)))
        actor->CastSpell(actor, gate == 0 ? 115442 : 115443, true); // TARGET_UNIT_SUMMONER, personal credit.
}
void Begin(Player* player, unsigned gate)
{
    if (!Eligible(player)) return;
    Scene& scene = scenes[player->GetGUID()];
    if (scene.stage == Stage::Waiting && Done(player, 0))
        scene.stage = Done(player, 1) ? Stage::Finished : Stage::Following;
    EnsureDoors(player, scene);
    GameObject* door = Door(player, gate);
    bool running = scene.stage == Stage::Mandori || scene.stage == Stage::Forest;
    if (!GateCanStart(gate, Eligible(player), door && door->GetOwnerGUID() == player->GetGUID(),
        player->GetExactDist(&Gates[gate]) <= 35.0f, Done(player, 0), Done(player, 1), running)) return;
    if (!EnsureActors(player, scene)) return;
    scene.stage = gate == 0 ? Stage::Mandori : Stage::Forest;
    scene.elapsed = 0; scene.next = 0;
    for (unsigned i = 0; i < 3; ++i)
        if (Creature* actor = Actor(player, scene, i))
        {
            actor->GetMotionMaster()->Clear();
            actor->StopMoving();
            actor->GetMotionMaster()->MoveIdle();
        }
}
void Act(Player* player, Scene& scene, GateAction action)
{
    Creature* aysa = Actor(player, scene, 0);
    Creature* ji = Actor(player, scene, 1);
    Creature* jojo = Actor(player, scene, 2);
    switch (action)
    {
        case GateAction::FirstCredit:
            aysa->HandleEmoteCommand(432); Credit(player, scene, 0); break;
        case GateAction::FirstLine: Say(aysa, player, "$n's here. Let's go."); break;
        case GateAction::FirstOpen: if (GameObject* door = Door(player, 0)) door->SetGoState(GOState::GO_STATE_ACTIVE); break;
        case GateAction::Follow:
            scene.stage = scene.stage == Stage::Mandori ? Stage::Following : Stage::Finished;
            Follow(player, scene); break;
        case GateAction::Approach:
            for (unsigned i = 0; i < 3; ++i) Move(Actor(player, scene, i), ForestActors[i], 1404);
            break;
        case GateAction::AysaDoor:
            Move(aysa, {568.724f, 3584.41f, 94.76944f, 3.31249f}, 996);
            break;
        case GateAction::Use: aysa->HandleEmoteCommand(432); break;
        case GateAction::UseAgain: aysa->HandleEmoteCommand(432); break;
        case GateAction::Surprise: Say(aysa, player, "Wha..."); break;
        case GateAction::JamEmote: aysa->HandleEmoteCommand(274); break;
        case GateAction::JamLine: Say(aysa, player, "The gate is jammed."); break;
        case GateAction::JiTry:
            ji->HandleEmoteCommand(5);
            Move(ji, {569.153f, 3582.24f, 94.95621f, 3.054326f}, 2532); break;
        case GateAction::JiTryLine: Say(ji, player, "Let me try."); break;
        case GateAction::JiFace: ji->SetFacingTo(3.054326f); break;
        case GateAction::JiFlex: ji->HandleEmoteCommand(23); break;
        case GateAction::JiLine: Say(ji, player, "Did they prop this door up against a boulder?  It won't budge!"); break;
        case GateAction::JiVisual: ji->SendPlaySpellVisualKit(15801, 0, 0); break;
        case GateAction::JojoRoar: jojo->HandleEmoteCommand(15); break;
        case GateAction::StepAside:
            Move(aysa, {571.8f, 3586.57f, 94.825836f, 3.0f}, 470);
            Move(ji, {571.661f, 3578.93f, 94.99271f, 3.0f}, 520); break;
        case GateAction::JojoTry:
            Move(jojo, {569.9028f, 3582.0635f, 95.026764f, 3.0f}, 1340);
            Credit(player, scene, 1); break;
        case GateAction::JojoVisual: jojo->SendPlaySpellVisualKit(28180, 0, 0); break;
        case GateAction::SecondOpen: if (GameObject* door = Door(player, 1)) door->SetGoState(GOState::GO_STATE_ACTIVE); break;
        case GateAction::Congratulations: Say(ji, player, "Well done, Jojo!"); break;
    }
}

class GateActor : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool managed = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            uint64 owner = SummonerGuid(me);
            return (!owner || owner == player->GetGUID()) && (!managed || Eligible(player));
        }
        void IsSummonedBy(Unit* owner) OVERRIDE
        {
            Player* player = owner ? owner->ToPlayer() : nullptr;
            if (player) me->SetOwnerGUID(player->GetGUID());
        }
        void DoAction(int32 action) OVERRIDE
        {
            if (action != 1) return;
            Player* player = ObjectAccessor::GetPlayer(*me, SummonerGuid(me));
            if (!player || !Eligible(player)) return;
            managed = true;
            me->SetReactState(REACT_PASSIVE); me->setActive(true);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            if (me->GetEntry() == 59989) me->CastSpell(me, 115672, true);
        }
        void EnterEvadeMode() OVERRIDE
        {
            if (!managed) { ScriptedAI::EnterEvadeMode(); return; }
            me->CombatStop(true); me->DeleteThreatList();
        }
        void UpdateAI(uint32) OVERRIDE
        {
            if (managed)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, SummonerGuid(me));
                if (!player || !Eligible(player)) me->DespawnOrUnsummon();
            }
        }
    };
public:
    GateActor() : CreatureScript("npc_bidden_gate_actor") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};
class GateObject : public GameObjectScript
{
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool CanBeSeenBy(Player const* viewer) const OVERRIDE
        {
            if (go->GetEntry() == 211294 || go->GetEntry() == 211298)
                return go->GetOwnerGUID() == viewer->GetGUID() && Eligible(viewer);
            Player* player = const_cast<Player*>(viewer);
            unsigned gate = go->GetEntry() == 210965 || go->GetEntry() == 211282 ? 0 : 1;
            if (Door(player, gate)) return false;
            bool open = go->GetEntry() == 211282 || go->GetEntry() == 211283;
            return open == Done(player, gate);
        }
        bool GossipHello(Player* player) OVERRIDE
        {
            if (go->GetOwnerGUID() && go->GetOwnerGUID() != player->GetGUID()) return true;
            if (Eligible(player)) Begin(player, go->GetEntry() == 210965 || go->GetEntry() == 211282 || go->GetEntry() == 211294 ? 0 : 1);
            return true; // Scene controls doors; clicking cannot open/close a shared gate.
        }
    };
public:
    GateObject() : GameObjectScript("go_bidden_gate") { }
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};
class GateTrigger : public AreaTriggerScript
{
public:
    GateTrigger() : AreaTriggerScript("at_bidden_gate") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const* entry) OVERRIDE
    {
        Begin(player, entry->id == 7710 ? 0 : 1);
        return true;
    }
};
class GatePlayers : public PlayerScript
{
public:
    GatePlayers() : PlayerScript("player_bidden_gate_scene") { }
    void OnLogout(Player* player) OVERRIDE { Stop(player); }
    void OnMapChanged(Player* player) OVERRIDE { if (player->GetMapId() != 860) Stop(player); }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE { if (quest->GetQuestId() == GateQuest) Stop(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        auto itr = scenes.find(player->GetGUID());
        if (!Eligible(player)) { if (itr != scenes.end()) Stop(player); return; }
        if (itr == scenes.end())
        {
            if (player->GetExactDist(&Gates[0]) <= 80 || player->GetExactDist(&Gates[1]) <= 80)
                scenes.emplace(player->GetGUID(), Scene{});
            else return;
        }
        Scene& scene = scenes.at(player->GetGUID());
        if (scene.stage == Stage::Mandori || scene.stage == Stage::Forest)
        {
            unsigned gate = scene.stage == Stage::Mandori ? 0 : 1;
            if (player->GetExactDist(&Gates[gate]) > 80 || !Door(player, gate) ||
                !Actor(player, scene, 0) || !Actor(player, scene, 1) || !Actor(player, scene, 2)) { Stop(player); return; }
            scene.elapsed += diff;
            GateEvent const* events = gate == 0 ? MandoriEvents : ForestEvents;
            unsigned count = gate == 0 ? sizeof(MandoriEvents)/sizeof(GateEvent) : sizeof(ForestEvents)/sizeof(GateEvent);
            while (scene.next < count && events[scene.next].at <= scene.elapsed)
                Act(player, scene, events[scene.next++].action);
            return;
        }
        if (scene.poll > diff) { scene.poll -= diff; return; }
        scene.poll = 500;
        EnsureDoors(player, scene);
        if (scene.stage == Stage::Waiting && Done(player, 0))
        {
            scene.stage = Done(player, 1) ? Stage::Finished : Stage::Following;
            if (EnsureActors(player, scene)) Follow(player, scene);
        }
        if (scene.stage == Stage::Following || scene.stage == Stage::Finished)
            if (EnsureActors(player, scene))
                for (unsigned i = 0; i < 3; ++i)
                    if (Creature* actor = Actor(player, scene, i))
                        if (!actor->HasUnitState(UNIT_STATE_FOLLOW)) { Follow(player, scene); break; }
        if (!Done(player, 0)) Begin(player, 0);
        else if (!Done(player, 1)) Begin(player, 1);
    }
};
}

void AddSC_bidden_to_greatness()
{
    new GateActor(); new GateObject(); new GateTrigger(); new GatePlayers();
}
}
}

// PeiWu
namespace WanderingIsleSouth
{
namespace PeiWu
{
using WanderingIsle::FindPersonalActor;
namespace PeiWu { using namespace ::PeiWu; }
namespace PeiWu
{
struct Leg { Position const* points; std::size_t count; unsigned duration; };
static Position const ForestJi0[] = {
    { 424.3680400f, 3642.6685000f, 93.2819500f },
    { 423.8680400f, 3648.1685000f, 91.7819500f },
    { 424.0191000f, 3676.2456000f, 78.6967900f },
};
static Position const ForestJi1[] = {
    { 426.2691000f, 3681.2192000f, 79.8176000f },
    { 427.2691000f, 3683.9692000f, 80.3176000f },
    { 428.7691000f, 3687.7192000f, 80.8176000f },
    { 429.7691000f, 3690.2192000f, 81.5676000f },
    { 434.5191000f, 3702.1926000f, 81.4383900f },
};
static Position const ForestJi2[] = {
    { 434.8758500f, 3702.4346000f, 81.7712800f },
    { 440.3758500f, 3711.6846000f, 82.2712800f },
    { 443.3758500f, 3716.6846000f, 82.7712800f },
    { 445.0902700f, 3719.4731000f, 82.6883900f },
};
static Position const ForestJi3[] = {
    { 440.5078400f, 3711.7407000f, 82.2440640f },
    { 443.7578400f, 3716.9907000f, 82.7440640f },
    { 445.2578400f, 3719.7407000f, 82.7440640f },
    { 454.0078400f, 3733.9907000f, 82.2440640f },
    { 456.6250000f, 3737.9983000f, 82.4645200f },
};
static Position const ForestJi4[] = {
    { 454.2846000f, 3734.0647000f, 82.4904600f },
    { 456.5346000f, 3738.3147000f, 82.7404600f },
    { 463.1128500f, 3759.8542000f, 82.6069800f },
};
static Position const ForestJi5[] = {
    { 463.4312700f, 3760.0789000f, 82.7453000f },
    { 464.1812700f, 3766.8289000f, 82.2453000f },
    { 466.5399500f, 3781.2031000f, 81.9448900f },
};
static Position const ForestJi6[] = {
    { 466.6092500f, 3781.5396000f, 82.1886100f },
    { 467.1092500f, 3792.2896000f, 81.4386100f },
    { 467.6163300f, 3801.4392000f, 80.8673500f },
};
static Position const ForestJi7[] = {
    { 467.1162000f, 3792.3835000f, 81.5928650f },
    { 467.6162000f, 3801.3835000f, 81.3428650f },
    { 467.6162000f, 3804.1335000f, 81.3428650f },
    { 467.6162000f, 3806.1335000f, 81.3428650f },
    { 467.1162000f, 3808.1335000f, 81.5928650f },
    { 467.3662000f, 3810.6335000f, 81.5928650f },
    { 467.3246500f, 3812.5852000f, 81.7188800f },
};
static Position const ForestJi8[] = {
    { 467.6423300f, 3801.7856000f, 81.2785950f },
    { 467.6423300f, 3804.5356000f, 81.2785950f },
    { 467.6423300f, 3806.5356000f, 81.5285950f },
    { 467.3923300f, 3808.2856000f, 81.5285950f },
    { 467.3923300f, 3810.7856000f, 81.5285950f },
    { 467.3923300f, 3812.5356000f, 82.0285950f },
    { 467.3923300f, 3814.0356000f, 82.5285950f },
    { 467.3923300f, 3816.2856000f, 84.2785950f },
    { 467.3923300f, 3818.5356000f, 85.5285950f },
    { 467.1927200f, 3820.5860000f, 85.6739040f },
};
static Position const ForestJi9[] = {
    { 467.2426000f, 3814.4788000f, 82.3882140f },
    { 467.2426000f, 3816.4788000f, 84.1382140f },
    { 467.2426000f, 3818.7288000f, 85.6382140f },
    { 467.2426000f, 3820.7288000f, 85.8882140f },
    { 466.9926000f, 3823.9788000f, 85.3882140f },
    { 466.9926000f, 3825.9788000f, 83.8882140f },
    { 466.9926000f, 3828.2288000f, 81.8882140f },
    { 466.6771000f, 3829.8733000f, 81.2516500f },
};
static Position const ForestJi10[] = {
    { 467.1983000f, 3820.9510000f, 85.8246300f },
    { 466.9483000f, 3824.2010000f, 85.3246300f },
    { 466.9483000f, 3826.4510000f, 84.0746300f },
    { 466.6983000f, 3828.4510000f, 82.3246300f },
    { 466.6983000f, 3830.2010000f, 81.5746300f },
    { 466.9483000f, 3831.4510000f, 81.3246300f },
    { 467.6983000f, 3834.4510000f, 80.8246300f },
    { 466.6983000f, 3834.4510000f, 80.8246300f },
    { 464.9483000f, 3837.4510000f, 80.8246300f },
    { 464.9483000f, 3841.7010000f, 80.5746300f },
    { 466.1753500f, 3848.0461000f, 80.2007700f },
};
static Position const ForestJi11[] = {
    { 464.7143600f, 3837.8735000f, 80.7408900f },
    { 464.7143600f, 3841.8735000f, 80.4908900f },
    { 466.4643600f, 3848.3735000f, 80.4908900f },
    { 468.2143600f, 3853.8735000f, 79.7408900f },
    { 469.4643600f, 3859.6235000f, 79.2408900f },
    { 471.7951400f, 3867.5730000f, 78.5310200f },
};
static Position const ForestJi12[] = {
    { 472.1380600f, 3867.7563000f, 78.7994500f },
    { 475.1380600f, 3872.7563000f, 79.2994500f },
    { 481.2777700f, 3882.9548000f, 78.7176700f },
};
static Position const ForestJi13[] = {
    { 475.1316000f, 3872.9072000f, 79.3115200f },
    { 481.6316000f, 3883.1572000f, 78.8115200f },
    { 484.6316000f, 3889.1572000f, 78.5615200f },
    { 491.1316000f, 3900.4072000f, 78.8115200f },
    { 493.1562500f, 3903.9940000f, 78.6675800f },
};
static Position const ForestJi14[] = {
    { 491.3466800f, 3900.5830000f, 78.8388000f },
    { 493.3466800f, 3904.3330000f, 78.8388000f },
    { 495.5966800f, 3910.5830000f, 78.3388000f },
    { 501.0694600f, 3926.3638000f, 78.3585000f },
};
static Position const ForestJi15[] = {
    { 501.0269200f, 3926.5796000f, 78.4330300f },
    { 504.0269200f, 3941.0796000f, 78.1830300f },
    { 505.5347300f, 3947.6685000f, 78.2654100f },
};
static Position const ForestJi16[] = {
    { 505.5642700f, 3947.8198000f, 78.4277650f },
    { 504.3142700f, 3952.8198000f, 79.1777650f },
    { 500.9375000f, 3965.8862000f, 78.4621900f },
};
static Position const ForestJi17[] = {
    { 501.1015000f, 3966.0652000f, 78.7527800f },
    { 500.6015000f, 3969.8152000f, 78.2527800f },
    { 499.1015000f, 3978.8152000f, 78.7527800f },
    { 498.6788300f, 3980.4644000f, 78.5462950f },
};
static Position const ForestJi18[] = {
    { 498.8345300f, 3978.9854000f, 78.5254750f },
    { 498.5845300f, 3980.7354000f, 78.7754750f },
    { 495.2291600f, 3992.6120000f, 78.9952700f },
};
static Position const ForestJi19[] = {
    { 495.4542200f, 3992.7683000f, 79.2215040f },
    { 494.9542200f, 3999.5183000f, 78.4715040f },
    { 494.4705000f, 4001.2024000f, 78.2352100f },
};
static Position const ForestJi20[] = {
    { 495.0610000f, 4007.9200000f, 78.3169900f },
};
static Leg const ForestJi[] = {
    { ForestJi0, sizeof(ForestJi0)/sizeof(Position), 3645 },
    { ForestJi1, sizeof(ForestJi1)/sizeof(Position), 3529 },
    { ForestJi2, sizeof(ForestJi2)/sizeof(Position), 3659 },
    { ForestJi3, sizeof(ForestJi3)/sizeof(Position), 3982 },
    { ForestJi4, sizeof(ForestJi4)/sizeof(Position), 4432 },
    { ForestJi5, sizeof(ForestJi5)/sizeof(Position), 3932 },
    { ForestJi6, sizeof(ForestJi6)/sizeof(Position), 4066 },
    { ForestJi7, sizeof(ForestJi7)/sizeof(Position), 3080 },
    { ForestJi8, sizeof(ForestJi8)/sizeof(Position), 2621 },
    { ForestJi9, sizeof(ForestJi9)/sizeof(Position), 2351 },
    { ForestJi10, sizeof(ForestJi10)/sizeof(Position), 4090 },
    { ForestJi11, sizeof(ForestJi11)/sizeof(Position), 4246 },
    { ForestJi12, sizeof(ForestJi12)/sizeof(Position), 3308 },
    { ForestJi13, sizeof(ForestJi13)/sizeof(Position), 4738 },
    { ForestJi14, sizeof(ForestJi14)/sizeof(Position), 4507 },
    { ForestJi15, sizeof(ForestJi15)/sizeof(Position), 4432 },
    { ForestJi16, sizeof(ForestJi16)/sizeof(Position), 3179 },
    { ForestJi17, sizeof(ForestJi17)/sizeof(Position), 3429 },
    { ForestJi18, sizeof(ForestJi18)/sizeof(Position), 2608 },
    { ForestJi19, sizeof(ForestJi19)/sizeof(Position), 2096 },
    { ForestJi20, sizeof(ForestJi20)/sizeof(Position), 844 },
};
}

// Dialogue, movement legs and spell cadence use the original 18019 capture.

namespace
{
bool HasQuest(Player const* player, uint32 quest)
{
    return player && player->IsAlive() && player->GetMapId() == 860 &&
        !player->GetQuestRewardStatus(quest) && player->GetQuestStatus(quest) != QUEST_STATUS_NONE;
}

void Say(Creature* actor, Player* player, char const* text)
{
    if (!actor || !player) return;
    std::string message=text;
    for (char const* token:{"$n","$p"})
        for (std::size_t at=message.find(token);at!=std::string::npos;at=message.find(token))
            message.replace(at,2,player->GetName());
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL, actor, player, message);
    player->SendDirectMessage(&packet);
}
void Launch(Creature* actor, PeiWu::Leg const& leg)
{
    Movement::PointsArray points;
    points.emplace_back(actor->GetPositionX(), actor->GetPositionY(), actor->GetPositionZ());
    for (std::size_t i = 0; i < leg.count; ++i)
        points.emplace_back(leg.points[i].GetPositionX(), leg.points[i].GetPositionY(), leg.points[i].GetPositionZ());
    float distance = 0;
    for (std::size_t i = 1; i < points.size(); ++i) distance += (points[i] - points[i-1]).length();
    Movement::MoveSplineInit init(actor);
    init.MovebyPath(points);
    init.SetWalk(false);
    init.SetVelocity(distance * 1000.0f / leg.duration);
    init.Launch();
}

struct PrivateAI : ScriptedAI
{
    explicit PrivateAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner = 0;
    void IsSummonedBy(Unit* unit) OVERRIDE
    {
        if (Player* player = unit->ToPlayer()) owner = player->GetGUID();
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
    Player* Owner(uint32 quest) const
    {
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        return HasQuest(player, quest) && me->IsWithinDistInMap(player, 180.0f) ? player : nullptr;
    }
};

struct ForestJiAI : PrivateAI
{
    explicit ForestJiAI(Creature* creature) : PrivateAI(creature) { }
    unsigned leg=0;
    uint32 delay=3120;
    bool moving=false,finished=false;
    void IsSummonedBy(Unit* unit) OVERRIDE
    {
        PrivateAI::IsSummonedBy(unit); me->SetReactState(REACT_PASSIVE);
        me->SetWalk(false); me->DespawnOrUnsummon(600000);
        if (Player* player=Owner(30589))
            Say(me,player,"Let's go find this engineer.  Maybe getting this thorn removed won't be as hard as we thought.");
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        Player* player=Owner(30589);
        if (!player) { me->DespawnOrUnsummon(); return; }
        if (finished) return;
        if (delay>diff) { delay-=diff; return; } delay=0;
        if (moving)
        {
            if (!me->movespline->Finalized()) return;
            moving=false; ++leg;
        }
        if (leg==sizeof(PeiWu::ForestJi)/sizeof(PeiWu::Leg))
        { finished=true; me->DespawnOrUnsummon(5000); return; }
        if (me->GetDistance(player)>40.0f) return;
        Launch(me,PeiWu::ForestJi[leg]); moving=true;
    }
};

struct HealingAI : ScriptedAI
{
    explicit HealingAI(Creature* creature) : ScriptedAI(creature),summons(creature) { }
    SummonList summons;
    std::set<uint64> healers,attackers;
    PeiWu::HealingProgress progress;
    uint32 check=1000,attack=5000,warning=30000;
    bool running=false;
    uint32 GetData(uint32 id) const OVERRIDE { return id==1 && running ? 1 : 0; }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        return !player->GetQuestRewardStatus(29800) &&
            (player->GetQuestStatus(29799)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(29799));
    }
    void Reset() OVERRIDE
    {
        std::set<uint64> oldHealers=healers;
        healers.clear();
        for (uint64 guid:oldHealers)
            if (Creature* healer=ObjectAccessor::GetCreature(*me,guid))
                if (healer->IsSummon()) healer->DespawnOrUnsummon();
        summons.DespawnAll(); healers.clear(); attackers.clear(); progress.Reset();
        running=false; check=1000; attack=5000; warning=30000; me->SetReactState(REACT_PASSIVE);
        // Ji is the defense controller and the subsequent New Allies giver.
        // Share the defense phase with his actors and remain visible when healed.
        me->ClearPhases(false);
        me->SetPhased(544,false,true); me->SetPhased(545,true,true);
    }
    void SetGUID(uint64 guid,int32 type) OVERRIDE
    {
        if (type==1) healers.insert(guid);
    }
    void JustSummoned(Creature* actor) OVERRIDE
    {
        summons.Summon(actor);
        if (actor->GetEntry()==60858) attackers.insert(actor->GetGUID());
        else healers.insert(actor->GetGUID());
    }
    void SummonedCreatureDespawn(Creature* actor) OVERRIDE
    {
        healers.erase(actor->GetGUID()); attackers.erase(actor->GetGUID()); summons.Despawn(actor);
    }
    void SummonedCreatureDies(Creature* actor,Unit*) OVERRIDE
    {
        healers.erase(actor->GetGUID()); attackers.erase(actor->GetGUID()); actor->DespawnOrUnsummon(2000);
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (check>diff) { check-=diff; return; } check=1000;
        me->UpdateObjectVisibility();
        std::list<Player*> players; GetPlayerListInGrid(players,me,100);
        players.remove_if([this](Player* p) { return !HasQuest(p,29799) ||
            p->GetQuestStatus(29799)!=QUEST_STATUS_INCOMPLETE || !p->CanSeeOrDetect(me); });
        if (players.empty())
        {
            if (running) Reset();
            return;
        }
        if (!running)
        {
            running=true;
            // Use the captured defenders already at the wound before adding
            // any missing initial helpers; do not duplicate their world spawns.
            std::list<Creature*> initial;
            for (uint32 entry:{60878u,60834u}) GetCreatureListWithEntryInGrid(initial,me,entry,45.0f);
            for (Creature* healer:initial)
                if (healer->IsAlive() && healer->GetHealth() && !healer->IsSummon())
                { healers.insert(healer->GetGUID()); healer->AI()->DoAction(1); }
            for (unsigned i=uint32(healers.size());i<2;++i)
                if (Creature* healer=me->SummonCreature(i ? 60834 : 60878,243.0f+10*i,3951.0f,
                    me->GetPositionZ(),1.37f,TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN,2000))
                    healer->AI()->DoAction(1);
        }
        unsigned channeling=0;
        for (auto it=healers.begin();it!=healers.end();)
        {
            Creature* healer=ObjectAccessor::GetCreature(*me,*it);
            if (!healer || !healer->IsAlive()) { it=healers.erase(it); continue; }
            if (!healer->IsInCombat() && healer->IsWithinDistInMap(me,35) &&
                healer->GetUInt32Value(UNIT_FIELD_CHANNEL_SPELL)==(healer->GetEntry()==60878 ? 117784u : 117932u) &&
                (healer->HasAura(117784) || healer->HasAura(117932))) ++channeling;
            ++it;
        }
        bool complete=progress.Advance(1000,channeling);
        for (Player* player:players)
        {
            if (!player->HasAura(117783)) player->CastSpell(player,117783,true);
            player->SetPower(POWER_ALTERNATE_POWER,progress.Power());
            if (complete) { player->RemoveAurasDueToSpell(117783); player->KilledMonsterCredit(56011); }
        }
        if (complete) { Reset(); return; }
        if (warning>1000) warning-=1000;
        else
        {
            warning=100000;
            for (Player* player:players) Say(me,player,"There are healers under some of the wreckage!  Get them free.");
        }
        if (attack>1000) { attack-=1000; return; } attack=7500;
        for (auto it=attackers.begin();it!=attackers.end();)
        {
            Creature* enemy=ObjectAccessor::GetCreature(*me,*it);
            if (!enemy || !enemy->IsAlive()) it=attackers.erase(it); else ++it;
        }
        if (healers.empty() || attackers.size()>=5) return;
        auto it=healers.begin(); std::advance(it,urand(0,uint32(healers.size()-1)));
        if (Creature* target=ObjectAccessor::GetCreature(*me,*it))
        {
            float x=urand(0,1) ? 215.0f : 290.0f;
            float z=x==215.0f ? 71.4f : 86.7f;
            if (Creature* enemy=me->SummonCreature(60858,x,3951.0f,z,0,
                TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN,2000)) enemy->AI()->AttackStart(target);
        }
    }
};

struct HealerAI : ScriptedAI
{
    explicit HealerAI(Creature* creature) : ScriptedAI(creature) { }
    bool rescued=false,arrived=false;
    uint32 check=500;
    uint32 HealSpell() const { return me->GetEntry()==60878 ? 117784 : 117932; }
    void Reset() OVERRIDE
    {
        // Start the wound-only channel after recruitment and arrival.
        me->RemoveAurasDueToSpell(117784); me->RemoveAurasDueToSpell(117932);
        me->SetReactState(REACT_PASSIVE);
    }
    void DoAction(int32 action) OVERRIDE
    {
        if (action!=1 || rescued) return;
        rescued=true; me->SetReactState(REACT_PASSIVE); me->SetWalk(false);
        me->ClearPhases(false); me->SetPhased(544,true,true);
        me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_STUNNED);
        me->ClearUnitState(UNIT_STATE_STUNNED);
        float x=frand(233,265),y=frand(3949,3962),z=66.0f;
        me->UpdateGroundPositionZ(x,y,z);
        me->GetMotionMaster()->MovePoint(1,x,y,z);
    }
    void MovementInform(uint32 type,uint32 id) OVERRIDE
    {
        if (type==POINT_MOTION_TYPE && id==1) { arrived=true; me->SetFacingTo(1.37f); }
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (check>diff) { check-=diff; return; } check=500;
        bool safe=PeiWu::ResumeWoundHealing(*me);
        if (!rescued)
        {
            if (me->GetHealth() && safe)
                if (Creature* controller=me->FindNearestCreature(57739,90,true))
                    if (controller->AI()->GetData(1))
                    { controller->AI()->SetGUID(me->GetGUID(),1); DoAction(1); }
            return;
        }
        if (!safe)
        {
            me->InterruptNonMeleeSpells(false,HealSpell());
            me->RemoveAurasDueToSpell(HealSpell());
            return;
        }
        if (arrived && !me->IsNonMeleeSpellCasted(false)) me->CastSpell(me,HealSpell(),false);
    }
};

// These native channels include a self-stun. The general stun handler calls
// CastStop(), cancelling the channel that applied it. Keep the healers rooted
// without interrupting their own spell; hostile control effects stay normal.
class HealingChannel : public SpellScriptLoader
{
public:
    HealingChannel() : SpellScriptLoader("spell_pei_wu_healing_channel") { }
    class ChannelAura : public AuraScript
    {
        PrepareAuraScript(ChannelAura);
        bool Load() OVERRIDE
        {
            return GetCasterGUID()==GetUnitOwner()->GetGUID() &&
                ((GetId()==117784 && GetUnitOwner()->GetEntry()==60878) ||
                 (GetId()==117932 && GetUnitOwner()->GetEntry()==60834));
        }
        void Apply(AuraEffect const*,AuraEffectHandleModes)
        {
            PreventDefaultAction();
            GetTarget()->SetControlled(true,UNIT_STATE_ROOT);
        }
        void Remove(AuraEffect const*,AuraEffectHandleModes)
        {
            PreventDefaultAction();
            GetTarget()->SetControlled(false,UNIT_STATE_ROOT);
        }
        void Register() OVERRIDE
        {
            OnEffectApply += AuraEffectApplyFn(ChannelAura::Apply,EFFECT_1,SPELL_AURA_MOD_STUN,AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(ChannelAura::Remove,EFFECT_1,SPELL_AURA_MOD_STUN,AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new ChannelAura(); }
};

class HealingBlackout : public SpellScriptLoader
{
public:
    HealingBlackout() : SpellScriptLoader("spell_pei_wu_healing_blackout") { }
    class BlackoutAura : public AuraScript
    {
        PrepareAuraScript(BlackoutAura);
        void Finish(AuraEffect const*,AuraEffectHandleModes)
        {
            Player* player=GetTarget()->ToPlayer();
            if (GetTargetApplication()->GetRemoveMode()==AURA_REMOVE_BY_EXPIRE &&
                player && player->IsAlive() && player->GetMapId()==860 &&
                player->GetQuestRewardStatus(29799))
                player->CastSpell(player,117790,true);
        }
        void Register() OVERRIDE
        {
            AfterEffectRemove += AuraEffectRemoveFn(BlackoutAura::Finish,EFFECT_0,SPELL_AURA_DUMMY,AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new BlackoutAura(); }
};

class HealingScene : public SpellScriptLoader
{
public:
    HealingScene() : SpellScriptLoader("spell_pei_wu_healing_scene") { }
    class SceneAura : public AuraScript
    {
        PrepareAuraScript(SceneAura);
        bool Load() OVERRIDE { return GetUnitOwner()->GetTypeId()==TypeID::TYPEID_PLAYER; }
        void Begin(AuraEffect const*,AuraEffectHandleModes)
        {
            Player* player=GetTarget()->ToPlayer();
            player->SetControlled(true,UNIT_STATE_ROOT);
            ObjectGuid transport=player->GetTransGUID();
            // Use the existing HandlePlayScene packet layout. The original
            // 18019 packet 340952 supplies scene 102, flags 9 and package 26.
            // Keep its anchor so accepting from another side of Ji cannot
            // move the cinematic camera into the surrounding terrain.
            WorldPacket data(SMSG_PLAY_SCENE,48);
            data << float(3930.604f) << float(65.82765f) << float(249.254f);
            data.WriteBit(false); // playback flags present
            data.WriteBit(false); // instance present
            data.WriteBit(false); // orientation present
            data.WriteBit(false); // scene present
            data.WriteBit(false); // package present
            data.WriteBit(true);
            data.WriteGuidMask(transport,3,2,6,4,7,1,5,0);
            data.FlushBits();
            data.WriteGuidBytes(transport,6,3,5,4,1,2,0,7);
            data << uint32(9) << float(0.5686916f) << uint32(102) << uint32(1) << uint32(26);
            player->GetSession()->SendPacket(&data);
        }
        void Finish(AuraEffect const*,AuraEffectHandleModes)
        {
            GetTarget()->SetControlled(false,UNIT_STATE_ROOT);
        }
        void Register() OVERRIDE
        {
            AfterEffectApply += AuraEffectApplyFn(SceneAura::Begin,EFFECT_1,SPELL_AURA_DUMMY,AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(SceneAura::Finish,EFFECT_1,SPELL_AURA_DUMMY,AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new SceneAura(); }
};

struct TrappedHealerAI : ScriptedAI
{
    explicit TrappedHealerAI(Creature* creature) : ScriptedAI(creature) { }
    bool claimed=false;
    void Reset() OVERRIDE { claimed=false; me->SetFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK); }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return HasQuest(player,29799); }
    bool CanSpellClick(Player const* player) const OVERRIDE
    {
        return !claimed && HasQuest(player,29799) && player->GetQuestStatus(29799)==QUEST_STATUS_INCOMPLETE;
    }
    void OnSpellClick(Unit* clicker,bool& result) OVERRIDE
    {
        result=false; Player* player=clicker->ToPlayer();
        if (!CanSpellClick(player) ||
            !me->IsWithinDistInMap(player,6) || !me->IsWithinLOSInMap(player) || !PeiWu::ResumeWoundHealing(*me)) return;
        Creature* controller=me->FindNearestCreature(57739,140,true);
        if (!controller) return;
        uint32 entry=PeiWu::WoundHealerFor(me->GetEntry());
        Creature* healer=me->SummonCreature(entry,*me,TempSummonType::TEMPSUMMON_CORPSE_TIMED_DESPAWN,2000);
        if (!healer) return;
        claimed=true; me->RemoveFlag(UNIT_FIELD_NPC_FLAGS,UNIT_NPC_FLAG_SPELLCLICK);
        Say(healer,player,"Thank you for the help. I'll go help with the wound.");
        controller->AI()->SetGUID(healer->GetGUID(),1); healer->AI()->DoAction(1);
        me->DespawnOrUnsummon(1); result=true;
    }
};

struct FleshripperAI : ScriptedAI
{
    explicit FleshripperAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 rip=5000;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        if (summoner && summoner->GetEntry()==57739)
        { me->ClearPhases(false); me->SetPhased(544,true,true); }
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!UpdateVictim()) return;
        if (rip>diff) rip-=diff;
        else { rip=8000; me->CastSpell(me->GetVictim(),128533,false); }
        DoMeleeAttackIfReady();
    }
};

struct SailorAI : ScriptedAI
{
    explicit SailorAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 carrier=0;
    uint32 check=500;
    bool rescued=false;
    PeiWu::BoardingWait boarding;
    void Reset() OVERRIDE
    {
        carrier=0; rescued=false; check=500; boarding.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->CastSpell(me,130966,true);
        PeiWu::SetInjuredSailorState(*me);
    }
    bool CanSpellClick(Player const* player) const OVERRIDE
    {
        return !carrier && !rescued && HasQuest(player,29794) &&
            player->GetQuestStatus(29794)==QUEST_STATUS_INCOMPLETE;
    }
    void OnSpellClick(Unit* clicker,bool& result) OVERRIDE
    {
        result=false; Player* player=clicker->ToPlayer();
        if (!CanSpellClick(player) ||
            player->GetVehicle() || player->GetVehicleKit() || !me->IsWithinDistInMap(player,5) ||
            !me->IsWithinLOSInMap(player)) return;
        player->CastSpell(player,129340,true);
        if (!player->GetVehicleKit()) return;
        carrier=player->GetGUID();
        boarding.Begin();
        PeiWu::ClearInjuredSailorState(*me); me->EnterVehicle(player,0);
        // EnterVehicle schedules VehicleJoinEvent; the passenger attaches on
        // a later unit update, not before this interaction returns.
        result=true;
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!carrier || rescued) return;
        Player* player=ObjectAccessor::GetPlayer(*me,carrier);
        if (boarding.Pending())
        {
            if (!HasQuest(player,29794) || !player->HasAura(129340) || !player->GetVehicleKit())
            {
                me->ExitVehicle(); if (player) player->RemoveAurasDueToSpell(129340);
                Reset(); return;
            }
            PeiWu::BoardingResult state=boarding.Advance(diff,me->GetVehicleBase()==player);
            if (state==PeiWu::BoardingResult::Waiting) return;
            if (state==PeiWu::BoardingResult::TimedOut)
            {
                player->RemoveAurasDueToSpell(129340); Reset(); return;
            }
        }
        if (check>diff) { check-=diff; return; } check=500;
        if (!HasQuest(player,29794) || !player->HasAura(129340) || me->GetVehicleBase()!=player)
        {
            me->ExitVehicle(); if (player) player->RemoveAurasDueToSpell(129340);
            me->DespawnOrUnsummon(1); return;
        }
        if (player->GetExactDist2d(240.71f,3843.14f)>12 ||
            std::fabs(player->GetPositionZ()-73.5f)>6) return;
        rescued=true; me->ExitVehicle(); player->RemoveAurasDueToSpell(129340);
        player->KilledMonsterCredit(55999); me->SetStandState(UNIT_STAND_STATE_STAND);
        Say(me,player,"Thank you for the timely rescue, hero.");
        me->GetMotionMaster()->MovePoint(1,241.5f,3838.0f,73.5f);
        me->DespawnOrUnsummon(8000); carrier=0;
    }
};

struct CampJiAI : ScriptedAI
{
    explicit CampJiAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 poll=1000;
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        if (me->GetEntry()==56418)
            // This Ji both offers and receives the healing quest. Keep him
            // through its active and complete states; the healed-phase Ji
            // takes over only after the player has received the reward.
            return (player->GetQuestStatus(30767)==QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(30767)) &&
                !player->GetQuestRewardStatus(29799);
        bool engineer=player->GetQuestStatus(30589)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(30589);
        if (me->GetHomePosition().GetPositionY()<3800)
            return !engineer && !FindPersonalActor(player,59988) && !FindPersonalActor(player,60900);
        return engineer && !player->GetQuestRewardStatus(29796);
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (poll>diff) { poll-=diff; return; } poll=1000;
        me->UpdateObjectVisibility();
    }
};

class Actor : public CreatureScript
{
public:
    Actor() : CreatureScript("npc_pei_wu_story") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        switch (creature->GetEntry())
        {
            case 55999:return new SailorAI(creature);
            case 55942:case 56418:return new CampJiAI(creature);
            case 57739:return new HealingAI(creature);
            case 60878:case 60834:return new HealerAI(creature);
            case 60770:case 60877:return new TrappedHealerAI(creature);
            case 60858:return new FleshripperAI(creature);
            case 60900:return new ForestJiAI(creature);
        }
        return new ScriptedAI(creature);
    }
};

class Supplies : public GameObjectScript
{
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        bool CanInteractWith(Player const* player) const OVERRIDE
        {
            uint32 item=go->GetEntry()==209792 ? 74955 : go->GetEntry()==209793 ? 74958 : 80806;
            return player && player->IsAlive() && player->HasQuestForItem(item);
        }
    };
public:
    Supplies() : GameObjectScript("go_pei_wu_supplies") { }
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
    bool OnGossipHello(Player* player,GameObject* object) OVERRIDE
    {
        return !object->AI()->CanInteractWith(player);
    }
};

class Population : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        uint32 poll=1000;
        void MoveInLineOfSight(Unit*) OVERRIDE { }
        void AttackStart(Unit*) OVERRIDE { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            bool healed=player->GetQuestRewardStatus(29799);
            bool wound=healed || player->GetQuestStatus(30767)==QUEST_STATUS_COMPLETE ||
                player->GetQuestRewardStatus(30767) || player->GetQuestStatus(29799)!=QUEST_STATUS_NONE;
            return PeiWu::PopulationVisible(5,wound,healed);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (poll>diff) { poll-=diff; return; } poll=1000;
            me->UpdateObjectVisibility();
        }
    };
public:
    Population() : CreatureScript("npc_pei_wu_population") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class Story : public PlayerScript
{
    struct State { uint32 poll=0,introTime=0; unsigned introBeat=0; bool jiFinished=false,intro=false; };
    std::unordered_map<uint64,State> states;
    void SyncPhases(Player* player)
    {
        bool healed=player->GetQuestRewardStatus(29799);
        bool exploded=healed || player->GetQuestStatus(30767)==QUEST_STATUS_COMPLETE ||
            player->GetQuestRewardStatus(30767) || player->GetQuestStatus(29799)!=QUEST_STATUS_NONE;
        bool wreck=exploded || player->GetQuestStatus(30589)!=QUEST_STATUS_NONE || player->GetQuestRewardStatus(30589);
        bool island=player->GetMapId()==860;
        bool changed=player->SetPhased(543,false,island && wreck && !exploded);
        changed|=player->SetPhased(544,false,island && exploded && !healed);
        changed|=player->SetPhased(545,false,island && healed);
        if (changed)
        {
            player->GetSession()->SendSetPhaseShift(player->GetPhases(),player->GetTerrainSwaps(),player->GetWorldMapSwaps());
            player->UpdateObjectVisibility();
        }
        if (player->HasAura(117783) && (!HasQuest(player,29799) ||
            player->GetExactDist2d(249.59f,3943.41f)>110.0f)) player->RemoveAurasDueToSpell(117783);
        if (player->HasAura(129340) && !HasQuest(player,29794)) player->RemoveAurasDueToSpell(129340);
    }
public:
    Story() : PlayerScript("player_pei_wu_story") { }
    void OnLogin(Player* player,bool) OVERRIDE { SyncPhases(player); }
    void OnMapChanged(Player* player) OVERRIDE { SyncPhases(player); }
    void OnQuestAdd(Player* player,Quest const*) OVERRIDE { SyncPhases(player); }
    void OnQuestReward(Player* player,Quest const*,Object*) OVERRIDE { SyncPhases(player); }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnUpdate(Player* player,uint32 diff) OVERRIDE
    {
        if (player->GetMapId()!=860) return;
        State& state=states[player->GetGUID()];
        if (state.poll>diff) { state.poll-=diff; return; } state.poll=1000;
        SyncPhases(player);
        if (!state.intro && player->IsAlive() && player->GetExactDist2d(410.0f,3617.0f)<30 &&
            (player->GetQuestStatus(29792)==QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(29792)) &&
            !player->GetQuestRewardStatus(30589)) state.intro=true;
        if (state.intro && state.introBeat<7 && player->GetExactDist2d(410.0f,3617.0f)<60)
        {
            static uint32 const times[]={0,4025,13682,25335,34976,42620,51855};
            static uint32 const entries[]={60042,55943,60042,59986,59988,60042,59988};
            static char const* const lines[]={
                "Wei, are these friends of yours?",
                "Never met them before in my life. Pandaren don't really come in any bad flavors though.",
                "Korga Strongmane, once prisoner of the Alliance, now free and woefully unarmed tauren. Good to meet you, pandaren.",
                "The Alliance? If the crashed ship is theirs, we need to contact them. Jojo, would you come with me?",
                "We need to dislodge that ship, Korga.  If we help your crewmates, can you help us?",
                "Gladly, my new friend. Our engineer is still in the wilds though - we'll need to rescue him first.",
                "Well, we've got a master person-finder here, eh $p?  We're on it."};
            while (state.introBeat<7 && state.introTime>=times[state.introBeat])
            {
                uint32 entry=entries[state.introBeat];
                Creature* actor=FindPersonalActor(player,entry);
                if (!actor) actor=player->FindNearestCreature(entry==59988 ? 55942 : entry==59986 ? 55941 : entry,80,true);
                Say(actor,player,lines[state.introBeat++]);
            }
            state.introTime+=1000;
        }
        if (!HasQuest(player,30589)) state.jiFinished=false;
        if (HasQuest(player,30589) && !state.jiFinished && player->GetExactDist2d(424.71f,3635.59f)<30 && !FindPersonalActor(player,60900))
        {
            player->SummonCreature(60900,424.71f,3635.59f,92.70f,2.49843f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN,600000);
            state.jiFinished=true;
        }
    }
};
}
void AddSC_pei_wu_forest()
{
    new Actor();
    new Supplies();
    new Population();
    new Story();
    new HealingChannel();
    new HealingBlackout();
    new HealingScene();
}
}
}
