/*
 * Project SkyFire - see LICENSE.md.
 * Pool/curse mappings cross-checked with the user-provided build 18019 capture
 * and the GPL WanderingIsland East scripts from alexkulya/pandaria_5.4.8.
 */
#include "ScriptMgr.h"
#include "Player.h"
#include "DBCStores.h"
#include "SingingPoolCurses.h"
#include <unordered_map>

namespace
{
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
    new SingingPoolTrigger();
    new SingingPoolPlayers();
}
