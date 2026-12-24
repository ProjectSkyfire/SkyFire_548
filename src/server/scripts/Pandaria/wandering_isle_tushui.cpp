/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information.
 * The Way of the Tushui: roles, movement, dialogue and timings from build 18019.
 */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "CreatureTextMgr.h"
#include "WorldSession.h"
#include "Chat.h"
#include "TushuiMeditation.h"
#include "tushui_routes.h"
#include <algorithm>
#include <unordered_map>

namespace Tushui
{
constexpr uint32 QuestId = 29414;
constexpr uint32 Phase = 838;
constexpr uint32 Cave = 5848;
constexpr uint32 Bar = 116421;
Position const MeditationPosition = {1135.151f, 3432.941f, 105.615105f, 3.554861f};

bool Active(Player const* player)
{
    return player && player->IsAlive() && player->GetMapId() == 860 &&
        player->GetQuestStatus(QuestId) == QUEST_STATUS_INCOMPLETE;
}

bool InCave(Player const* player)
{
    return player && player->GetMapId() == 860 && player->GetAreaId() == Cave;
}

bool Finished(Player const* player)
{
    return player->GetQuestStatus(QuestId) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(QuestId);
}

bool TurnInAvailable(Player const* player)
{
    return KeepTurnInDetection(player->GetMapId() == 860, Finished(player),
        player->GetQuestStatus(29522) != QUEST_STATUS_NONE);
}

void SayTo(Creature* actor, Player* player, uint8 group, ChatMsg type, uint32 sound = 0)
{
    if (!actor || !player) return;
    std::string text = sCreatureTextMgr->GetLocalizedChatString(actor->GetEntry(), group, 0,
        player->GetSession()->GetSessionDbLocaleIndex());
    if (text.empty()) return;
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, type, Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
    if (sound) actor->PlayDirectSound(sound, player);
}

void Move(Creature* actor, Route const& route)
{
    Movement::PointsArray points(route.points);
    // Launch replaces the first point with the current position. Retain all
    // intermediate points and interrupt/replan at the captured times.
    points.front() = G3D::Vector3(actor->GetPositionX(), actor->GetPositionY(), actor->GetPositionZ());
    float length = 0.0f;
    for (size_t i = 1; i < points.size(); ++i) length += (points[i] - points[i - 1]).length();
    Movement::MoveSplineInit init(actor);
    init.MovebyPath(points);
    init.SetUncompressed();
    init.SetWalk(false);
    init.SetVelocity(route.jump ? 12.0f : std::max(0.1f, length * 1000.0f / route.duration));
    if (route.jump) init.SetParabolic(5.0f, 0.0f);
    init.Launch();
}

bool SceneEntry(uint32 entry)
{
    return entry == 59652 || entry == 59642 || entry == 54856 || entry == 59637 || entry == 61801 || entry == 59649;
}

void Cleanup(Player* player, bool includeGuide = true)
{
    // Despawning changes the player's summon list; traverse a snapshot.
    std::vector<TempSummon*> actors;
    bool resetPower = player->HasAura(Bar);
    for (TempSummon* actor : player->GetSummons())
        if (actor && SceneEntry(actor->GetEntry()) && (includeGuide || actor->GetEntry() != 59652))
        {
            actors.push_back(actor);
            resetPower |= actor->GetEntry() == 59642;
        }
    for (TempSummon* actor : actors) actor->DespawnOrUnsummon();
    if (player->GetMapId() != 860 && !resetPower && !player->IsPhased(Phase) && actors.empty()) return;
    player->RemoveAurasDueToSpell(Bar);
    player->RemoveAurasDueToSpell(102445);
    player->RemoveAurasDueToSpell(128598);
    if (!TurnInAvailable(player))
        player->RemoveAurasDueToSpell(102396);
    if (resetPower) player->SetPower(POWER_ALTERNATE_POWER, 0);
}

void SyncPhase(Player* player)
{
    bool attack = Active(player) && InCave(player);
    bool changed = player->SetPhased(Phase, false, attack);
    if (attack) changed |= player->SetPhased(169, false, false);
    else if (changed || (player->GetMapId() == 860 && player->GetPhases().empty()))
        changed |= player->SetPhased(169, false, true);
    if (changed)
    {
        player->GetSession()->SendSetPhaseShift(player->GetPhases(), player->GetTerrainSwaps(), player->GetWorldMapSwaps());
        player->UpdateObjectVisibility();
    }
}

struct PersonalAI : ScriptedAI
{
    explicit PersonalAI(Creature* creature) : ScriptedAI(creature) { }
    uint64 owner = 0;
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        if (Player* player = summoner->ToPlayer())
        {
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetPhased(Phase, false, true);
            me->SetPhased(169, false, true); // Li Fei's brief fade follows completion.
            me->UpdateObjectVisibility();
        }
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return owner && owner == player->GetGUID(); }
    uint64 GetGUID(int32) const OVERRIDE { return owner; }
};

struct GuideAI : PersonalAI
{
    explicit GuideAI(Creature* creature) : PersonalAI(creature) { }
    uint32 age = 0;
    size_t route = 0;
    bool spoken = false;
    void UpdateAI(uint32 diff) OVERRIDE
    {
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!Active(player) || age >= 18000) { me->DespawnOrUnsummon(); return; }
        age += diff;
        if (!spoken && age >= 905)
        {
            spoken = true;
            SayTo(me, player, 0, ChatMsg::CHAT_MSG_MONSTER_SAY, 27397);
        }
        while (route < sizeof(ApproachRoutes) / sizeof(Route) && age >= ApproachRoutes[route].time)
            Move(me, ApproachRoutes[route++]);
    }
};

struct TroublemakerAI : PersonalAI
{
    explicit TroublemakerAI(Creature* creature) : PersonalAI(creature) { }
    uint64 opponent = 0;
    void SetGUID(uint64 guid, int32 id) OVERRIDE
    {
        if (id != 1) return;
        opponent = guid;
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = ObjectAccessor::GetUnit(*me, opponent)) AttackStart(target);
    }
    bool CanAIAttack(Unit const* who) const OVERRIDE
    {
        if (!who) return false;
        uint64 controller = who->GetCharmerOrOwnerGUID();
        // Both personal defenders can help each other; their AI ownership is
        // independent of Unit ownership/faction and the original target pair.
        if (Creature const* defender = who->ToCreature())
            if (defender->GetEntry() == 59649 && defender->IsAIEnabled && defender->AI()->GetGUID() == owner)
                controller = owner;
        return CanDamageTroublemaker(owner, opponent, who->GetGUID(), controller);
    }
    void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
    {
        if (!attacker || !CanAIAttack(attacker)) damage = 0;
    }
    void UpdateAI(uint32) OVERRIDE
    {
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!Active(player) || !InCave(player)) { me->DespawnOrUnsummon(); return; }
        if (UpdateVictim()) DoMeleeAttackIfReady();
    }
};

struct MonkAI : PersonalAI
{
    explicit MonkAI(Creature* creature) : PersonalAI(creature) { }
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        PersonalAI::IsSummonedBy(summoner);
        if (!owner) return;
        me->SetReactState(REACT_DEFENSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, 0);
        SetCombatMovement(true);
    }
    bool CanAIAttack(Unit const* target) const OVERRIDE
    {
        Creature const* enemy = target ? target->ToCreature() : nullptr;
        return owner && enemy && enemy->GetEntry() == 61801 && enemy->IsAIEnabled && enemy->AI()->GetGUID() == owner;
    }
    void AttackStart(Unit* target) OVERRIDE
    {
        if (!CanAIAttack(target)) return;
        me->SetReactState(REACT_DEFENSIVE);
        if (me->GetVictim() != target) me->AddThreat(target, 1.0f);
        target->SetInCombatWith(me);
        ScriptedAI::AttackStart(target);
    }
    void DamageTaken(Unit* attacker, uint32& damage) OVERRIDE
    {
        if (!CanAIAttack(attacker)) { damage = 0; return; }
        // The background defenders hold the entrance throughout the scene.
        // They do not replace the sixteen attackers assigned to the player.
        if (damage >= me->GetHealth()) damage = me->GetHealth() ? me->GetHealth() - 1 : 0;
    }
    void UpdateAI(uint32) OVERRIDE
    {
        if (!owner) return;
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!Active(player) || !InCave(player)) { me->DespawnOrUnsummon(); return; }
        if (!me->GetVictim() || !me->GetVictim()->IsAlive())
        {
            std::list<Creature*> enemies;
            me->GetCreatureListWithEntryInGrid(enemies, 61801, 55.0f);
            for (Creature* enemy : enemies)
                if (enemy->IsAlive() && CanAIAttack(enemy)) { AttackStart(enemy); break; }
        }
        if (UpdateVictim()) DoMeleeAttackIfReady();
    }
    bool CanBeSeenBy(Player const* player) const OVERRIDE { return !owner || owner == player->GetGUID(); }
};

struct MeditationAI : PersonalAI
{
    explicit MeditationAI(Creature* creature) : PersonalAI(creature) { }
    Meditation clock;
    uint32 outroAge = 0;
    uint64 spirit = 0;
    uint64 monks[2] = {};
    std::vector<uint64> children;
    size_t wave = 0, route = 0, line = 0, ambient = 0;
    bool intro = false, summoned = false, completed = false, faded = false, outro = false;

    Creature* Summon(Player* player, uint32 entry, Position const& pos)
    {
        Creature* actor = player->SummonCreature(entry, pos, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 100000);
        if (actor) children.push_back(actor->GetGUID());
        return actor;
    }
    void IsSummonedBy(Unit* summoner) OVERRIDE
    {
        PersonalAI::IsSummonedBy(summoner);
        if (!owner) return; // The persistent placement is only a scene anchor.
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
        me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
        me->SetStandState(UNIT_STAND_STATE_SIT);
        Player* player = summoner->ToPlayer();
        player->CastSpell(player, Bar, true);
        player->SetMaxPower(POWER_ALTERNATE_POWER, 90);
        player->SetPower(POWER_ALTERNATE_POWER, 0);
        static Position const positions[] = {{1139.731f,3437.199f,105.46117f,0.053302f}, {1141.776f,3431.434f,105.55848f,0.496668f}};
        for (uint8 i = 0; i < 2; ++i)
            if (Creature* monk = Summon(player, 59649, positions[i])) monks[i] = monk->GetGUID();
    }
    uint32 GetData(uint32) const OVERRIDE { return completed ? 1 : 0; }
    void RemoveChildren(bool all)
    {
        for (uint64 guid : children)
            if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                if (all || actor->GetEntry() != 54856) actor->DespawnOrUnsummon();
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (!owner) return;
        Player* player = ObjectAccessor::GetPlayer(*me, owner);
        if (!player || !player->IsAlive() || !InCave(player) ||
            (completed ? !Finished(player) : !Active(player)))
        { RemoveChildren(true); me->DespawnOrUnsummon(); return; }

        if (completed) outroAge += diff;
        Meditation::Result result = completed ? Meditation::Result::Running : clock.Advance(diff, true);
        uint32 age = clock.Elapsed() + outroAge;
        if (!completed) player->SetPower(POWER_ALTERNATE_POWER, std::min(90u, (age + 500) / 1000));
        if (!intro && age >= 8393)
        {
            intro = true;
            SayTo(me, player, 0, ChatMsg::CHAT_MSG_MONSTER_SAY, 27398);
        }
        if (!summoned && age >= 8533)
        {
            summoned = true;
            player->CastSpell(1130.4567f, 3435.9297f, 105.57252f, 102445, true);
            for (TempSummon* actor : player->GetSummons())
                if (actor && actor->GetEntry() == 54856 && actor->IsInWorld())
                { spirit = actor->GetGUID(); children.push_back(spirit); break; }
        }
        Creature* ghost = ObjectAccessor::GetCreature(*me, spirit);
        if (ghost)
        {
            if (!ghost->HasAura(22650)) ghost->CastSpell(ghost, 22650, true);
            while (route < sizeof(SpiritRoutes) / sizeof(Route) && age >= SpiritRoutes[route].time)
                Move(ghost, SpiritRoutes[route++]);
            static uint32 const times[] = {33992, 44444, 56488, 67767, 78125, 84630};
            while (line < sizeof(times) / sizeof(uint32) && age >= times[line])
            {
                ghost->SetFacingToObject(player);
                SayTo(ghost, player, uint8(line++), ChatMsg::CHAT_MSG_MONSTER_EMOTE);
            }
            if (!faded && age >= 90652)
            {
                faded = true;
                SayTo(ghost, player, 6, ChatMsg::CHAT_MSG_MONSTER_EMOTE);
                ghost->DespawnOrUnsummon(1000);
            }
        }
        if (!completed)
        {
            while (wave < sizeof(Waves) / sizeof(Wave) && age >= Waves[wave].time)
            {
                for (Position const* pos : {&Waves[wave].first, &Waves[wave].second})
                    if (Creature* enemy = Summon(player, 59637, *pos)) enemy->AI()->SetGUID(owner, 1);
                ++wave;
            }
            while (ambient < sizeof(AmbientSpawns) / sizeof(AmbientSpawn) && age >= AmbientSpawns[ambient].time)
            {
                AmbientSpawn const& spawn = AmbientSpawns[ambient++];
                if (Creature* monk = ObjectAccessor::GetCreature(*me, monks[spawn.defender]))
                    if (Creature* next = Summon(player, 61801, spawn.position))
                    {
                        next->AI()->SetGUID(monk->GetGUID(), 1);
                        monk->AI()->AttackStart(next);
                    }
            }
        }
        if (result == Meditation::Result::Completed)
        {
            completed = true;
            RemoveChildren(false);
            me->SetVisible(false); // The normal standing cave copy takes over.
            player->KilledMonsterCredit(54856, 0);
            player->RemoveAurasDueToSpell(Bar);
            player->SetPower(POWER_ALTERNATE_POWER, 0);
            player->CastSpell(player, 128598, true);
            player->CastSpell(player, 102396, true);
            SyncPhase(player);
        }
        if (completed && !outro && age >= 92664)
        {
            outro = true;
            if (Creature* aysa = me->FindNearestCreature(54567, 8.0f, true))
                SayTo(aysa, player, 1, ChatMsg::CHAT_MSG_MONSTER_SAY, 27399);
        }
        if (completed && age >= 95000)
        {
            RemoveChildren(true);
            player->RemoveAurasDueToSpell(102445);
            me->DespawnOrUnsummon();
        }
    }
};

struct StationaryAI : ScriptedAI
{
    explicit StationaryAI(Creature* creature) : ScriptedAI(creature) { }
    uint32 timer = 500;
    void Reset() OVERRIDE { me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, 0); }
    bool CanBeSeenBy(Player const* player) const OVERRIDE
    {
        if (me->GetEntry() == 54608) return TurnInAvailable(player);
        if (me->GetHomePosition().GetExactDist2d(1135.158f,3432.9878f) < 5.0f)
            return Finished(player);
        return !Finished(player) && player->GetQuestStatus(QuestId) != QUEST_STATUS_INCOMPLETE;
    }
    void UpdateAI(uint32 diff) OVERRIDE
    {
        if (timer > diff) { timer -= diff; return; }
        timer = 500;
        me->UpdateObjectVisibility();
    }
};

class Questgiver : public CreatureScript
{
public:
    Questgiver() : CreatureScript("npc_aysa_cloudsinger") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new StationaryAI(creature); }
    bool OnQuestAccept(Player* player, Creature*, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() != QuestId) return false;
        Cleanup(player);
        Position const start = {1206.3091f,3507.4636f,86.07356f,6.197825f};
        player->SummonCreature(59652, start, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000);
        player->UpdateObjectVisibility();
        return true;
    }
};

template<class AI> class ActorScript : public CreatureScript
{
public:
    explicit ActorScript(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class MeditationPlayers : public PlayerScript
{
public:
    MeditationPlayers() : PlayerScript("player_tushui_meditation") { }
    std::unordered_map<uint64, uint32> timers;
    void Sync(Player* player)
    {
        bool active = Active(player) && InCave(player);
        bool finishing = false;
        bool running = false;
        for (TempSummon* actor : player->GetSummons())
            if (actor && actor->IsInWorld() && actor->GetEntry() == 59642)
            { running = true; finishing = actor->AI()->GetData(1) != 0; break; }
        if (!active && !(finishing && Finished(player) && InCave(player) && player->IsAlive()))
            Cleanup(player, !Active(player));
        SyncPhase(player);
        if (active && !running)
            player->SummonCreature(59642, MeditationPosition, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 100000);
        // Master has legacy invisibility aura 85096 on his persistent spawn.
        // Retain/reapply its detection after scene cleanup and after relogging.
        if (TurnInAvailable(player) && !player->HasAura(102396))
            player->CastSpell(player, 102396, true);
    }
    void OnLogin(Player* player, bool) OVERRIDE { Cleanup(player); Sync(player); }
    void OnLogout(Player* player) OVERRIDE
    {
        Cleanup(player);
        if (player->GetMapId() == 860) player->RemoveAurasDueToSpell(102396);
        timers.erase(player->GetGUID());
    }
    void OnMapChanged(Player* player) OVERRIDE
    {
        if (player->GetMapId() != 860 && timers.erase(player->GetGUID()))
            player->RemoveAurasDueToSpell(102396);
        Sync(player);
    }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { Sync(player); }
    void OnQuestAdd(Player* player, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QuestId || quest->GetQuestId() == 29522) Sync(player);
    }
    void OnQuestReward(Player* player, Quest const* quest, Object*) OVERRIDE
    {
        if (quest->GetQuestId() == QuestId || quest->GetQuestId() == 29522) Sync(player);
    }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860 && !player->IsPhased(Phase) && !player->HasAura(Bar)) return;
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 250;
        // Quest abandonment has no PlayerScript hook in this core. Poll the
        // authoritative status so cleanup works without moving or relogging.
        Sync(player);
    }
};
}

void AddSC_tushui_meditation()
{
    using namespace Tushui;
    new Questgiver();
    new ActorScript<GuideAI>("npc_tushui_aysa_guide");
    new ActorScript<MeditationAI>("npc_aysa_meditation");
    new ActorScript<PersonalAI>("npc_li_fei");
    new ActorScript<TroublemakerAI>("npc_tushui_troublemaker");
    new ActorScript<MonkAI>("npc_tushui_cave_monk");
    new ActorScript<StationaryAI>("npc_tushui_master_shang_xi");
    new MeditationPlayers();
}
