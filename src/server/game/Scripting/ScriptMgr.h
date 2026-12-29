/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SC_SCRIPTMGR_H
#define SC_SCRIPTMGR_H

#include "Common.h"
#include "Platform/Singleton.h"
#include <atomic>

#include "DBCStores.h"
#include "SharedDefines.h"
#include "Weather.h"
#include "World.h"

class AuctionHouseObject;
class AuraScript;
class Battleground;
class BattlegroundQueue;
class Battlefield;
class BattlegroundMap;
class Channel;
class ChatCommand;
class DamageInfo;
class Battleground;
struct SpellDestination;
class Aura;
class AuraEffect;
class DispelInfo;
class ProcEventInfo;
class Creature;
class CreatureAI;
class DynamicObject;
class GameObject;
class GameObjectAI;
class Guild;
class GridMap;
class Group;
class IAreaTrigger;
class InstanceMap;
class InstanceScript;
class Item;
class Map;
class OutdoorPvP;
class Player;
class Quest;
class ScriptMgr;
class Spell;
class SpellScript;
class SpellCastTargets;
class Transport;
class Unit;
class Vehicle;
class WorldPacket;
class WorldSocket;
class WorldObject;

struct AuctionEntry;
struct ConditionSourceInfo;
struct Condition;
struct ItemTemplate;
struct MovementInfo;

enum class PlayerMovementChange
{
    Teleport,
    Speed,
    Spline
};
struct OutdoorPvPData;

#define VISIBLE_RANGE       166.0f                          //MAX visible range (size of grid)

struct TSpellSummary
{
    uint8 Targets;                                          // set of enum SelectTarget
    uint8 Effects;                                          // set of enum SelectEffect
};

/*
    @todo Add more script type classes.

    MailScript
    SessionScript
    CollisionScript
    ArenaTeamScript

*/

/*
    Standard procedure when adding new script type classes:

    First of all, define the actual class, and have it inherit from ScriptObject, like so:

    class MyScriptType : public ScriptObject
    {
        uint32 _someId;

        private:
            void RegisterSelf();

        protected:
            MyScriptType(const char* name, uint32 someId)
                : ScriptObject(name), _someId(someId)
            {
                ScriptRegistry<MyScriptType>::AddScript(this);
            }

        public:
            // If a virtual function in your script type class is not necessarily
            // required to be overridden, just declare it virtual with an empty
            // body. If, on the other hand, it's logical only to override it (i.e.
            // if it's the only method in the class), make it pure virtual, by adding
            // = 0 to it.
            virtual void OnSomeEvent(uint32 someArg1, std::string& someArg2) { }

            // This is a pure virtual function:
            virtual void OnAnotherEvent(uint32 someArg) = 0;
    }

    Next, you need to add a specialization for ScriptRegistry. Put this in the bottom of
    ScriptMgr.cpp:

    template class ScriptRegistry<MyScriptType>;

    Now, add a cleanup routine in ScriptMgr::~ScriptMgr:

    SCR_CLEAR(MyScriptType);

    Now your script type is good to go with the script system. What you need to do now
    is add functions to ScriptMgr that can be called from the core to actually trigger
    certain events. For example, in ScriptMgr.h:

    void OnSomeEvent(uint32 someArg1, std::string& someArg2);
    void OnAnotherEvent(uint32 someArg);

    In ScriptMgr.cpp:

    void ScriptMgr::OnSomeEvent(uint32 someArg1, std::string& someArg2)
    {
        FOREACH_SCRIPT(MyScriptType)->OnSomeEvent(someArg1, someArg2);
    }

    void ScriptMgr::OnAnotherEvent(uint32 someArg)
    {
        FOREACH_SCRIPT(MyScriptType)->OnAnotherEvent(someArg1, someArg2);
    }

    Now you simply call these two functions from anywhere in the core to trigger the
    event on all registered scripts of that type.
*/

class ScriptObject
{
    friend class ScriptMgr;

public:
    // Do not override this in scripts; it should be overridden by the various script type classes. It indicates
    // whether or not this script type must be assigned in the database.
    virtual bool IsDatabaseBound() const { return false; }

    const std::string& GetName() const { return _name; }

protected:
    ScriptObject(const char* name)
        : _name(name) { }

    virtual ~ScriptObject() { }

private:
    const std::string _name;
};

template<class TObject> class UpdatableScript
{
protected:
    UpdatableScript() { }
    virtual ~UpdatableScript() { }
public:
    virtual void OnUpdate(TObject* /*obj*/, uint32 /*diff*/) { }
};

class SpellScriptLoader : public ScriptObject
{
protected:
    SpellScriptLoader(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Should return a fully valid SpellScript pointer.
    virtual SpellScript* GetSpellScript() const { return NULL; }

    // Should return a fully valid AuraScript pointer.
    virtual AuraScript* GetAuraScript() const { return NULL; }
};

class ServerScript : public ScriptObject
{
protected:
    ServerScript(const char* name);

public:
    // Called when reactive socket I/O is started (WorldSocketMgr).
    virtual void OnNetworkStart() { }

    // Called when reactive I/O is stopped.
    virtual void OnNetworkStop() { }

    // Called when a remote socket establishes a connection to the server. Do not store the socket object.
    virtual void OnSocketOpen(WorldSocket* /*socket*/) { }

    // Called when a socket is closed. Do not store the socket object, and do not rely on the connection
    // being open; it is not.
    virtual void OnSocketClose(WorldSocket* /*socket*/, bool /*wasNew*/) { }

    // Called when a packet is sent to a client. The packet object is a copy of the original packet, so reading
    // and modifying it is safe.
    virtual void OnPacketSend(WorldSocket* /*socket*/, WorldPacket& /*packet*/) { }

    // Called when a (valid) packet is received by a client. The packet object is a copy of the original packet, so
    // reading and modifying it is safe.
    virtual void OnPacketReceive(WorldSocket* /*socket*/, WorldPacket& /*packet*/) { }

    // Called when an invalid (unknown opcode) packet is received by a client. The packet is a reference to the orignal
    // packet; not a copy. This allows you to actually handle unknown packets (for whatever purpose).
    virtual void OnUnknownPacketReceive(WorldSocket* /*socket*/, WorldPacket& /*packet*/) { }
};

class WorldScript : public ScriptObject
{
protected:
    WorldScript(const char* name);

public:
    // Called when the open/closed state of the world changes.
    virtual void OnOpenStateChange(bool /*open*/) { }

    // Called after the world configuration is (re)loaded.
    virtual void OnConfigLoad(bool /*reload*/) { }

    // Called before the message of the day is changed.
    virtual void OnMotdChange(std::string& /*newMotd*/) { }

    // Called when a world shutdown is initiated.
    virtual void OnShutdownInitiate(ShutdownExitCode /*code*/, ShutdownMask /*mask*/) { }

    // Called when a world shutdown is cancelled.
    virtual void OnShutdownCancel() { }

    // Called on every world tick (don't execute too heavy code here).
    virtual void OnUpdate(uint32 /*diff*/) { }

    // Called when a world game event starts or stops.
    virtual void OnGameEvent(bool /*start*/, uint16 /*eventId*/) { }

    // Called when the world is started.
    virtual void OnStartup() { }

    // Called when the world is actually shut down.
    virtual void OnShutdown() { }
};

class FormulaScript : public ScriptObject
{
protected:
    FormulaScript(const char* name);

public:
    // Called after calculating honor.
    virtual void OnHonorCalculation(float& /*honor*/, uint8 /*level*/, float /*multiplier*/) { }

    // Called after gray level calculation.
    virtual void OnGrayLevelCalculation(uint8& /*grayLevel*/, uint8 /*playerLevel*/) { }

    // Called after calculating experience color.
    virtual void OnColorCodeCalculation(XPColorChar& /*color*/, uint8 /*playerLevel*/, uint8 /*mobLevel*/) { }

    // Called after calculating zero difference.
    virtual void OnZeroDifferenceCalculation(uint8& /*diff*/, uint8 /*playerLevel*/) { }

    // Called after calculating base experience gain.
    virtual void OnBaseGainCalculation(uint32& /*gain*/, uint8 /*playerLevel*/, uint8 /*mobLevel*/, ContentLevels /*content*/) { }

    // Called after calculating experience gain.
    virtual void OnGainCalculation(uint32& /*gain*/, Player* /*player*/, Unit* /*unit*/) { }

    // Called when calculating the experience rate for group experience.
    virtual void OnGroupRateCalculation(float& /*rate*/, uint32 /*count*/, bool /*isRaid*/) { }
};

template<class TMap> class MapScript : public UpdatableScript<TMap>
{
    MapEntry const* _mapEntry;

protected:
    MapScript(uint32 mapId)
        : _mapEntry(sMapStore.LookupEntry(mapId))
    {
        if (!_mapEntry)
            SF_LOG_ERROR("scripts", "Invalid MapScript for %u; no such map ID.", mapId);
    }

public:
    // Gets the MapEntry structure associated with this script. Can return NULL.
    MapEntry const* GetEntry() { return _mapEntry; }

    // Called when the map is created.
    virtual void OnCreate(TMap* /*map*/) { }

    // Called just before the map is destroyed.
    virtual void OnDestroy(TMap* /*map*/) { }

    // Called when a grid map is loaded.
    virtual void OnLoadGridMap(TMap* /*map*/, GridMap* /*gmap*/, uint32 /*gx*/, uint32 /*gy*/) { }

    // Called when a grid map is unloaded.
    virtual void OnUnloadGridMap(TMap* /*map*/, GridMap* /*gmap*/, uint32 /*gx*/, uint32 /*gy*/) { }

    // Called when a player enters the map.
    virtual void OnPlayerEnter(TMap* /*map*/, Player* /*player*/) { }

    // Called when a player leaves the map.
    virtual void OnPlayerLeave(TMap* /*map*/, Player* /*player*/) { }
};

// Global lifecycle hooks for modules, independent of database-bound map scripts.
class GlobalScript : public ScriptObject
{
protected:
    GlobalScript(char const* name);
public:
    virtual bool OnCommand(Player* /*player*/, char const* /*text*/) { return true; }
    virtual void OnMapCreate(Map* /*map*/) { }
    virtual void OnMapDestroy(Map* /*map*/) { }
    virtual void OnMapUpdate(Map* /*map*/, uint32 /*diff*/) { }
    virtual InstanceScript* GetInstanceScript(InstanceMap* /*map*/) { return nullptr; }
    virtual CreatureAI* GetCreatureAI(Creature* /*creature*/) { return nullptr; }
    virtual GameObjectAI* GetGameObjectAI(GameObject* /*object*/) { return nullptr; }
    virtual bool OnGossipHello(Player* player, Creature* creature) { return false; }
    virtual bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) { return false; }
    virtual bool OnGossipSelectCode(Player* player, Creature* creature, uint32 sender, uint32 action, const char* code) { return false; }
    virtual bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) { return false; }
    virtual bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 opt) { return false; }
    virtual bool OnQuestAccept(Player* player, Item* item, Quest const* quest) { return false; }
    virtual bool OnItemUse(Player* player, Item* item, SpellCastTargets const& targets) { return false; }
    virtual bool OnItemExpire(Player* player, ItemTemplate const* proto) { return false; }
    virtual bool OnAreaTrigger(Player* player, AreaTriggerEntry const* trigger) { return false; }
    virtual void OnBeforeCast(Spell* spell) {  }
    virtual void OnAfterCast(Spell* spell) {  }
    virtual uint32 OnCheckCast(Spell* spell) { return uint32(SpellCastResult::SPELL_CAST_OK); }
    virtual void OnSpellCast(Spell* spell, bool skipCheck) {  }
    virtual void OnObjectAreaTargetSelect(Spell* spell, uint8 index, std::list<WorldObject*>& targets) {  }
    virtual void OnObjectTargetSelect(Spell* spell, uint8 index, WorldObject*& target) {  }
    virtual void OnDestinationTargetSelect(Spell* spell, uint8 index, SpellDestination& target) {  }
    virtual void OnBeforeSpellHit(Spell* spell, uint8 miss) {  }
    virtual void OnSpellHit(Spell* spell) {  }
    virtual void OnAfterSpellHit(Spell* spell) {  }
    virtual bool OnEffectLaunch(Spell* spell, uint8 index, uint8 mode, bool preventDefault) { return preventDefault; }
    virtual bool OnEffectLaunchTarget(Spell* spell, uint8 index, uint8 mode, bool preventDefault) { return preventDefault; }
    virtual bool OnEffectHit(Spell* spell, uint8 index, uint8 mode, bool preventDefault) { return preventDefault; }
    virtual bool OnEffectHitTarget(Spell* spell, uint8 index, uint8 mode, bool preventDefault) { return preventDefault; }
    virtual void OnAuraDispel(Aura* aura, DispelInfo* info) {  }
    virtual bool OnAuraApplication(Aura* aura, AuraEffect const* effect, Unit* target, uint8 mode, bool apply) { return false; }
    virtual bool OnPeriodicTick(Aura* aura, AuraEffect const* effect, Unit* target) { return false; }
    virtual void OnPeriodicUpdate(Aura* aura, AuraEffect const* effect) {  }
    virtual void OnAuraCalcAmount(Aura* aura, AuraEffect const* effect, int32& amount, bool& recalculate) {  }
    virtual void OnCalcPeriodic(Aura* aura, AuraEffect const* effect, bool& periodic, int32& amplitude) {  }
    virtual bool OnAuraCanProc(Aura* aura, ProcEventInfo& info) { return true; }
    virtual bool OnAuraProc(Aura* aura, ProcEventInfo& info) { return false; }
    virtual bool OnChat(Player* player, ChatMsg type, Language lang, std::string& msg) { return true; }
    virtual bool OnChat(Player* player, ChatMsg type, Language lang, std::string& msg, Player* receiver) { return true; }
    virtual bool OnChat(Player* player, ChatMsg type, Language lang, std::string& msg, Group* group) { return true; }
    virtual bool OnChat(Player* player, ChatMsg type, Language lang, std::string& msg, Guild* guild) { return true; }
    virtual bool OnChat(Player* player, ChatMsg type, Language lang, std::string& msg, Channel* channel) { return true; }
    virtual void OnRepop(Player* player) {  }
    virtual void OnLearnSpell(Player* player, uint32 spell) {  }
    virtual void OnLearnTalents(Player* player, uint32 talent, uint32 rank, uint32 spell) {  }
    virtual void OnUpdateArea(Player* player, uint32 oldArea, uint32 newArea) {  }
    virtual void OnSkillChange(Player* player, uint32 skill, uint32& value) {  }
    virtual void OnPlayerEnterCombat(Player* player, Unit* enemy) {  }
    virtual void OnPlayerLeaveCombat(Player* player) {  }
    virtual void OnPlayerKilledByEnvironment(Player* player, uint8 type) {  }
    virtual void OnAchievementComplete(Player* player, uint32 achievement) {  }
    virtual void OnDiscoverArea(Player* player, uint32 area) {  }
    virtual void OnQuestStatusChanged(Player* player, uint32 quest, uint8 status) {  }
    virtual void OnQuestAbandon(Player* player, uint32 quest) {  }
    virtual void OnResurrected(Player* player) {  }
    virtual bool OnPacketReceiveFilter(WorldSession* session, WorldPacket& packet) { return true; }
    virtual bool OnPacketSendFilter(WorldSession* session, WorldPacket const& packet) { return true; }
    virtual void OnBGCreate(Battleground* bg) {  }
    virtual void OnBGStart(Battleground* bg) {  }
    virtual void OnBGDestroy(Battleground* bg) {  }
    virtual void OnBGEnd(Battleground* bg, uint32 winner) {  }
    virtual void OnGroupCreate(Group* group, uint64 leader, uint8 type) {  }
    virtual bool OnGroupAccept(Group* group, Player* player) { return true; }
    virtual bool OnTradeInit(Player* player, Player* target) { return true; }
    virtual bool OnTradeAccept(Player* player, Player* target) { return true; }
    virtual bool OnSendMail(Player* player, uint64 recipient) { return true; }
    virtual void OnItemAdded(Player* player, Item* item) {  }
    virtual void OnItemRemoved(Player* player, Item* item) {  }
    virtual void OnItemEquipped(Player* player, Item* item, uint8 slot) {  }
    virtual void OnItemUnequipped(Player* player, Item* item, uint8 slot) {  }
    virtual uint32 OnCanUseItem(Player const* player, uint32 item) { return 0; }
    virtual void OnLootReceived(Player* player, Item* item, uint32 count) {  }
    virtual void OnLootMoney(Player* player, uint32 amount) {  }
    virtual void OnCreatureAdded(Creature* object) {  }
    virtual void OnCreatureRemoved(Creature* object) {  }
    virtual void OnCreatureDeleted(Creature* object) {  }
    virtual void OnGameObjectAdded(GameObject* object) {  }
    virtual void OnGameObjectRemoved(GameObject* object) {  }
    virtual void OnGameObjectDeleted(GameObject* object) {  }
    virtual void OnMapPlayerEnter(Map* map, Player* player) {  }
    virtual void OnMapPlayerLeave(Map* map, Player* player) {  }
    virtual void OnObjectDamaged(GameObject* object, Player* player) {  }
    virtual void OnObjectDestroyed(GameObject* object, Player* player) {  }
    virtual void OnObjectStateChanged(GameObject* object, uint32 state) {  }
    virtual void OnObjectLootChanged(GameObject* object, uint32 state) {  }
    virtual bool OnObjectUse(Player* player, GameObject* object) { return false; }
    virtual void OnDummyItem(Unit* caster, uint32 spell, uint8 index, Item* target) {  }
    virtual void OnDummyCreature(Unit* caster, uint32 spell, uint8 index, Creature* target) {  }
    virtual void OnDummyGameObject(Unit* caster, uint32 spell, uint8 index, GameObject* target) {  }
    virtual void OnWeatherChanged(Weather* weather, uint32 state, float grade) {  }
    virtual void OnCreatureDialog(Player* player, Creature* object) {  }
    virtual void OnGameObjectDialog(Player* player, GameObject* object) {  }
    virtual void OnEffectCalcAbsorb(Spell* spell, DamageInfo const& info, uint32& resist, int32& absorb) {  }
    virtual void OnItemGossipSelected(Player* player, Item* item, uint32 sender, uint32 action, std::string const& code) {  }
    virtual void OnPlayerGossipSelected(Player* player, uint32 menu, uint32 sender, uint32 action, std::string const& code) {  }
    virtual void OnGameEventStart(uint32 event) {  }
    virtual void OnGameEventStop(uint32 event) {  }
    virtual void OnGridLoad(Map* map) {  }
    virtual void OnGridUnload(Map* map) {  }
};

class WorldMapScript : public ScriptObject, public MapScript<Map>
{
protected:
    WorldMapScript(const char* name, uint32 mapId);
};

class InstanceMapScript : public ScriptObject, public MapScript<InstanceMap>
{
protected:
    InstanceMapScript(const char* name, uint32 mapId);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Gets an InstanceScript object for this instance.
    virtual InstanceScript* GetInstanceScript(InstanceMap* /*map*/) const { return NULL; }
};

class BattlegroundMapScript : public ScriptObject, public MapScript<BattlegroundMap>
{
protected:
    BattlegroundMapScript(const char* name, uint32 mapId);
};

class ItemScript : public ScriptObject
{
protected:
    ItemScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when a dummy spell effect is triggered on the item.
    virtual bool OnDummyEffect(Unit* /*caster*/, uint32 /*spellId*/, SpellEffIndex /*effIndex*/, Item* /*target*/) { return false; }

    // Called when a player accepts a quest from the item.
    virtual bool OnQuestAccept(Player* /*player*/, Item* /*item*/, Quest const* /*quest*/) { return false; }

    // Called when a player uses the item.
    virtual bool OnUse(Player* /*player*/, Item* /*item*/, SpellCastTargets const& /*targets*/) { return false; }

    // Called when the item expires (is destroyed).
    virtual bool OnExpire(Player* /*player*/, ItemTemplate const* /*proto*/) { return false; }
};

class UnitScript : public ScriptObject
{
protected:
    UnitScript(const char* name, bool addToScripts = true);

public:
    // Called when a unit deals healing to another unit
    virtual void OnHeal(Unit* /*healer*/, Unit* /*reciever*/, uint32& /*gain*/) { }

    // Called when a unit deals damage to another unit
    virtual void OnDamage(Unit* /*attacker*/, Unit* /*victim*/, uint32& /*damage*/) { }

    // Called when DoT's Tick Damage is being Dealt
    virtual void ModifyPeriodicDamageAurasTick(Unit* /*target*/, Unit* /*attacker*/, uint32& /*damage*/) { }

    // Called when Melee Damage is being Dealt
    virtual void ModifyMeleeDamage(Unit* /*target*/, Unit* /*attacker*/, uint32& /*damage*/) { }

    // Called when Spell Damage is being Dealt
    virtual void ModifySpellDamageTaken(Unit* /*target*/, Unit* /*attacker*/, int32& /*damage*/) { }
};

class CreatureScript : public UnitScript, public UpdatableScript<Creature>
{
protected:
    CreatureScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when a dummy spell effect is triggered on the creature.
    virtual bool OnDummyEffect(Unit* /*caster*/, uint32 /*spellId*/, SpellEffIndex /*effIndex*/, Creature* /*target*/) { return false; }

    // Called when a player opens a gossip dialog with the creature.
    virtual bool OnGossipHello(Player* /*player*/, Creature* /*creature*/) { return false; }

    // Called when a player selects a gossip item in the creature's gossip menu.
    virtual bool OnGossipSelect(Player* /*player*/, Creature* /*creature*/, uint32 /*sender*/, uint32 /*action*/) { return false; }

    // Called when a player selects a gossip with a code in the creature's gossip menu.
    virtual bool OnGossipSelectCode(Player* /*player*/, Creature* /*creature*/, uint32 /*sender*/, uint32 /*action*/, const char* /*code*/) { return false; }

    // Called when a player accepts a quest from the creature.
    virtual bool OnQuestAccept(Player* /*player*/, Creature* /*creature*/, Quest const* /*quest*/) { return false; }

    // Called when a player selects a quest in the creature's quest menu.
    virtual bool OnQuestSelect(Player* /*player*/, Creature* /*creature*/, Quest const* /*quest*/) { return false; }

    // Called when a player completes a quest with the creature.
    virtual bool OnQuestComplete(Player* /*player*/, Creature* /*creature*/, Quest const* /*quest*/) { return false; }

    // Called when a player selects a quest reward.
    virtual bool OnQuestReward(Player* /*player*/, Creature* /*creature*/, Quest const* /*quest*/, uint32 /*opt*/) { return false; }

    // Called when the dialog status between a player and the creature is requested.
    virtual uint32 GetDialogStatus(Player* /*player*/, Creature* /*creature*/) { return 100; }

    // Called when a CreatureAI object is needed for the creature.
    virtual CreatureAI* GetAI(Creature* /*creature*/) const { return NULL; }
};

class GameObjectScript : public ScriptObject, public UpdatableScript<GameObject>
{
protected:
    GameObjectScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when a dummy spell effect is triggered on the gameobject.
    virtual bool OnDummyEffect(Unit* /*caster*/, uint32 /*spellId*/, SpellEffIndex /*effIndex*/, GameObject* /*target*/) { return false; }

    // Called when a player opens a gossip dialog with the gameobject.
    virtual bool OnGossipHello(Player* /*player*/, GameObject* /*go*/) { return false; }

    // Called when a player selects a gossip item in the gameobject's gossip menu.
    virtual bool OnGossipSelect(Player* /*player*/, GameObject* /*go*/, uint32 /*sender*/, uint32 /*action*/) { return false; }

    // Called when a player selects a gossip with a code in the gameobject's gossip menu.
    virtual bool OnGossipSelectCode(Player* /*player*/, GameObject* /*go*/, uint32 /*sender*/, uint32 /*action*/, const char* /*code*/) { return false; }

    // Called when a player accepts a quest from the gameobject.
    virtual bool OnQuestAccept(Player* /*player*/, GameObject* /*go*/, Quest const* /*quest*/) { return false; }

    // Called when a player selects a quest reward.
    virtual bool OnQuestReward(Player* /*player*/, GameObject* /*go*/, Quest const* /*quest*/, uint32 /*opt*/) { return false; }

    // Called when the dialog status between a player and the gameobject is requested.
    virtual uint32 GetDialogStatus(Player* /*player*/, GameObject* /*go*/) { return 100; }

    // Called when the game object is destroyed (destructible buildings only).
    virtual void OnDestroyed(GameObject* /*go*/, Player* /*player*/) { }

    // Called when the game object is damaged (destructible buildings only).
    virtual void OnDamaged(GameObject* /*go*/, Player* /*player*/) { }

    // Called when the game object loot state is changed.
    virtual void OnLootStateChanged(GameObject* /*go*/, uint32 /*state*/, Unit* /*unit*/) { }

    // Called when the game object state is changed.
    virtual void OnGameObjectStateChanged(GameObject* /*go*/, uint32 /*state*/) { }

    // Called when a GameObjectAI object is needed for the gameobject.
    virtual GameObjectAI* GetAI(GameObject* /*go*/) const { return NULL; }
};

class AreaTriggerScript : public ScriptObject
{
protected:
    AreaTriggerScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when the area trigger is activated by a player.
    virtual bool OnTrigger(Player* /*player*/, AreaTriggerEntry const* /*trigger*/) { return false; }
};

class SpellAreaTriggerScript : public ScriptObject
{
protected:
    SpellAreaTriggerScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when a spell area trigger with this script is added to the world
    virtual IAreaTrigger* GetInterface() const { return NULL; }
};

class BattlegroundScript : public ScriptObject
{
protected:
    BattlegroundScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Should return a fully valid Battleground object for the type ID.
    virtual Battleground* GetBattleground() const = 0;
};

// Optional PvP extensions. Unhandled selection always uses the native queue logic.
class PvPScript : public ScriptObject
{
protected:
    explicit PvPScript(char const* name);
public:
    bool IsDatabaseBound() const override { return false; }
    virtual bool SelectBGGroups(BattlegroundQueue*, Battleground*, uint8, uint32, uint32, bool) { return false; }
    virtual bool CanJoinBG(Player*, Group*) { return true; }
    virtual bool HandleBGQueueAnnounce(BattlegroundQueue*, Battleground*, Player*, uint8, uint32, uint32) { return false; }
    virtual void BeforeBGAddPlayer(Battleground*, Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void AfterBGAddPlayer(Battleground*, Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void AfterBGRemovePlayer(Battleground*, Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void BeforeBGStart(Battleground*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void OnFactionUpdate(Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void OnResurrect(Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void BeforeTeamChat(Player*, ChatMsg, Language&) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void BeforeReputation(Player*, uint32&, int32&, bool) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void BeforeBFEnter(Battlefield*, Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void BeforeBFJoin(Battlefield*, Player*, TeamId&) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void AfterBFJoin(Battlefield*, Player*, bool) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void AfterBFLeave(Battlefield*, Player*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void BeforeBFEnd(Battlefield*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void AfterBFEnd(Battlefield*) { /* Optional notification; the default leaves core behavior unchanged. */ }
    virtual void OnBFKill(Battlefield*, Player*, Unit*) { /* Optional notification; the default leaves core behavior unchanged. */ }
};

class OutdoorPvPScript : public ScriptObject
{
protected:
    OutdoorPvPScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Should return a fully valid OutdoorPvP object for the type ID.
    virtual OutdoorPvP* GetOutdoorPvP() const = 0;
};

class CommandScript : public ScriptObject
{
protected:
    CommandScript(const char* name);

public:
    // Optional additions to an existing command tree after all scripts register.
    virtual void ModifyCommands(std::vector<ChatCommand>&) const { /* No command additions by default. */ }
    // Should return a pointer to a valid command table (ChatCommand array) to be used by ChatHandler.
    virtual std::vector<ChatCommand> GetCommands() const = 0;
};

class WeatherScript : public ScriptObject, public UpdatableScript<Weather>
{
protected:
    WeatherScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when the weather changes in the zone this script is associated with.
    virtual void OnChange(Weather* /*weather*/, WeatherState /*state*/, float /*grade*/) { }
};

class AuctionHouseScript : public ScriptObject
{
protected:
    AuctionHouseScript(const char* name);

public:
    // Called when an auction is added to an auction house.
    virtual void OnAuctionAdd(AuctionHouseObject* /*ah*/, AuctionEntry* /*entry*/) { }

    // Called when an auction is removed from an auction house.
    virtual void OnAuctionRemove(AuctionHouseObject* /*ah*/, AuctionEntry* /*entry*/) { }

    // Called when an auction was succesfully completed.
    virtual void OnAuctionSuccessful(AuctionHouseObject* /*ah*/, AuctionEntry* /*entry*/) { }

    // Called when an auction expires.
    virtual void OnAuctionExpire(AuctionHouseObject* /*ah*/, AuctionEntry* /*entry*/) { }
};

class ConditionScript : public ScriptObject
{
protected:
    ConditionScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when a single condition is checked for a player.
    virtual bool OnConditionCheck(Condition* /*condition*/, ConditionSourceInfo& /*sourceInfo*/) { return true; }
};

class VehicleScript : public ScriptObject
{
protected:
    VehicleScript(const char* name);

public:
    // Called after a vehicle is installed.
    virtual void OnInstall(Vehicle* /*veh*/) { }

    // Called after a vehicle is uninstalled.
    virtual void OnUninstall(Vehicle* /*veh*/) { }

    // Called when a vehicle resets.
    virtual void OnReset(Vehicle* /*veh*/) { }

    // Called after an accessory is installed in a vehicle.
    virtual void OnInstallAccessory(Vehicle* /*veh*/, Creature* /*accessory*/) { }

    // Called after a passenger is added to a vehicle.
    virtual void OnAddPassenger(Vehicle* /*veh*/, Unit* /*passenger*/, int8 /*seatId*/) { }

    // Called after a passenger is removed from a vehicle.
    virtual void OnRemovePassenger(Vehicle* /*veh*/, Unit* /*passenger*/) { }
};

class DynamicObjectScript : public ScriptObject, public UpdatableScript<DynamicObject>
{
protected:
    DynamicObjectScript(const char* name);
};

class TransportScript : public ScriptObject, public UpdatableScript<Transport>
{
protected:
    TransportScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called after the transport is created and added to its map.
    virtual void OnCreate(Transport* /*transport*/) { }

    // Called when a player boards the transport.
    virtual void OnAddPassenger(Transport* /*transport*/, Player* /*player*/) { }

    // Called when a creature boards the transport.
    virtual void OnAddCreaturePassenger(Transport* /*transport*/, Creature* /*creature*/) { }

    // Called when a player exits the transport.
    virtual void OnRemovePassenger(Transport* /*transport*/, Player* /*player*/) { }

    // Called when a transport moves.
    virtual void OnRelocate(Transport* /*transport*/, uint32 /*waypointId*/, uint32 /*mapId*/, float /*x*/, float /*y*/, float /*z*/) { }
};

class AchievementCriteriaScript : public ScriptObject
{
protected:
    AchievementCriteriaScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return true; }

    // Called when an additional criteria is checked.
    virtual bool OnCheck(Player* source, Unit* target) = 0;
};

class PlayerScript : public UnitScript
{
protected:
    PlayerScript(const char* name);

public:
    // Client data is untrusted. False discards the packet before movement side effects.
    // Do not mutate state here; schedule corrections for OnUpdate instead.
    virtual bool OnValidateMovement(Player* /*player*/, Unit* /*mover*/, MovementInfo const& /*movement*/, uint16 /*opcode*/) { return true; }

    // Accepted client data, with its original timestamp. Query mover for applied state.
    virtual void OnMovementApplied(Player* /*player*/, Unit* /*mover*/, MovementInfo const& /*movement*/, uint16 /*opcode*/) { }

    // Trusted server impulse. speedZ follows SMSG_MOVE_KNOCK_BACK's sign convention.
    virtual void OnKnockback(Player* /*player*/, Unit* /*mover*/, float /*speedXY*/, float /*speedZ*/) { }

    // Server-authorized change; never an exemption requested by a client.
    virtual void OnMovementChanged(Player* /*player*/, Unit* /*mover*/, PlayerMovementChange /*change*/) { }

    // Called when a player kills another player
    virtual void OnPVPKill(Player* /*killer*/, Player* /*killed*/) { }

    // Called when a player kills a creature
    virtual void OnCreatureKill(Player* /*killer*/, Creature* /*killed*/) { }

    // Called when a player is killed by a creature
    virtual void OnPlayerKilledByCreature(Creature* /*killer*/, Player* /*killed*/) { }

    // Called when a player's level changes (after the level is applied)
    virtual void OnLevelChanged(Player* /*player*/, uint8 /*oldLevel*/) { }

    // Called when a player's free talent points change (right before the change is applied)
    virtual void OnFreeTalentPointsChanged(Player* /*player*/, uint32 /*points*/) { }

    // Called when a player's talent points are reset (right before the reset is done)
    virtual void OnTalentsReset(Player* /*player*/, bool /*noCost*/) { }

    // Called when a player's money is modified (before the modification is done)
    virtual void OnMoneyChanged(Player* /*player*/, int64& /*amount*/) { }

    // Called when a player gains XP (before anything is given)
    virtual void OnGiveXP(Player* /*player*/, uint32& /*amount*/, Unit* /*victim*/) { }

    // Final award, including rested/recruit bonuses, before XP can change level.
    virtual void OnGiveXPWithBonus(Player* /*player*/, uint32& /*amount*/, uint32& /*bonus*/, Unit* /*victim*/) { }

    // Called when a player's reputation changes (before it is actually changed)
    virtual void OnReputationChange(Player* /*player*/, uint32 /*factionId*/, int32& /*standing*/, bool /*incremental*/) { }

    // Called when a duel is requested
    virtual void OnDuelRequest(Player* /*target*/, Player* /*challenger*/) { }

    // Called when a duel starts (after 3s countdown)
    virtual void OnDuelStart(Player* /*player1*/, Player* /*player2*/) { }

    // Called when a duel ends
    virtual void OnDuelEnd(Player* /*winner*/, Player* /*loser*/, DuelCompleteType /*type*/) { }

    // The following methods are called when a player sends a chat message.
    virtual void OnChat(Player* /*player*/, ChatMsg /*type*/, Language /*lang*/, std::string& /*msg*/) { }

    virtual void OnChat(Player* /*player*/, ChatMsg /*type*/, Language /*lang*/, std::string& /*msg*/, Player* /*receiver*/) { }

    virtual void OnChat(Player* /*player*/, ChatMsg /*type*/, Language /*lang*/, std::string& /*msg*/, Group* /*group*/) { }

    virtual void OnChat(Player* /*player*/, ChatMsg /*type*/, Language /*lang*/, std::string& /*msg*/, Guild* /*guild*/) { }

    virtual void OnChat(Player* /*player*/, ChatMsg /*type*/, Language /*lang*/, std::string& /*msg*/, Channel* /*channel*/) { }

    // Both of the below are called on emote opcodes.
    virtual void OnEmote(Player* /*player*/, uint32 /*emote*/) { }

    virtual void OnTextEmote(Player* /*player*/, uint32 /*textEmote*/, uint32 /*emoteNum*/, uint64 /*guid*/) { }

    // Called in Spell::Cast.
    virtual void OnSpellCast(Player* /*player*/, Spell* /*spell*/, bool /*skipCheck*/) { }

    // Called when a player logs in.
    virtual void OnLogin(Player* /*player*/, bool /*firstLogin*/) { }

    // Called when a player logs out.
    virtual void OnLogout(Player* /*player*/) { }

    // Called after the client finishes or skips its cinematic.
    virtual void OnCinematicComplete(Player* /*player*/) { }

    // Called when a player is created.
    virtual void OnCreate(Player* /*player*/) { }

    // Called when a player is deleted.
    virtual void OnDelete(uint64 /*guid*/) { }

    // Called when a player is about to be saved.
    virtual void OnSave(Player* /*player*/) { }

    // Called when a player is bound to an instance
    virtual void OnBindToInstance(Player* /*player*/, DifficultyID /*difficulty*/, uint32 /*mapId*/, bool /*permanent*/) { }

    // Called when a player switches to a new zone
    virtual void OnUpdateZone(Player* /*player*/, uint32 /*newZone*/, uint32 /*newArea*/) { }

    // Called when a player changes to a new map (after moving to new map)
    virtual void OnMapChanged(Player* /*player*/) { }

    // Called on every world tick for an in-world player (keep this lightweight).
    virtual void OnUpdate(Player* /*player*/, uint32 /*diff*/) { }

    // Called after a quest is successfully added to the player's log.
    virtual void OnQuestAdd(Player* /*player*/, Quest const* /*quest*/) { }

    // Called after a quest is rewarded (turned in). questGiver is the NPC,
    // gameobject or item it was turned in to, or the player itself / NULL for
    // auto-complete and scripted rewards.
    virtual void OnQuestReward(Player* /*player*/, Quest const* /*quest*/, Object* /*questGiver*/) { }

    // Called when the player gets an item from loot (own loot, group roll, master loot),
    // after it is stored in their bags.
    virtual void OnLootItem(Player* /*player*/, Item* /*item*/, uint32 /*count*/) { }

    // Called for each item a quest reward gives, after it is stored in the player's bags.
    virtual void OnQuestRewardItem(Player* /*player*/, Item* /*item*/, Quest const* /*quest*/) { }
};

class GuildScript : public ScriptObject
{
protected:
    GuildScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return false; }

    // Called when a member is added to the guild.
    virtual void OnAddMember(Guild* /*guild*/, Player* /*player*/, uint8& /*plRank*/) { }

    // Called when a member is removed from the guild.
    virtual void OnRemoveMember(Guild* /*guild*/, Player* /*player*/, bool /*isDisbanding*/, bool /*isKicked*/) { }

    // Called when the guild MOTD (message of the day) changes.
    virtual void OnMOTDChanged(Guild* /*guild*/, const std::string& /*newMotd*/) { }

    // Called when the guild info is altered.
    virtual void OnInfoChanged(Guild* /*guild*/, const std::string& /*newInfo*/) { }

    // Called when a guild is created.
    virtual void OnCreate(Guild* /*guild*/, Player* /*leader*/, const std::string& /*name*/) { }

    // Called when a guild is disbanded.
    virtual void OnDisband(Guild* /*guild*/) { }

    // Called when a guild member withdraws money from a guild bank.
    virtual void OnMemberWitdrawMoney(Guild* /*guild*/, Player* /*player*/, uint64& /*amount*/, bool /*isRepair*/) { }

    // Called when a guild member deposits money in a guild bank.
    virtual void OnMemberDepositMoney(Guild* /*guild*/, Player* /*player*/, uint64& /*amount*/) { }

    // Called when a guild member moves an item in a guild bank.
    virtual void OnItemMove(Guild* /*guild*/, Player* /*player*/, Item* /*pItem*/, bool /*isSrcBank*/, uint8 /*srcContainer*/, uint8 /*srcSlotId*/,
        bool /*isDestBank*/, uint8 /*destContainer*/, uint8 /*destSlotId*/) { }

    virtual void OnEvent(Guild* /*guild*/, uint8 /*eventType*/, uint32 /*playerGuid1*/, uint32 /*playerGuid2*/, uint8 /*newRank*/) { }

    virtual void OnBankEvent(Guild* /*guild*/, uint8 /*eventType*/, uint8 /*tabId*/, uint32 /*playerGuid*/, uint32 /*itemOrMoney*/, uint16 /*itemStackCount*/, uint8 /*destTabId*/) { }
};

class GroupScript : public ScriptObject
{
protected:
    GroupScript(const char* name);

public:
    bool IsDatabaseBound() const FINAL { return false; }

    // Called when a member is added to a group.
    virtual void OnAddMember(Group* /*group*/, uint64 /*guid*/) { }

    // Called when a member is invited to join a group.
    virtual void OnInviteMember(Group* /*group*/, uint64 /*guid*/) { }

    // Called when a member is removed from a group.
    virtual void OnRemoveMember(Group* /*group*/, uint64 /*guid*/, RemoveMethod /*method*/, uint64 /*kicker*/, const char* /*reason*/) { }

    // Called when the leader of a group is changed.
    virtual void OnChangeLeader(Group* /*group*/, uint64 /*newLeaderGuid*/, uint64 /*oldLeaderGuid*/) { }

    // Called when a group is disbanded.
    virtual void OnDisband(Group* /*group*/) { }
};

// Placed here due to ScriptRegistry::AddScript dependency.
#define sScriptMgr Skyfire::Singleton<ScriptMgr, Skyfire::NullMutex>::instance()

// Manages registration, loading, and execution of scripts.
class ScriptMgr
{
    friend class Skyfire::Singleton<ScriptMgr, Skyfire::NullMutex>;
    friend class ScriptObject;

private:
    ScriptMgr();
    virtual ~ScriptMgr();

public: /* Initialization */
    void Initialize();
    void LoadDatabase();
    void FillSpellSummary();

    const char* ScriptsVersion() const { return "Integrated Skyfire Scripts"; }

    void IncrementScriptCount() { ++_scriptCount; }
    uint32 GetScriptCount() const { return _scriptCount; }

    /* Unloading */
    void Unload();

    /* SpellScriptLoader */
    void CreateSpellScripts(uint32 spellId, std::list<SpellScript*>& scriptVector);
    void CreateAuraScripts(uint32 spellId, std::list<AuraScript*>& scriptVector);
    void CreateSpellScriptLoaders(uint32 spellId, std::vector<std::pair<SpellScriptLoader*, std::multimap<uint32, uint32>::iterator> >& scriptVector);

    /* ServerScript */
    void OnNetworkStart();
    void OnNetworkStop();
    void OnSocketOpen(WorldSocket* socket);
    void OnSocketClose(WorldSocket* socket, bool wasNew);
    void OnPacketReceive(WorldSocket* socket, WorldPacket packet);
    void OnPacketSend(WorldSocket* socket, WorldPacket packet);
    void OnUnknownPacketReceive(WorldSocket* socket, WorldPacket packet);

    /* WorldScript */
    void OnOpenStateChange(bool open);
    void OnConfigLoad(bool reload);
    void OnMotdChange(std::string& newMotd);
    void OnShutdownInitiate(ShutdownExitCode code, ShutdownMask mask);
    void OnShutdownCancel();
    void OnWorldUpdate(uint32 diff);
    void OnGameEvent(bool start, uint16 eventId);
    void OnStartup();
    void OnShutdown();

    /* FormulaScript */
    void OnHonorCalculation(float& honor, uint8 level, float multiplier);
    void OnGrayLevelCalculation(uint8& grayLevel, uint8 playerLevel);
    void OnColorCodeCalculation(XPColorChar& color, uint8 playerLevel, uint8 mobLevel);
    void OnZeroDifferenceCalculation(uint8& diff, uint8 playerLevel);
    void OnBaseGainCalculation(uint32& gain, uint8 playerLevel, uint8 mobLevel, ContentLevels content);
    void OnGainCalculation(uint32& gain, Player* player, Unit* unit);
    void OnGroupRateCalculation(float& rate, uint32 count, bool isRaid);

    /* MapScript */
    void OnCreateMap(Map* map);
    void OnDestroyMap(Map* map);
    void OnLoadGridMap(Map* map, GridMap* gmap, uint32 gx, uint32 gy);
    void OnUnloadGridMap(Map* map, GridMap* gmap, uint32 gx, uint32 gy);
    void OnPlayerEnterMap(Map* map, Player* player);
    void OnPlayerLeaveMap(Map* map, Player* player);
    void OnMapUpdate(Map* map, uint32 diff);

    /* InstanceMapScript */
    InstanceScript* CreateInstanceData(InstanceMap* map);

    /* ItemScript */
    bool OnDummyEffect(Unit* caster, uint32 spellId, SpellEffIndex effIndex, Item* target);
    bool OnQuestAccept(Player* player, Item* item, Quest const* quest);
    bool OnItemUse(Player* player, Item* item, SpellCastTargets const& targets);
    bool OnItemExpire(Player* player, ItemTemplate const* proto);

    /* CreatureScript */
    bool OnDummyEffect(Unit* caster, uint32 spellId, SpellEffIndex effIndex, Creature* target);
    bool OnGossipHello(Player* player, Creature* creature);
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action);
    bool OnGossipSelectCode(Player* player, Creature* creature, uint32 sender, uint32 action, const char* code);
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest);
    bool OnQuestSelect(Player* player, Creature* creature, Quest const* quest);
    bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest);
    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 opt);
    uint32 GetDialogStatus(Player* player, Creature* creature);
    CreatureAI* GetCreatureAI(Creature* creature);
    void OnCreatureUpdate(Creature* creature, uint32 diff);

    /* GameObjectScript */
    bool OnDummyEffect(Unit* caster, uint32 spellId, SpellEffIndex effIndex, GameObject* target);
    bool OnGossipHello(Player* player, GameObject* go);
    bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action);
    bool OnGossipSelectCode(Player* player, GameObject* go, uint32 sender, uint32 action, const char* code);
    bool OnQuestAccept(Player* player, GameObject* go, Quest const* quest);
    bool OnQuestReward(Player* player, GameObject* go, Quest const* quest, uint32 opt);
    uint32 GetDialogStatus(Player* player, GameObject* go);
    void OnGameObjectDestroyed(GameObject* go, Player* player);
    void OnGameObjectDamaged(GameObject* go, Player* player);
    void OnGameObjectLootStateChanged(GameObject* go, uint32 state, Unit* unit);
    void OnGameObjectStateChanged(GameObject* go, uint32 state);
    void OnGameObjectUpdate(GameObject* go, uint32 diff);
    GameObjectAI* GetGameObjectAI(GameObject* go);

    /* AreaTriggerScript */
    bool OnAreaTrigger(Player* player, AreaTriggerEntry const* trigger);

    /* SpellAreaTriggerScript */
    IAreaTrigger* CreateAreaTriggerInterface(uint32 entry);

    /* BattlegroundScript */
    Battleground* CreateBattleground(BattlegroundTypeId typeId);

    bool SelectBGGroups(BattlegroundQueue*, Battleground*, uint8, uint32, uint32, bool) const;
    bool CanJoinBG(Player*, Group*) const;
    bool HandleBGQueueAnnounce(BattlegroundQueue*, Battleground*, Player*, uint8, uint32, uint32) const;
    void BeforeBGAddPlayer(Battleground*, Player*) const;
    void AfterBGAddPlayer(Battleground*, Player*) const;
    void AfterBGRemovePlayer(Battleground*, Player*) const;
    void BeforeBGStart(Battleground*) const;
    void OnFactionUpdate(Player*) const;
    void OnResurrect(Player*) const;
    void BeforeTeamChat(Player*, ChatMsg, Language&) const;
    void BeforeReputation(Player*, uint32&, int32&, bool) const;
    void BeforeBFEnter(Battlefield*, Player*) const;
    void BeforeBFJoin(Battlefield*, Player*, TeamId&) const;
    void AfterBFJoin(Battlefield*, Player*, bool) const;
    void AfterBFLeave(Battlefield*, Player*) const;
    void BeforeBFEnd(Battlefield*) const;
    void AfterBFEnd(Battlefield*) const;
    void OnBFKill(Battlefield*, Player*, Unit*) const;

    /* OutdoorPvPScript */
    OutdoorPvP* CreateOutdoorPvP(OutdoorPvPData const* data);

    void OnGlobalBeforeCast(Spell* spell);
    void OnGlobalAfterCast(Spell* spell);
    uint32 OnGlobalCheckCast(Spell* spell);
    void OnGlobalSpellCast(Spell* spell, bool skipCheck);
    void OnGlobalObjectAreaTargetSelect(Spell* spell, uint8 index, std::list<WorldObject*>& targets);
    void OnGlobalObjectTargetSelect(Spell* spell, uint8 index, WorldObject*& target);
    void OnGlobalDestinationTargetSelect(Spell* spell, uint8 index, SpellDestination& target);
    void OnGlobalBeforeSpellHit(Spell* spell, uint8 miss);
    void OnGlobalSpellHit(Spell* spell);
    void OnGlobalAfterSpellHit(Spell* spell);
    bool OnGlobalEffectLaunch(Spell* spell, uint8 index, uint8 mode, bool preventDefault);
    bool OnGlobalEffectLaunchTarget(Spell* spell, uint8 index, uint8 mode, bool preventDefault);
    bool OnGlobalEffectHit(Spell* spell, uint8 index, uint8 mode, bool preventDefault);
    bool OnGlobalEffectHitTarget(Spell* spell, uint8 index, uint8 mode, bool preventDefault);
    void OnGlobalAuraDispel(Aura* aura, DispelInfo* info);
    bool OnGlobalAuraApplication(Aura* aura, AuraEffect const* effect, Unit* target, uint8 mode, bool apply);
    bool OnGlobalPeriodicTick(Aura* aura, AuraEffect const* effect, Unit* target);
    void OnGlobalPeriodicUpdate(Aura* aura, AuraEffect const* effect);
    void OnGlobalAuraCalcAmount(Aura* aura, AuraEffect const* effect, int32& amount, bool& recalculate);
    void OnGlobalCalcPeriodic(Aura* aura, AuraEffect const* effect, bool& periodic, int32& amplitude);
    bool OnGlobalAuraCanProc(Aura* aura, ProcEventInfo& info);
    bool OnGlobalAuraProc(Aura* aura, ProcEventInfo& info);
    void OnAdapterRepop(Player* player);
    void OnAdapterLearnSpell(Player* player, uint32 spell);
    void OnAdapterLearnTalents(Player* player, uint32 talent, uint32 rank, uint32 spell);
    void OnAdapterUpdateArea(Player* player, uint32 oldArea, uint32 newArea);
    void OnAdapterSkillChange(Player* player, uint32 skill, uint32& value);
    void OnAdapterPlayerEnterCombat(Player* player, Unit* enemy);
    void OnAdapterPlayerLeaveCombat(Player* player);
    void OnAdapterPlayerKilledByEnvironment(Player* player, uint8 type);
    void OnAdapterAchievementComplete(Player* player, uint32 achievement);
    void OnAdapterDiscoverArea(Player* player, uint32 area);
    void OnAdapterQuestStatusChanged(Player* player, uint32 quest, uint8 status);
    void OnAdapterQuestAbandon(Player* player, uint32 quest);
    void OnAdapterResurrected(Player* player);
    bool OnAdapterPacketReceiveFilter(WorldSession* session, WorldPacket& packet);
    bool OnAdapterPacketSendFilter(WorldSession* session, WorldPacket const& packet);
    void OnAdapterBGCreate(Battleground* bg);
    void OnAdapterBGStart(Battleground* bg);
    void OnAdapterBGDestroy(Battleground* bg);
    void OnAdapterBGEnd(Battleground* bg, uint32 winner);
    void OnAdapterGroupCreate(Group* group, uint64 leader, uint8 type);
    bool OnAdapterGroupAccept(Group* group, Player* player);
    bool OnAdapterTradeInit(Player* player, Player* target);
    bool OnAdapterTradeAccept(Player* player, Player* target);
    bool OnAdapterSendMail(Player* player, uint64 recipient);
    void OnAdapterItemAdded(Player* player, Item* item);
    void OnAdapterItemRemoved(Player* player, Item* item);
    void OnAdapterItemEquipped(Player* player, Item* item, uint8 slot);
    void OnAdapterItemUnequipped(Player* player, Item* item, uint8 slot);
    uint32 OnAdapterCanUseItem(Player const* player, uint32 item);
    void OnAdapterLootReceived(Player* player, Item* item, uint32 count);
    void OnAdapterLootMoney(Player* player, uint32 amount);
    void OnAdapterCreatureAdded(Creature* object);
    void OnAdapterCreatureRemoved(Creature* object);
    void OnAdapterCreatureDeleted(Creature* object);
    void OnAdapterGameObjectAdded(GameObject* object);
    void OnAdapterGameObjectRemoved(GameObject* object);
    void OnAdapterGameObjectDeleted(GameObject* object);
    void OnAdapterMapPlayerEnter(Map* map, Player* player);
    void OnAdapterMapPlayerLeave(Map* map, Player* player);
    void OnAdapterObjectDamaged(GameObject* object, Player* player);
    void OnAdapterObjectDestroyed(GameObject* object, Player* player);
    void OnAdapterObjectStateChanged(GameObject* object, uint32 state);
    void OnAdapterObjectLootChanged(GameObject* object, uint32 state);
    bool OnAdapterObjectUse(Player* player, GameObject* object);
    void OnAdapterDummyItem(Unit* caster, uint32 spell, uint8 index, Item* target);
    void OnAdapterDummyCreature(Unit* caster, uint32 spell, uint8 index, Creature* target);
    void OnAdapterDummyGameObject(Unit* caster, uint32 spell, uint8 index, GameObject* target);
    void OnAdapterWeatherChanged(Weather* weather, uint32 state, float grade);
    void OnAdapterCreatureDialog(Player* player, Creature* object);
    void OnAdapterGameObjectDialog(Player* player, GameObject* object);
    void OnAdapterEffectCalcAbsorb(Spell* spell, DamageInfo const& info, uint32& resist, int32& absorb);
    void OnAdapterItemGossipSelected(Player* player, Item* item, uint32 sender, uint32 action, std::string const& code);
    void OnAdapterPlayerGossipSelected(Player* player, uint32 menu, uint32 sender, uint32 action, std::string const& code);
    void OnAdapterGameEventStart(uint32 event);
    void OnAdapterGameEventStop(uint32 event);
    void OnAdapterGridLoad(Map* map);
    void OnAdapterGridUnload(Map* map);
    /* CommandScript */
    std::vector<ChatCommand> GetChatCommands();
    bool OnBeforeCommand(Player* player, char const* text);

    /* WeatherScript */
    void OnWeatherChange(Weather* weather, WeatherState state, float grade);
    void OnWeatherUpdate(Weather* weather, uint32 diff);

    /* AuctionHouseScript */
    void OnAuctionAdd(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnAuctionRemove(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnAuctionSuccessful(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnAuctionExpire(AuctionHouseObject* ah, AuctionEntry* entry);

    /* ConditionScript */
    bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo);

    /* VehicleScript */
    void OnInstall(Vehicle* veh);
    void OnUninstall(Vehicle* veh);
    void OnReset(Vehicle* veh);
    void OnInstallAccessory(Vehicle* veh, Creature* accessory);
    void OnAddPassenger(Vehicle* veh, Unit* passenger, int8 seatId);
    void OnRemovePassenger(Vehicle* veh, Unit* passenger);

    /* DynamicObjectScript */
    void OnDynamicObjectUpdate(DynamicObject* dynobj, uint32 diff);

    /* TransportScript */
    void OnAddPassenger(Transport* transport, Player* player);
    void OnAddCreaturePassenger(Transport* transport, Creature* creature);
    void OnRemovePassenger(Transport* transport, Player* player);
    void OnTransportCreate(Transport* transport);
    void OnTransportUpdate(Transport* transport, uint32 diff);
    void OnRelocate(Transport* transport, uint32 waypointId, uint32 mapId, float x, float y, float z);

    /* AchievementCriteriaScript */
    bool OnCriteriaCheck(uint32 scriptId, Player* source, Unit* target);

    /* PlayerScript */
    void OnPVPKill(Player* killer, Player* killed);
    void OnCreatureKill(Player* killer, Creature* killed);
    void OnPlayerKilledByCreature(Creature* killer, Player* killed);
    void OnPlayerLevelChanged(Player* player, uint8 oldLevel);
    void OnPlayerFreeTalentPointsChanged(Player* player, uint32 newPoints);
    void OnPlayerTalentsReset(Player* player, bool noCost);
    void OnPlayerMoneyChanged(Player* player, int64& amount);
    void OnGivePlayerXP(Player* player, uint32& amount, Unit* victim);
    void OnGivePlayerXPWithBonus(Player* player, uint32& amount, uint32& bonus, Unit* victim);
    void OnPlayerReputationChange(Player* player, uint32 factionID, int32& standing, bool incremental);
    void OnPlayerDuelRequest(Player* target, Player* challenger);
    void OnPlayerDuelStart(Player* player1, Player* player2);
    void OnPlayerDuelEnd(Player* winner, Player* loser, DuelCompleteType type);
    bool OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg);
    bool OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Player* receiver);
    bool OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Group* group);
    bool OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Guild* guild);
    bool OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Channel* channel);
    void OnPlayerEmote(Player* player, uint32 emote);
    void OnPlayerTextEmote(Player* player, uint32 textEmote, uint32 emoteNum, uint64 guid);
    void OnPlayerSpellCast(Player* player, Spell* spell, bool skipCheck);
    bool OnPlayerValidateMovement(Player* player, Unit* mover, MovementInfo const& movement, uint16 opcode);
    void OnPlayerMovementApplied(Player* player, Unit* mover, MovementInfo const& movement, uint16 opcode);
    void OnPlayerKnockback(Player* player, Unit* mover, float speedXY, float speedZ);
    void OnPlayerMovementChanged(Player* player, Unit* mover, PlayerMovementChange change);
    void OnPlayerLogin(Player* player, bool firstLogin);
    void OnPlayerLogout(Player* player);
    void OnPlayerCinematicComplete(Player* player);
    void OnPlayerCreate(Player* player);
    void OnPlayerDelete(uint64 guid);
    void OnPlayerSave(Player* player);
    void OnPlayerBindToInstance(Player* player, DifficultyID difficulty, uint32 mapid, bool permanent);
    void OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 newArea);
    void OnPlayerUpdate(Player* player, uint32 diff);
    void OnPlayerQuestAdd(Player* player, Quest const* quest);
    void OnPlayerQuestReward(Player* player, Quest const* quest, Object* questGiver);
    void OnPlayerLootItem(Player* player, Item* item, uint32 count);
    void OnPlayerQuestRewardItem(Player* player, Item* item, Quest const* quest);

    /* GuildScript */
    void OnGuildAddMember(Guild* guild, Player* player, uint8& plRank);
    void OnGuildRemoveMember(Guild* guild, Player* player, bool isDisbanding, bool isKicked);
    void OnGuildMOTDChanged(Guild* guild, const std::string& newMotd);
    void OnGuildInfoChanged(Guild* guild, const std::string& newInfo);
    void OnGuildCreate(Guild* guild, Player* leader, const std::string& name);
    void OnGuildDisband(Guild* guild);
    void OnGuildMemberWitdrawMoney(Guild* guild, Player* player, uint64& amount, bool isRepair);
    void OnGuildMemberDepositMoney(Guild* guild, Player* player, uint64& amount);
    void OnGuildItemMove(Guild* guild, Player* player, Item* pItem, bool isSrcBank, uint8 srcContainer, uint8 srcSlotId,
        bool isDestBank, uint8 destContainer, uint8 destSlotId);
    void OnGuildEvent(Guild* guild, uint8 eventType, uint32 playerGuid1, uint32 playerGuid2, uint8 newRank);
    void OnGuildBankEvent(Guild* guild, uint8 eventType, uint8 tabId, uint32 playerGuid, uint32 itemOrMoney, uint16 itemStackCount, uint8 destTabId);

    /* GroupScript */
    void OnGroupAddMember(Group* group, uint64 guid);
    void OnGroupInviteMember(Group* group, uint64 guid);
    void OnGroupRemoveMember(Group* group, uint64 guid, RemoveMethod method, uint64 kicker, const char* reason);
    void OnGroupChangeLeader(Group* group, uint64 newLeaderGuid, uint64 oldLeaderGuid);
    void OnGroupDisband(Group* group);

    /* UnitScript */
    void OnHeal(Unit* healer, Unit* reciever, uint32& gain);
    void OnDamage(Unit* attacker, Unit* victim, uint32& damage);
    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& damage);
    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage);
    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage);

    /* Scheduled scripts */
    uint32 IncreaseScheduledScriptsCount() { return ++_scheduledScripts; }
    uint32 DecreaseScheduledScriptCount() { return --_scheduledScripts; }
    uint32 DecreaseScheduledScriptCount(size_t count) { return _scheduledScripts -= count; }
    bool IsScriptScheduled() const { return _scheduledScripts > 0; }

private:
    uint32 _scriptCount;

    //atomic op counter for active scripts amount
    std::atomic<long> _scheduledScripts;
};

template <class S>
class GenericSpellScriptLoader : public SpellScriptLoader
{
public:
    GenericSpellScriptLoader(char const* name) : SpellScriptLoader(name) { }
    SpellScript* GetSpellScript() const override { return new S(); }
};
#define RegisterSpellScript(spell_script) new GenericSpellScriptLoader<spell_script>(#spell_script)

template <class A>
class GenericAuraScriptLoader : public SpellScriptLoader
{
public:
    GenericAuraScriptLoader(char const* name) : SpellScriptLoader(name) { }
    AuraScript* GetAuraScript() const override { return new A(); }
};
#define RegisterAuraScript(aura_script) new GenericAuraScriptLoader<aura_script>(#aura_script)

template <class S, class A>
class GenericSpellAndAuraScriptLoader : public SpellScriptLoader
{
public:
    GenericSpellAndAuraScriptLoader(char const* name) : SpellScriptLoader(name) { }
    SpellScript* GetSpellScript() const override { return new S(); }
    AuraScript* GetAuraScript() const override { return new A(); }
};
#define RegisterSpellAndAuraScriptPair(spell_script, aura_script) new GenericSpellAndAuraScriptLoader<spell_script, aura_script>(#spell_script)

template <class AI>
class GenericCreatureScript : public CreatureScript
{
public:
    GenericCreatureScript(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* me) const override { return new AI(me); }
};
#define RegisterCreatureAI(ai_name) new GenericCreatureScript<ai_name>(#ai_name)

template <class AI, AI* (*AIFactory)(Creature*)>
class FactoryCreatureScript : public CreatureScript
{
public:
    FactoryCreatureScript(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* me) const override { return AIFactory(me); }
};
#define RegisterCreatureAIWithFactory(ai_name, factory_fn) new FactoryCreatureScript<ai_name, &factory_fn>(#ai_name)

template <class AI>
class GenericGameObjectScript : public GameObjectScript
{
public:
    GenericGameObjectScript(char const* name) : GameObjectScript(name) { }
    GameObjectAI* GetAI(GameObject* go) const override { return new AI(go); }
};
#define RegisterGameObjectAI(ai_name) new GenericGameObjectScript<ai_name>(#ai_name)

#define RegisterInstanceScript(instance_script) new instance_script()
#define RegisterAchievementCriteriaScript(achievement_script) new achievement_script()
#define RegisterAreaTriggerScript(areatrigger_script) new areatrigger_script()

template <class T>
struct creature_script : public CreatureScript
{
    creature_script(char const* name) : CreatureScript(name) { }
    CreatureAI* GetAI(Creature* creature) const override { return new T(creature); }
};

template <class T>
struct atrigger_script : public SpellAreaTriggerScript
{
    atrigger_script(char const* name) : SpellAreaTriggerScript(name) { }
    IAreaTrigger* GetInterface() const override { return new T(); }
};

#endif
