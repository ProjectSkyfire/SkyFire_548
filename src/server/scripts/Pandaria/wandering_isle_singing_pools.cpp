/*
 * Project SkyFire - see LICENSE.md.
 * Pool/curse mappings cross-checked with the user-provided build 18019 capture
 * and the GPL WanderingIsland East scripts from alexkulya/pandaria_5.4.8.
 */
#include "ScriptMgr.h"
#include "Player.h"
#include "DBCStores.h"
#include "SingingPoolCurses.h"
#include "SingingPoolStory.h"
#include "ScriptedCreature.h"
#include <unordered_map>

namespace
{
WanderingIsle::PoolStoryProgress StoryProgress(Player const* player)
{
    auto started = [player](uint32 quest)
    {
        return player->GetQuestStatus(quest) != QUEST_STATUS_NONE || player->GetQuestRewardStatus(quest);
    };
    return {player->GetQuestStatus(29678) != QUEST_STATUS_NONE,
        player->GetQuestObjectiveCounter(251734) != 0,
        player->GetQuestStatus(29678) == QUEST_STATUS_COMPLETE,
        player->GetQuestRewardStatus(29678), started(29679), started(29680)};
}

class SingingPoolActor : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetMapId() != 860) return true;
            Position const& home = me->GetHomePosition();
            return WanderingIsle::PoolActorVisible(WanderingIsle::PoolActorLocation(
                me->GetEntry(), home.GetPositionX(), home.GetPositionY()), StoryProgress(player));
        }
    };
public:
    SingingPoolActor() : CreatureScript("npc_singing_pool_story_actor") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class SingingPoolStoryPlayers : public PlayerScript
{
    struct State { uint32 timer = 0; bool known = false, reflection = false; };
    std::unordered_map<uint64, State> states;
    void Sync(Player* player)
    {
        if (player->GetMapId() != 860) return;
        if (player->IsAlive() && player->GetQuestStatus(29678) == QUEST_STATUS_INCOMPLETE &&
            !player->GetQuestObjectiveCounter(251733))
            if (AreaTriggerEntry const* trigger = sAreaTriggerStore.LookupEntry(7783))
            {
                WanderingIsle::PoolVolume volume{trigger->x, trigger->y, trigger->z, trigger->radius,
                    trigger->box_x, trigger->box_y, trigger->box_z, trigger->box_orientation};
                if (volume.Contains(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()))
                    player->CastSpell(player, 108590, true);
            }
        State& state = states[player->GetGUID()];
        bool reflection = WanderingIsle::AtReflectionStage(StoryProgress(player));
        if (!state.known || state.reflection != reflection)
        {
            state.known = true; state.reflection = reflection;
            player->UpdateObjectVisibility();
        }
    }
public:
    SingingPoolStoryPlayers() : PlayerScript("player_singing_pool_story") { }
    void OnLogin(Player* player, bool) OVERRIDE { Sync(player); }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnMapChanged(Player* player) OVERRIDE { Sync(player); }
    void OnQuestAdd(Player* player, Quest const*) OVERRIDE { Sync(player); }
    void OnQuestReward(Player* player, Quest const*, Object*) OVERRIDE { Sync(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        State& state = states[player->GetGUID()];
        if (state.timer > diff) { state.timer -= diff; return; }
        state.timer = 250;
        Sync(player);
    }
};

uint32 DesiredCurse(Player const* player)
{
    if (!WanderingIsle::CanUsePoolCurse(player->GetMapId() == 860,
        player->IsAlive(), player->GetVehicle() != nullptr, player->IsFlying())) return 0;

    // These client volumes follow the shallow water surface, including their
    // vertical limits. IsInWater() requires swimming in this core and misses
    // wading; using it would leave this pool's ankle-deep water unimplemented.
    WanderingIsle::PoolRegion regions[sizeof(WanderingIsle::SingingPoolBindings)/sizeof(WanderingIsle::PoolCurseBinding)];
    std::size_t count = 0;
    for (auto const& pool : WanderingIsle::SingingPoolBindings)
        if (AreaTriggerEntry const* trigger = sAreaTriggerStore.LookupEntry(pool.trigger))
        {
            WanderingIsle::PoolVolume volume{trigger->x,trigger->y,trigger->z,trigger->radius,
                trigger->box_x,trigger->box_y,trigger->box_z,trigger->box_orientation};
            regions[count++] = {volume, pool.spell};
        }
    return WanderingIsle::CurseAt(regions, count, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
}

void SyncCurse(Player* player)
{
    uint32 desired = DesiredCurse(player);
    for (uint32 spell : WanderingIsle::SingingPoolSpells)
        if (spell != desired) player->RemoveAurasDueToSpell(spell);
    // Repeated enter/leave notifications must not toggle a valid curse off.
    // The native spell supplies its own transformation and speed modifiers.
    if (desired && !player->HasAura(desired)) player->CastSpell(player, desired, true);
}

class SingingPoolTrigger : public AreaTriggerScript
{
public:
    SingingPoolTrigger() : AreaTriggerScript("at_wandering_isle_pool_curse") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const*) OVERRIDE
    {
        SyncCurse(player);
        return true;
    }
};

class SingingPoolPlayers : public PlayerScript
{
    std::unordered_map<uint64, uint32> timers;
public:
    SingingPoolPlayers() : PlayerScript("player_wandering_isle_pool_curses") { }
    void OnLogin(Player* player, bool) OVERRIDE { SyncCurse(player); }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnMapChanged(Player* player) OVERRIDE { SyncCurse(player); }
    void OnUpdateZone(Player* player, uint32, uint32) OVERRIDE { SyncCurse(player); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 250;
        SyncCurse(player); // Also recovers a login already standing in a pool.
    }
};
}

void AddSC_singing_pool_curses()
{
    new SingingPoolActor();
    new SingingPoolStoryPlayers();
    new SingingPoolTrigger();
    new SingingPoolPlayers();
}
