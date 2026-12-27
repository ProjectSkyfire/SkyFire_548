/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "Chat.h"
#include "BiddenGateRules.h"
#include <unordered_map>
#include <algorithm>
#include <cmath>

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
uint64 Summoner(Creature* creature)
{
    TempSummon* summon = creature->ToTempSummon();
    return summon ? summon->GetSummonerGUID() : 0;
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
    return result && Summoner(result) == player->GetGUID() ? result : nullptr;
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
            uint64 owner = Summoner(me);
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
            Player* player = ObjectAccessor::GetPlayer(*me, Summoner(me));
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
                Player* player = ObjectAccessor::GetPlayer(*me, Summoner(me));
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
