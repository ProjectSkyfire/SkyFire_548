/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Chat.h"
#include "Config.h"
#include "CreatureAIImpl.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "GossipDef.h"
#include "ObjectMgr.h"
#include "OutdoorPvPMgr.h"
#include "Player.h"
#include "ScriptLoader.h"
#include "ScriptMgr.h"
#include "ScriptSystem.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Transport.h"
#include "Vehicle.h"
#include "WorldPacket.h"

namespace
{
    typedef std::set<ScriptObject*> ExampleScriptContainer;
    ExampleScriptContainer ExampleScripts;
}

// This is the global static registry of scripts.
template<class TScript>
class ScriptRegistry
{
public:
    typedef std::map<uint32, TScript*> ScriptMap;
    typedef typename ScriptMap::iterator ScriptMapIterator;

    // The actual list of scripts. This will be accessed concurrently, so it must not be modified
    // after server startup.
    static ScriptMap ScriptPointerList;

    static void AddScript(TScript* const script)
    {
        ASSERT(script);

        // See if the script is using the same memory as another script. If this happens, it means that
        // someone forgot to allocate new memory for a script.
        for (ScriptMapIterator it = ScriptPointerList.begin(); it != ScriptPointerList.end(); ++it)
        {
            if (it->second == script)
            {
                SF_LOG_ERROR("scripts", "Script '%s' has same memory pointer as '%s'.",
                    script->GetName().c_str(), it->second->GetName().c_str());

                return;
            }
        }

        if (script->IsDatabaseBound())
        {
            // Get an ID for the script. An ID only exists if it's a script that is assigned in the database
            // through a script name (or similar).
            uint32 id = sObjectMgr->GetScriptId(script->GetName().c_str());
            if (id)
            {
                // Try to find an existing script.
                bool existing = false;
                for (ScriptMapIterator it = ScriptPointerList.begin(); it != ScriptPointerList.end(); ++it)
                {
                    // If the script names match...
                    if (it->second->GetName() == script->GetName())
                    {
                        // ... It exists.
                        existing = true;
                        break;
                    }
                }

                // If the script isn't assigned -> assign it!
                if (!existing)
                {
                    ScriptPointerList[id] = script;
                    sScriptMgr->IncrementScriptCount();
                }
                else
                {
                    // If the script is already assigned -> delete it!
                    SF_LOG_ERROR("scripts", "Script '%s' already assigned with the same script name, so the script can't work.",
                        script->GetName().c_str());

                    ASSERT(false); // Error that should be fixed ASAP.
                }
            }
            else
            {
                // The script uses a script name from database, but isn't assigned to anything.
                if (script->GetName().find("example") == std::string::npos && script->GetName().find("Smart") == std::string::npos)
                    SF_LOG_ERROR("sql.sql", "Script named '%s' does not have a script name assigned in database.",
                        script->GetName().c_str());

                // These scripts don't get stored anywhere so throw them into this to avoid leaking memory
                ExampleScripts.insert(script);
            }
        }
        else
        {
            // We're dealing with a code-only script; just add it.
            ScriptPointerList[_scriptIdCounter++] = script;
            sScriptMgr->IncrementScriptCount();
        }
    }

    // Gets a script by its ID (assigned by ObjectMgr).
    static TScript* GetScriptById(uint32 id)
    {
        ScriptMapIterator it = ScriptPointerList.find(id);
        if (it != ScriptPointerList.end())
            return it->second;

        return NULL;
    }

private:
    // Counter used for code-only scripts.
    static uint32 _scriptIdCounter;
};

// Utility macros to refer to the script registry.
#define SCR_REG_MAP(T) ScriptRegistry<T>::ScriptMap
#define SCR_REG_ITR(T) ScriptRegistry<T>::ScriptMapIterator
#define SCR_REG_LST(T) ScriptRegistry<T>::ScriptPointerList

// Utility macros for looping over scripts.
#define FOR_SCRIPTS(T, C, E) \
    if (SCR_REG_LST(T).empty()) \
        return; \
    for (SCR_REG_ITR(T) C = SCR_REG_LST(T).begin(); \
        C != SCR_REG_LST(T).end(); ++C)
#define FOR_SCRIPTS_RET(T, C, E, R) \
    if (SCR_REG_LST(T).empty()) \
        return R; \
    for (SCR_REG_ITR(T) C = SCR_REG_LST(T).begin(); \
        C != SCR_REG_LST(T).end(); ++C)
#define FOREACH_SCRIPT(T) \
    FOR_SCRIPTS(T, itr, end) \
    itr->second

// Utility macros for finding specific scripts.
#define GET_SCRIPT(T, I, V) \
    T* V = ScriptRegistry<T>::GetScriptById(I); \
    if (!V) \
        return;
#define GET_SCRIPT_RET(T, I, V, R) \
    T* V = ScriptRegistry<T>::GetScriptById(I); \
    if (!V) \
        return R;

struct TSpellSummary* SpellSummary;

ScriptMgr::ScriptMgr()
    : _scriptCount(0), _scheduledScripts(0) { }

ScriptMgr::~ScriptMgr() { }

void ScriptMgr::Initialize()
{
    uint32 oldMSTime = getMSTime();

    LoadDatabase();

    SF_LOG_INFO("server.loading", "Loading C++ scripts");

    FillSpellSummary();
    AddScripts();

    SF_LOG_INFO("server.loading", ">> Loaded %u C++ scripts in %u ms", GetScriptCount(), GetMSTimeDiffToNow(oldMSTime));
}

void ScriptMgr::Unload()
{
#define SCR_CLEAR(T) \
        for (SCR_REG_ITR(T) itr = SCR_REG_LST(T).begin(); itr != SCR_REG_LST(T).end(); ++itr) \
            delete itr->second; \
        SCR_REG_LST(T).clear();

    // Clear scripts for every script type.
    SCR_CLEAR(SpellScriptLoader);
    SCR_CLEAR(ServerScript);
    SCR_CLEAR(WorldScript);
    SCR_CLEAR(FormulaScript);
    SCR_CLEAR(GlobalScript);
    SCR_CLEAR(WorldMapScript);
    SCR_CLEAR(InstanceMapScript);
    SCR_CLEAR(BattlegroundMapScript);
    SCR_CLEAR(ItemScript);
    SCR_CLEAR(CreatureScript);
    SCR_CLEAR(GameObjectScript);
    SCR_CLEAR(AreaTriggerScript);
    SCR_CLEAR(SpellAreaTriggerScript);
    SCR_CLEAR(BattlegroundScript);
    SCR_CLEAR(OutdoorPvPScript);
    SCR_CLEAR(PvPScript)
    SCR_CLEAR(CommandScript);
    SCR_CLEAR(WeatherScript);
    SCR_CLEAR(AuctionHouseScript);
    SCR_CLEAR(ConditionScript);
    SCR_CLEAR(VehicleScript);
    SCR_CLEAR(DynamicObjectScript);
    SCR_CLEAR(TransportScript);
    SCR_CLEAR(AchievementCriteriaScript);
    SCR_CLEAR(PlayerScript);
    SCR_CLEAR(GuildScript);
    SCR_CLEAR(GroupScript);
    SCR_CLEAR(UnitScript);

#undef SCR_CLEAR

    for (ExampleScriptContainer::iterator itr = ExampleScripts.begin(); itr != ExampleScripts.end(); ++itr)
        delete* itr;
    ExampleScripts.clear();

    delete[] SpellSummary;
    delete[] UnitAI::AISpellInfo;
}

void ScriptMgr::LoadDatabase()
{
    sScriptSystemMgr->LoadScriptWaypoints();
}

void ScriptMgr::FillSpellSummary()
{
    UnitAI::FillAISpellInfo();

    SpellSummary = new TSpellSummary[sSpellMgr->GetSpellInfoStoreSize()];

    SpellInfo const* pTempSpell;

    for (uint32 i = 0; i < sSpellMgr->GetSpellInfoStoreSize(); ++i)
    {
        SpellSummary[i].Effects = 0;
        SpellSummary[i].Targets = 0;

        pTempSpell = sSpellMgr->GetSpellInfo(i);
        // This spell doesn't exist.
        if (!pTempSpell)
            continue;

        for (uint32 j = 0; j < MAX_SPELL_EFFECTS; ++j)
        {
            // Spell targets self.
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_CASTER)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_SELF - 1);

            // Spell targets a single enemy.
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_DEST_TARGET_ENEMY)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_SINGLE_ENEMY - 1);

            // Spell targets AoE at enemy.
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_SRC_AREA_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_DEST_AREA_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_SRC_CASTER ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_DEST_DYNOBJ_ENEMY)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_AOE_ENEMY - 1);

            // Spell targets an enemy.
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_DEST_TARGET_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_SRC_AREA_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_DEST_AREA_ENEMY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_SRC_CASTER ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_DEST_DYNOBJ_ENEMY)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_ANY_ENEMY - 1);

            // Spell targets a single friend (or self).
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_CASTER ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_ALLY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_PARTY)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_SINGLE_FRIEND - 1);

            // Spell targets AoE friends.
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_CASTER_AREA_PARTY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_LASTTARGET_AREA_PARTY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_PARTY_TARGET_RAID ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_SRC_CASTER)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_AOE_FRIEND - 1);

            // Spell targets any friend (or self).
            if (pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_CASTER ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_ALLY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_TARGET_PARTY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_CASTER_AREA_PARTY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_UNIT_LASTTARGET_AREA_PARTY ||
                pTempSpell->Effects[j].TargetA.GetTarget() == TARGET_SRC_CASTER)
                SpellSummary[i].Targets |= 1 << (SELECT_TARGET_ANY_FRIEND - 1);

            // Make sure that this spell includes a damage effect.
            if (pTempSpell->Effects[j].Effect == SPELL_EFFECT_SCHOOL_DAMAGE ||
                pTempSpell->Effects[j].Effect == SPELL_EFFECT_INSTAKILL ||
                pTempSpell->Effects[j].Effect == SPELL_EFFECT_ENVIRONMENTAL_DAMAGE ||
                pTempSpell->Effects[j].Effect == SPELL_EFFECT_HEALTH_LEECH)
                SpellSummary[i].Effects |= 1 << (SELECT_EFFECT_DAMAGE - 1);

            // Make sure that this spell includes a healing effect (or an apply aura with a periodic heal).
            if (pTempSpell->Effects[j].Effect == SPELL_EFFECT_HEAL ||
                pTempSpell->Effects[j].Effect == SPELL_EFFECT_HEAL_MAX_HEALTH ||
                pTempSpell->Effects[j].Effect == SPELL_EFFECT_HEAL_MECHANICAL ||
                (pTempSpell->Effects[j].Effect == SPELL_EFFECT_APPLY_AURA && pTempSpell->Effects[j].ApplyAuraName == 8))
                SpellSummary[i].Effects |= 1 << (SELECT_EFFECT_HEALING - 1);

            // Make sure that this spell applies an aura.
            if (pTempSpell->Effects[j].Effect == SPELL_EFFECT_APPLY_AURA)
                SpellSummary[i].Effects |= 1 << (SELECT_EFFECT_AURA - 1);
        }
    }
}

void ScriptMgr::CreateSpellScripts(uint32 spellId, std::list<SpellScript*>& scriptVector)
{
    SpellScriptsBounds bounds = sObjectMgr->GetSpellScriptsBounds(spellId);

    for (SpellScriptsContainer::iterator itr = bounds.first; itr != bounds.second; ++itr)
    {
        SpellScriptLoader* tmpscript = ScriptRegistry<SpellScriptLoader>::GetScriptById(itr->second);
        if (!tmpscript)
            continue;

        SpellScript* script = tmpscript->GetSpellScript();

        if (!script)
            continue;

        script->_Init(&tmpscript->GetName(), spellId);

        scriptVector.push_back(script);
    }
}

void ScriptMgr::CreateAuraScripts(uint32 spellId, std::list<AuraScript*>& scriptVector)
{
    SpellScriptsBounds bounds = sObjectMgr->GetSpellScriptsBounds(spellId);

    for (SpellScriptsContainer::iterator itr = bounds.first; itr != bounds.second; ++itr)
    {
        SpellScriptLoader* tmpscript = ScriptRegistry<SpellScriptLoader>::GetScriptById(itr->second);
        if (!tmpscript)
            continue;

        AuraScript* script = tmpscript->GetAuraScript();

        if (!script)
            continue;

        script->_Init(&tmpscript->GetName(), spellId);

        scriptVector.push_back(script);
    }
}

void ScriptMgr::CreateSpellScriptLoaders(uint32 spellId, std::vector<std::pair<SpellScriptLoader*, SpellScriptsContainer::iterator> >& scriptVector)
{
    SpellScriptsBounds bounds = sObjectMgr->GetSpellScriptsBounds(spellId);
    scriptVector.reserve(std::distance(bounds.first, bounds.second));

    for (SpellScriptsContainer::iterator itr = bounds.first; itr != bounds.second; ++itr)
    {
        SpellScriptLoader* tmpscript = ScriptRegistry<SpellScriptLoader>::GetScriptById(itr->second);
        if (!tmpscript)
            continue;

        scriptVector.push_back(std::make_pair(tmpscript, itr));
    }
}

void ScriptMgr::OnNetworkStart()
{
    FOREACH_SCRIPT(ServerScript)->OnNetworkStart();
}

void ScriptMgr::OnNetworkStop()
{
    FOREACH_SCRIPT(ServerScript)->OnNetworkStop();
}

void ScriptMgr::OnSocketOpen(WorldSocket* socket)
{
    ASSERT(socket);

    FOREACH_SCRIPT(ServerScript)->OnSocketOpen(socket);
}

void ScriptMgr::OnSocketClose(WorldSocket* socket, bool wasNew)
{
    ASSERT(socket);

    FOREACH_SCRIPT(ServerScript)->OnSocketClose(socket, wasNew);
}

void ScriptMgr::OnPacketReceive(WorldSocket* socket, WorldPacket packet)
{
    ASSERT(socket);

    FOREACH_SCRIPT(ServerScript)->OnPacketReceive(socket, packet);
}

void ScriptMgr::OnPacketSend(WorldSocket* socket, WorldPacket packet)
{
    ASSERT(socket);

    FOREACH_SCRIPT(ServerScript)->OnPacketSend(socket, packet);
}

void ScriptMgr::OnUnknownPacketReceive(WorldSocket* socket, WorldPacket packet)
{
    ASSERT(socket);

    FOREACH_SCRIPT(ServerScript)->OnUnknownPacketReceive(socket, packet);
}

void ScriptMgr::OnOpenStateChange(bool open)
{
    FOREACH_SCRIPT(WorldScript)->OnOpenStateChange(open);
}

void ScriptMgr::OnConfigLoad(bool reload)
{
    FOREACH_SCRIPT(WorldScript)->OnConfigLoad(reload);
}

void ScriptMgr::OnMotdChange(std::string& newMotd)
{
    FOREACH_SCRIPT(WorldScript)->OnMotdChange(newMotd);
}

void ScriptMgr::OnShutdownInitiate(ShutdownExitCode code, ShutdownMask mask)
{
    FOREACH_SCRIPT(WorldScript)->OnShutdownInitiate(code, mask);
}

void ScriptMgr::OnShutdownCancel()
{
    FOREACH_SCRIPT(WorldScript)->OnShutdownCancel();
}

void ScriptMgr::OnWorldUpdate(uint32 diff)
{
    FOREACH_SCRIPT(WorldScript)->OnUpdate(diff);
}

void ScriptMgr::OnGameEvent(bool start, uint16 eventId)
{
    FOREACH_SCRIPT(WorldScript)->OnGameEvent(start, eventId);
}

void ScriptMgr::OnHonorCalculation(float& honor, uint8 level, float multiplier)
{
    FOREACH_SCRIPT(FormulaScript)->OnHonorCalculation(honor, level, multiplier);
}

void ScriptMgr::OnGrayLevelCalculation(uint8& grayLevel, uint8 playerLevel)
{
    FOREACH_SCRIPT(FormulaScript)->OnGrayLevelCalculation(grayLevel, playerLevel);
}

void ScriptMgr::OnColorCodeCalculation(XPColorChar& color, uint8 playerLevel, uint8 mobLevel)
{
    FOREACH_SCRIPT(FormulaScript)->OnColorCodeCalculation(color, playerLevel, mobLevel);
}

void ScriptMgr::OnZeroDifferenceCalculation(uint8& diff, uint8 playerLevel)
{
    FOREACH_SCRIPT(FormulaScript)->OnZeroDifferenceCalculation(diff, playerLevel);
}

void ScriptMgr::OnBaseGainCalculation(uint32& gain, uint8 playerLevel, uint8 mobLevel, ContentLevels content)
{
    FOREACH_SCRIPT(FormulaScript)->OnBaseGainCalculation(gain, playerLevel, mobLevel, content);
}

void ScriptMgr::OnGainCalculation(uint32& gain, Player* player, Unit* unit)
{
    ASSERT(player);
    ASSERT(unit);

    FOREACH_SCRIPT(FormulaScript)->OnGainCalculation(gain, player, unit);
}

void ScriptMgr::OnGroupRateCalculation(float& rate, uint32 count, bool isRaid)
{
    FOREACH_SCRIPT(FormulaScript)->OnGroupRateCalculation(rate, count, isRaid);
}

#define SCR_MAP_BGN(M, V, I, E, C, T) \
    if (V->GetEntry() && V->GetEntry()->T()) \
    { \
        FOR_SCRIPTS(M, I, E) \
        { \
            MapEntry const* C = I->second->GetEntry(); \
            if (!C) \
                continue; \
            if (C->MapID == V->GetId()) \
            {
#define SCR_MAP_END \
                return; \
            } \
        } \
    }

void ScriptMgr::OnCreateMap(Map* map)
{
    ASSERT(map);
    FOREACH_SCRIPT(GlobalScript)->OnMapCreate(map);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnCreate(map);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnCreate((InstanceMap*)map);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnCreate((BattlegroundMap*)map);
    SCR_MAP_END;
}

void ScriptMgr::OnDestroyMap(Map* map)
{
    ASSERT(map);
    FOREACH_SCRIPT(GlobalScript)->OnMapDestroy(map);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnDestroy(map);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnDestroy((InstanceMap*)map);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnDestroy((BattlegroundMap*)map);
    SCR_MAP_END;
}

void ScriptMgr::OnLoadGridMap(Map* map, GridMap* gmap, uint32 gx, uint32 gy)
{
    ASSERT(map);
    ASSERT(gmap);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnLoadGridMap(map, gmap, gx, gy);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnLoadGridMap((InstanceMap*)map, gmap, gx, gy);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnLoadGridMap((BattlegroundMap*)map, gmap, gx, gy);
    SCR_MAP_END;
}

void ScriptMgr::OnUnloadGridMap(Map* map, GridMap* gmap, uint32 gx, uint32 gy)
{
    ASSERT(map);
    ASSERT(gmap);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnUnloadGridMap(map, gmap, gx, gy);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnUnloadGridMap((InstanceMap*)map, gmap, gx, gy);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnUnloadGridMap((BattlegroundMap*)map, gmap, gx, gy);
    SCR_MAP_END;
}

void ScriptMgr::OnPlayerEnterMap(Map* map, Player* player)
{
    sScriptMgr->OnAdapterMapPlayerEnter(map, player);

    ASSERT(map);
    ASSERT(player);

    FOREACH_SCRIPT(PlayerScript)->OnMapChanged(player);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnPlayerEnter(map, player);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnPlayerEnter((InstanceMap*)map, player);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnPlayerEnter((BattlegroundMap*)map, player);
    SCR_MAP_END;
}

void ScriptMgr::OnPlayerLeaveMap(Map* map, Player* player)
{
    sScriptMgr->OnAdapterMapPlayerLeave(map, player);

    ASSERT(map);
    ASSERT(player);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnPlayerLeave(map, player);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnPlayerLeave((InstanceMap*)map, player);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnPlayerLeave((BattlegroundMap*)map, player);
    SCR_MAP_END;
}

void ScriptMgr::OnMapUpdate(Map* map, uint32 diff)
{
    ASSERT(map);
    FOREACH_SCRIPT(GlobalScript)->OnMapUpdate(map, diff);

    SCR_MAP_BGN(WorldMapScript, map, itr, end, entry, IsWorldMap);
    itr->second->OnUpdate(map, diff);
    SCR_MAP_END;

    SCR_MAP_BGN(InstanceMapScript, map, itr, end, entry, IsInstance);
    itr->second->OnUpdate((InstanceMap*)map, diff);
    SCR_MAP_END;

    SCR_MAP_BGN(BattlegroundMapScript, map, itr, end, entry, IsBattleground);
    itr->second->OnUpdate((BattlegroundMap*)map, diff);
    SCR_MAP_END;
}

#undef SCR_MAP_BGN
#undef SCR_MAP_END

InstanceScript* ScriptMgr::CreateInstanceData(InstanceMap* map)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (InstanceScript* ai = script.second->GetInstanceScript(map)) return ai;

    ASSERT(map);

    GET_SCRIPT_RET(InstanceMapScript, map->GetScriptId(), tmpscript, NULL);
    return tmpscript->GetInstanceScript(map);
}

bool ScriptMgr::OnDummyEffect(Unit* caster, uint32 spellId, SpellEffIndex effIndex, Item* target)
{
    sScriptMgr->OnAdapterDummyItem(caster, spellId, uint8(effIndex), target);
    ASSERT(caster);
    ASSERT(target);

    GET_SCRIPT_RET(ItemScript, target->GetScriptId(), tmpscript, false);
    return tmpscript->OnDummyEffect(caster, spellId, effIndex, target);
}

bool ScriptMgr::OnQuestAccept(Player* player, Item* item, Quest const* quest)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnQuestAccept(player, item, quest)) return true;

    ASSERT(player);
    ASSERT(item);
    ASSERT(quest);

    GET_SCRIPT_RET(ItemScript, item->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestAccept(player, item, quest);
}

bool ScriptMgr::OnItemUse(Player* player, Item* item, SpellCastTargets const& targets)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnItemUse(player, item, targets)) return true;

    ASSERT(player);
    ASSERT(item);

    GET_SCRIPT_RET(ItemScript, item->GetScriptId(), tmpscript, false);
    return tmpscript->OnUse(player, item, targets);
}

bool ScriptMgr::OnItemExpire(Player* player, ItemTemplate const* proto)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnItemExpire(player, proto)) return true;

    ASSERT(player);
    ASSERT(proto);

    GET_SCRIPT_RET(ItemScript, proto->ScriptId, tmpscript, false);
    return tmpscript->OnExpire(player, proto);
}

bool ScriptMgr::OnDummyEffect(Unit* caster, uint32 spellId, SpellEffIndex effIndex, Creature* target)
{
    sScriptMgr->OnAdapterDummyCreature(caster, spellId, uint8(effIndex), target);
    ASSERT(caster);
    ASSERT(target);

    GET_SCRIPT_RET(CreatureScript, target->GetScriptId(), tmpscript, false);
    return tmpscript->OnDummyEffect(caster, spellId, effIndex, target);
}

bool ScriptMgr::OnGossipHello(Player* player, Creature* creature)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnGossipHello(player, creature)) return true;

    ASSERT(player);
    ASSERT(creature);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnGossipHello(player, creature);
}

bool ScriptMgr::OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnGossipSelect(player, creature, sender, action)) return true;

    ASSERT(player);
    ASSERT(creature);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    return tmpscript->OnGossipSelect(player, creature, sender, action);
}

bool ScriptMgr::OnGossipSelectCode(Player* player, Creature* creature, uint32 sender, uint32 action, const char* code)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnGossipSelectCode(player, creature, sender, action, code)) return true;

    ASSERT(player);
    ASSERT(creature);
    ASSERT(code);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    return tmpscript->OnGossipSelectCode(player, creature, sender, action, code);
}

bool ScriptMgr::OnQuestAccept(Player* player, Creature* creature, Quest const* quest)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnQuestAccept(player, creature, quest)) return true;

    ASSERT(player);
    ASSERT(creature);
    ASSERT(quest);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestAccept(player, creature, quest);
}

bool ScriptMgr::OnQuestSelect(Player* player, Creature* creature, Quest const* quest)
{
    ASSERT(player);
    ASSERT(creature);
    ASSERT(quest);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestSelect(player, creature, quest);
}

bool ScriptMgr::OnQuestComplete(Player* player, Creature* creature, Quest const* quest)
{
    ASSERT(player);
    ASSERT(creature);
    ASSERT(quest);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestComplete(player, creature, quest);
}

bool ScriptMgr::OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 opt)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnQuestReward(player, creature, quest, opt)) return true;

    ASSERT(player);
    ASSERT(creature);
    ASSERT(quest);

    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestReward(player, creature, quest, opt);
}

uint32 ScriptMgr::GetDialogStatus(Player* player, Creature* creature)
{
    sScriptMgr->OnAdapterCreatureDialog(player, creature);
    ASSERT(player);
    ASSERT(creature);

    /// @todo 100 is a funny magic number to have hanging around here...
    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, 100);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->GetDialogStatus(player, creature);
}

CreatureAI* ScriptMgr::GetCreatureAI(Creature* creature)
{
    ASSERT(creature);
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (CreatureAI* ai = script.second->GetCreatureAI(creature)) return ai;


    GET_SCRIPT_RET(CreatureScript, creature->GetScriptId(), tmpscript, NULL);
    return tmpscript->GetAI(creature);
}

GameObjectAI* ScriptMgr::GetGameObjectAI(GameObject* gameobject)
{
    ASSERT(gameobject);
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (GameObjectAI* ai = script.second->GetGameObjectAI(gameobject)) return ai;


    GET_SCRIPT_RET(GameObjectScript, gameobject->GetScriptId(), tmpscript, NULL);
    return tmpscript->GetAI(gameobject);
}

void ScriptMgr::OnCreatureUpdate(Creature* creature, uint32 diff)
{
    ASSERT(creature);

    GET_SCRIPT(CreatureScript, creature->GetScriptId(), tmpscript);
    tmpscript->OnUpdate(creature, diff);
}

bool ScriptMgr::OnGossipHello(Player* player, GameObject* go)
{
    ASSERT(player);
    ASSERT(go);

    GET_SCRIPT_RET(GameObjectScript, go->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnGossipHello(player, go);
}

bool ScriptMgr::OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action)
{
    ASSERT(player);
    ASSERT(go);

    GET_SCRIPT_RET(GameObjectScript, go->GetScriptId(), tmpscript, false);
    return tmpscript->OnGossipSelect(player, go, sender, action);
}

bool ScriptMgr::OnGossipSelectCode(Player* player, GameObject* go, uint32 sender, uint32 action, const char* code)
{
    ASSERT(player);
    ASSERT(go);
    ASSERT(code);

    GET_SCRIPT_RET(GameObjectScript, go->GetScriptId(), tmpscript, false);
    return tmpscript->OnGossipSelectCode(player, go, sender, action, code);
}

bool ScriptMgr::OnQuestAccept(Player* player, GameObject* go, Quest const* quest)
{
    ASSERT(player);
    ASSERT(go);
    ASSERT(quest);

    GET_SCRIPT_RET(GameObjectScript, go->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestAccept(player, go, quest);
}

bool ScriptMgr::OnQuestReward(Player* player, GameObject* go, Quest const* quest, uint32 opt)
{
    ASSERT(player);
    ASSERT(go);
    ASSERT(quest);

    GET_SCRIPT_RET(GameObjectScript, go->GetScriptId(), tmpscript, false);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->OnQuestReward(player, go, quest, opt);
}

uint32 ScriptMgr::GetDialogStatus(Player* player, GameObject* go)
{
    sScriptMgr->OnAdapterGameObjectDialog(player, go);
    ASSERT(player);
    ASSERT(go);

    /// @todo 100 is a funny magic number to have hanging around here...
    GET_SCRIPT_RET(GameObjectScript, go->GetScriptId(), tmpscript, 100);
    player->PlayerTalkClass->ClearMenus();
    return tmpscript->GetDialogStatus(player, go);
}

void ScriptMgr::OnGameObjectDestroyed(GameObject* go, Player* player)
{
    sScriptMgr->OnAdapterObjectDestroyed(go, player);

    ASSERT(go);

    GET_SCRIPT(GameObjectScript, go->GetScriptId(), tmpscript);
    tmpscript->OnDestroyed(go, player);
}

void ScriptMgr::OnGameObjectDamaged(GameObject* go, Player* player)
{
    sScriptMgr->OnAdapterObjectDamaged(go, player);

    ASSERT(go);

    GET_SCRIPT(GameObjectScript, go->GetScriptId(), tmpscript);
    tmpscript->OnDamaged(go, player);
}

void ScriptMgr::OnGameObjectLootStateChanged(GameObject* go, uint32 state, Unit* unit)
{
    sScriptMgr->OnAdapterObjectLootChanged(go, state);

    ASSERT(go);

    GET_SCRIPT(GameObjectScript, go->GetScriptId(), tmpscript);
    tmpscript->OnLootStateChanged(go, state, unit);
}

void ScriptMgr::OnGameObjectStateChanged(GameObject* go, uint32 state)
{
    sScriptMgr->OnAdapterObjectStateChanged(go, state);

    ASSERT(go);

    GET_SCRIPT(GameObjectScript, go->GetScriptId(), tmpscript);
    tmpscript->OnGameObjectStateChanged(go, state);
}

void ScriptMgr::OnGameObjectUpdate(GameObject* go, uint32 diff)
{
    ASSERT(go);

    GET_SCRIPT(GameObjectScript, go->GetScriptId(), tmpscript);
    tmpscript->OnUpdate(go, diff);
}

bool ScriptMgr::OnDummyEffect(Unit* caster, uint32 spellId, SpellEffIndex effIndex, GameObject* target)
{
    sScriptMgr->OnAdapterDummyGameObject(caster, spellId, uint8(effIndex), target);
    ASSERT(caster);
    ASSERT(target);

    GET_SCRIPT_RET(GameObjectScript, target->GetScriptId(), tmpscript, false);
    return tmpscript->OnDummyEffect(caster, spellId, effIndex, target);
}

bool ScriptMgr::OnAreaTrigger(Player* player, AreaTriggerEntry const* trigger)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (script.second->OnAreaTrigger(player, trigger)) return true;

    ASSERT(player);
    ASSERT(trigger);

    GET_SCRIPT_RET(AreaTriggerScript, sObjectMgr->GetAreaTriggerScriptId(trigger->id), tmpscript, false);
    return tmpscript->OnTrigger(player, trigger);
}

IAreaTrigger* ScriptMgr::CreateAreaTriggerInterface(uint32 entry)
{
    AreaTriggerTemplate const* atTemplate = sObjectMgr->GetAreaTriggerTemplate(entry);
    if (!atTemplate)
        return NULL;

    GET_SCRIPT_RET(SpellAreaTriggerScript, atTemplate->ScriptId, tmpscript, NULL);
    return tmpscript->GetInterface();
}

Battleground* ScriptMgr::CreateBattleground(BattlegroundTypeId /*typeId*/)
{
    /// @todo Implement script-side battlegrounds.
    ASSERT(false);
    return NULL;
}

OutdoorPvP* ScriptMgr::CreateOutdoorPvP(OutdoorPvPData const* data)
{
    ASSERT(data);

    GET_SCRIPT_RET(OutdoorPvPScript, data->ScriptId, tmpscript, NULL);
    return tmpscript->GetOutdoorPvP();
}

std::vector<ChatCommand> ScriptMgr::GetChatCommands()
{
    std::vector<ChatCommand> table;

    FOR_SCRIPTS_RET(CommandScript, itr, end, table)
    {
        std::vector<ChatCommand> cmds = itr->second->GetCommands();
        table.insert(table.end(), cmds.begin(), cmds.end());
    }

    FOR_SCRIPTS_RET(CommandScript, itr, end, table)
        itr->second->ModifyCommands(table);
    return table;
}

void ScriptMgr::OnWeatherChange(Weather* weather, WeatherState state, float grade)
{
    sScriptMgr->OnAdapterWeatherChanged(weather, uint32(state), grade);

    ASSERT(weather);

    GET_SCRIPT(WeatherScript, weather->GetScriptId(), tmpscript);
    tmpscript->OnChange(weather, state, grade);
}

void ScriptMgr::OnWeatherUpdate(Weather* weather, uint32 diff)
{
    ASSERT(weather);

    GET_SCRIPT(WeatherScript, weather->GetScriptId(), tmpscript);
    tmpscript->OnUpdate(weather, diff);
}

void ScriptMgr::OnAuctionAdd(AuctionHouseObject* ah, AuctionEntry* entry)
{
    ASSERT(ah);
    ASSERT(entry);

    FOREACH_SCRIPT(AuctionHouseScript)->OnAuctionAdd(ah, entry);
}

void ScriptMgr::OnAuctionRemove(AuctionHouseObject* ah, AuctionEntry* entry)
{
    ASSERT(ah);
    ASSERT(entry);

    FOREACH_SCRIPT(AuctionHouseScript)->OnAuctionRemove(ah, entry);
}

void ScriptMgr::OnAuctionSuccessful(AuctionHouseObject* ah, AuctionEntry* entry)
{
    ASSERT(ah);
    ASSERT(entry);

    FOREACH_SCRIPT(AuctionHouseScript)->OnAuctionSuccessful(ah, entry);
}

void ScriptMgr::OnAuctionExpire(AuctionHouseObject* ah, AuctionEntry* entry)
{
    ASSERT(ah);
    ASSERT(entry);

    FOREACH_SCRIPT(AuctionHouseScript)->OnAuctionExpire(ah, entry);
}

bool ScriptMgr::OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
{
    ASSERT(condition);

    GET_SCRIPT_RET(ConditionScript, condition->ScriptId, tmpscript, true);
    return tmpscript->OnConditionCheck(condition, sourceInfo);
}

void ScriptMgr::OnInstall(Vehicle* veh)
{
    ASSERT(veh);
    ASSERT(veh->GetBase()->GetTypeId() == TypeID::TYPEID_UNIT);

    GET_SCRIPT(VehicleScript, veh->GetBase()->ToCreature()->GetScriptId(), tmpscript);
    tmpscript->OnInstall(veh);
}

void ScriptMgr::OnUninstall(Vehicle* veh)
{
    ASSERT(veh);
    ASSERT(veh->GetBase()->GetTypeId() == TypeID::TYPEID_UNIT);

    GET_SCRIPT(VehicleScript, veh->GetBase()->ToCreature()->GetScriptId(), tmpscript);
    tmpscript->OnUninstall(veh);
}

void ScriptMgr::OnReset(Vehicle* veh)
{
    ASSERT(veh);
    ASSERT(veh->GetBase()->GetTypeId() == TypeID::TYPEID_UNIT);

    GET_SCRIPT(VehicleScript, veh->GetBase()->ToCreature()->GetScriptId(), tmpscript);
    tmpscript->OnReset(veh);
}

void ScriptMgr::OnInstallAccessory(Vehicle* veh, Creature* accessory)
{
    ASSERT(veh);
    ASSERT(veh->GetBase()->GetTypeId() == TypeID::TYPEID_UNIT);
    ASSERT(accessory);

    GET_SCRIPT(VehicleScript, veh->GetBase()->ToCreature()->GetScriptId(), tmpscript);
    tmpscript->OnInstallAccessory(veh, accessory);
}

void ScriptMgr::OnAddPassenger(Vehicle* veh, Unit* passenger, int8 seatId)
{
    ASSERT(veh);
    ASSERT(veh->GetBase()->GetTypeId() == TypeID::TYPEID_UNIT);
    ASSERT(passenger);

    GET_SCRIPT(VehicleScript, veh->GetBase()->ToCreature()->GetScriptId(), tmpscript);
    tmpscript->OnAddPassenger(veh, passenger, seatId);
}

void ScriptMgr::OnRemovePassenger(Vehicle* veh, Unit* passenger)
{
    ASSERT(veh);
    ASSERT(veh->GetBase()->GetTypeId() == TypeID::TYPEID_UNIT);
    ASSERT(passenger);

    GET_SCRIPT(VehicleScript, veh->GetBase()->ToCreature()->GetScriptId(), tmpscript);
    tmpscript->OnRemovePassenger(veh, passenger);
}

void ScriptMgr::OnDynamicObjectUpdate(DynamicObject* dynobj, uint32 diff)
{
    ASSERT(dynobj);

    FOR_SCRIPTS(DynamicObjectScript, itr, end)
        itr->second->OnUpdate(dynobj, diff);
}

void ScriptMgr::OnAddPassenger(Transport* transport, Player* player)
{
    ASSERT(transport);
    ASSERT(player);

    GET_SCRIPT(TransportScript, transport->GetScriptId(), tmpscript);
    tmpscript->OnAddPassenger(transport, player);
}

void ScriptMgr::OnAddCreaturePassenger(Transport* transport, Creature* creature)
{
    ASSERT(transport);
    ASSERT(creature);

    GET_SCRIPT(TransportScript, transport->GetScriptId(), tmpscript);
    tmpscript->OnAddCreaturePassenger(transport, creature);
}

void ScriptMgr::OnRemovePassenger(Transport* transport, Player* player)
{
    ASSERT(transport);
    ASSERT(player);

    GET_SCRIPT(TransportScript, transport->GetScriptId(), tmpscript);
    tmpscript->OnRemovePassenger(transport, player);
}

void ScriptMgr::OnTransportCreate(Transport* transport)
{
    ASSERT(transport);

    GET_SCRIPT(TransportScript, transport->GetScriptId(), tmpscript);
    tmpscript->OnCreate(transport);
}

void ScriptMgr::OnTransportUpdate(Transport* transport, uint32 diff)
{
    ASSERT(transport);

    GET_SCRIPT(TransportScript, transport->GetScriptId(), tmpscript);
    tmpscript->OnUpdate(transport, diff);
}

void ScriptMgr::OnRelocate(Transport* transport, uint32 waypointId, uint32 mapId, float x, float y, float z)
{
    GET_SCRIPT(TransportScript, transport->GetScriptId(), tmpscript);
    tmpscript->OnRelocate(transport, waypointId, mapId, x, y, z);
}

void ScriptMgr::OnStartup()
{
    FOREACH_SCRIPT(WorldScript)->OnStartup();
}

void ScriptMgr::OnShutdown()
{
    FOREACH_SCRIPT(WorldScript)->OnShutdown();
}

bool ScriptMgr::OnCriteriaCheck(uint32 scriptId, Player* source, Unit* target)
{
    ASSERT(source);
    // target can be NULL.

    GET_SCRIPT_RET(AchievementCriteriaScript, scriptId, tmpscript, false);
    return tmpscript->OnCheck(source, target);
}

// Player
void ScriptMgr::OnPVPKill(Player* killer, Player* killed)
{
    FOREACH_SCRIPT(PlayerScript)->OnPVPKill(killer, killed);
}

void ScriptMgr::OnCreatureKill(Player* killer, Creature* killed)
{
    FOREACH_SCRIPT(PlayerScript)->OnCreatureKill(killer, killed);
}

void ScriptMgr::OnPlayerKilledByCreature(Creature* killer, Player* killed)
{
    FOREACH_SCRIPT(PlayerScript)->OnPlayerKilledByCreature(killer, killed);
}

void ScriptMgr::OnPlayerLevelChanged(Player* player, uint8 oldLevel)
{
    FOREACH_SCRIPT(PlayerScript)->OnLevelChanged(player, oldLevel);
}

void ScriptMgr::OnPlayerFreeTalentPointsChanged(Player* player, uint32 points)
{
    FOREACH_SCRIPT(PlayerScript)->OnFreeTalentPointsChanged(player, points);
}

void ScriptMgr::OnPlayerTalentsReset(Player* player, bool noCost)
{
    FOREACH_SCRIPT(PlayerScript)->OnTalentsReset(player, noCost);
}

void ScriptMgr::OnPlayerMoneyChanged(Player* player, int64& amount)
{
    FOREACH_SCRIPT(PlayerScript)->OnMoneyChanged(player, amount);
}

void ScriptMgr::OnGivePlayerXP(Player* player, uint32& amount, Unit* victim)
{
    FOREACH_SCRIPT(PlayerScript)->OnGiveXP(player, amount, victim);
}

void ScriptMgr::OnGivePlayerXPWithBonus(Player* player, uint32& amount, uint32& bonus, Unit* victim)
{
    FOREACH_SCRIPT(PlayerScript)->OnGiveXPWithBonus(player, amount, bonus, victim);
}

void ScriptMgr::OnPlayerReputationChange(Player* player, uint32 factionID, int32& standing, bool incremental)
{
    FOREACH_SCRIPT(PlayerScript)->OnReputationChange(player, factionID, standing, incremental);
}

void ScriptMgr::OnPlayerDuelRequest(Player* target, Player* challenger)
{
    FOREACH_SCRIPT(PlayerScript)->OnDuelRequest(target, challenger);
}

void ScriptMgr::OnPlayerDuelStart(Player* player1, Player* player2)
{
    FOREACH_SCRIPT(PlayerScript)->OnDuelStart(player1, player2);
}

void ScriptMgr::OnPlayerDuelEnd(Player* winner, Player* loser, DuelCompleteType type)
{
    FOREACH_SCRIPT(PlayerScript)->OnDuelEnd(winner, loser, type);
}

bool ScriptMgr::OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (!script.second->OnChat(player, type, lang, msg)) return false;
    for (auto const& script : ScriptRegistry<PlayerScript>::ScriptPointerList)
        script.second->OnChat(player, type, lang, msg);
    return true;
}

bool ScriptMgr::OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Player* receiver)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (!script.second->OnChat(player, type, lang, msg, receiver)) return false;
    for (auto const& script : ScriptRegistry<PlayerScript>::ScriptPointerList)
        script.second->OnChat(player, type, lang, msg, receiver);
    return true;
}

bool ScriptMgr::OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Group* group)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (!script.second->OnChat(player, type, lang, msg, group)) return false;
    for (auto const& script : ScriptRegistry<PlayerScript>::ScriptPointerList)
        script.second->OnChat(player, type, lang, msg, group);
    return true;
}

bool ScriptMgr::OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Guild* guild)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (!script.second->OnChat(player, type, lang, msg, guild)) return false;
    for (auto const& script : ScriptRegistry<PlayerScript>::ScriptPointerList)
        script.second->OnChat(player, type, lang, msg, guild);
    return true;
}

bool ScriptMgr::OnPlayerChat(Player* player, ChatMsg type, Language lang, std::string& msg, Channel* channel)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (!script.second->OnChat(player, type, lang, msg, channel)) return false;
    for (auto const& script : ScriptRegistry<PlayerScript>::ScriptPointerList)
        script.second->OnChat(player, type, lang, msg, channel);
    return true;
}

void ScriptMgr::OnPlayerEmote(Player* player, uint32 emote)
{
    FOREACH_SCRIPT(PlayerScript)->OnEmote(player, emote);
}

void ScriptMgr::OnPlayerTextEmote(Player* player, uint32 textEmote, uint32 emoteNum, uint64 guid)
{
    FOREACH_SCRIPT(PlayerScript)->OnTextEmote(player, textEmote, emoteNum, guid);
}

void ScriptMgr::OnPlayerSpellCast(Player* player, Spell* spell, bool skipCheck)
{
    FOREACH_SCRIPT(PlayerScript)->OnSpellCast(player, spell, skipCheck);
}

bool ScriptMgr::OnPlayerValidateMovement(Player* player, Unit* mover, MovementInfo const& movement, uint16 opcode)
{
    FOR_SCRIPTS_RET(PlayerScript, itr, end, true)
        if (!itr->second->OnValidateMovement(player, mover, movement, opcode))
            return false;
    return true;
}

void ScriptMgr::OnPlayerMovementApplied(Player* player, Unit* mover, MovementInfo const& movement, uint16 opcode)
{
    FOREACH_SCRIPT(PlayerScript)->OnMovementApplied(player, mover, movement, opcode);
}

void ScriptMgr::OnPlayerKnockback(Player* player, Unit* mover, float speedXY, float speedZ)
{
    FOREACH_SCRIPT(PlayerScript)->OnKnockback(player, mover, speedXY, speedZ);
}

void ScriptMgr::OnPlayerMovementChanged(Player* player, Unit* mover, PlayerMovementChange change)
{
    FOREACH_SCRIPT(PlayerScript)->OnMovementChanged(player, mover, change);
}

void ScriptMgr::OnPlayerLogin(Player* player, bool firstLogin)
{
    FOREACH_SCRIPT(PlayerScript)->OnLogin(player, firstLogin);
}

void ScriptMgr::OnPlayerLogout(Player* player)
{
    FOREACH_SCRIPT(PlayerScript)->OnLogout(player);
}

void ScriptMgr::OnPlayerUpdate(Player* player, uint32 diff)
{
    FOREACH_SCRIPT(PlayerScript)->OnUpdate(player, diff);
}

void ScriptMgr::OnPlayerQuestAdd(Player* player, Quest const* quest)
{
    sScriptMgr->OnAdapterQuestStatusChanged(player, quest->GetQuestId(), uint8(player->GetQuestStatus(quest->GetQuestId())));

    FOREACH_SCRIPT(PlayerScript)->OnQuestAdd(player, quest);
}

void ScriptMgr::OnPlayerCinematicComplete(Player* player)
{
    FOREACH_SCRIPT(PlayerScript)->OnCinematicComplete(player);
}

void ScriptMgr::OnPlayerQuestReward(Player* player, Quest const* quest, Object* questGiver)
{
    sScriptMgr->OnAdapterQuestStatusChanged(player, quest->GetQuestId(), uint8(player->GetQuestStatus(quest->GetQuestId())));

    FOREACH_SCRIPT(PlayerScript)->OnQuestReward(player, quest, questGiver);
}

void ScriptMgr::OnPlayerLootItem(Player* player, Item* item, uint32 count)
{
    sScriptMgr->OnAdapterLootReceived(player, item, count);

    if (!item)
        return;
    FOREACH_SCRIPT(PlayerScript)->OnLootItem(player, item, count);
}

void ScriptMgr::OnPlayerQuestRewardItem(Player* player, Item* item, Quest const* quest)
{
    if (!item)
        return;
    FOREACH_SCRIPT(PlayerScript)->OnQuestRewardItem(player, item, quest);
}

void ScriptMgr::OnPlayerCreate(Player* player)
{
    FOREACH_SCRIPT(PlayerScript)->OnCreate(player);
}

void ScriptMgr::OnPlayerDelete(uint64 guid)
{
    FOREACH_SCRIPT(PlayerScript)->OnDelete(guid);
}

void ScriptMgr::OnPlayerSave(Player* player)
{
    FOREACH_SCRIPT(PlayerScript)->OnSave(player);
}

void ScriptMgr::OnPlayerBindToInstance(Player* player, DifficultyID difficulty, uint32 mapid, bool permanent)
{
    FOREACH_SCRIPT(PlayerScript)->OnBindToInstance(player, difficulty, mapid, permanent);
}

void ScriptMgr::OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 newArea)
{
    FOREACH_SCRIPT(PlayerScript)->OnUpdateZone(player, newZone, newArea);
}

// Guild
void ScriptMgr::OnGuildAddMember(Guild* guild, Player* player, uint8& plRank)
{
    FOREACH_SCRIPT(GuildScript)->OnAddMember(guild, player, plRank);
}

void ScriptMgr::OnGuildRemoveMember(Guild* guild, Player* player, bool isDisbanding, bool isKicked)
{
    FOREACH_SCRIPT(GuildScript)->OnRemoveMember(guild, player, isDisbanding, isKicked);
}

void ScriptMgr::OnGuildMOTDChanged(Guild* guild, const std::string& newMotd)
{
    FOREACH_SCRIPT(GuildScript)->OnMOTDChanged(guild, newMotd);
}

void ScriptMgr::OnGuildInfoChanged(Guild* guild, const std::string& newInfo)
{
    FOREACH_SCRIPT(GuildScript)->OnInfoChanged(guild, newInfo);
}

void ScriptMgr::OnGuildCreate(Guild* guild, Player* leader, const std::string& name)
{
    FOREACH_SCRIPT(GuildScript)->OnCreate(guild, leader, name);
}

void ScriptMgr::OnGuildDisband(Guild* guild)
{
    FOREACH_SCRIPT(GuildScript)->OnDisband(guild);
}

void ScriptMgr::OnGuildMemberWitdrawMoney(Guild* guild, Player* player, uint64& amount, bool isRepair)
{
    FOREACH_SCRIPT(GuildScript)->OnMemberWitdrawMoney(guild, player, amount, isRepair);
}

void ScriptMgr::OnGuildMemberDepositMoney(Guild* guild, Player* player, uint64& amount)
{
    FOREACH_SCRIPT(GuildScript)->OnMemberDepositMoney(guild, player, amount);
}

void ScriptMgr::OnGuildItemMove(Guild* guild, Player* player, Item* pItem, bool isSrcBank, uint8 srcContainer, uint8 srcSlotId,
    bool isDestBank, uint8 destContainer, uint8 destSlotId)
{
    FOREACH_SCRIPT(GuildScript)->OnItemMove(guild, player, pItem, isSrcBank, srcContainer, srcSlotId, isDestBank, destContainer, destSlotId);
}

void ScriptMgr::OnGuildEvent(Guild* guild, uint8 eventType, uint32 playerGuid1, uint32 playerGuid2, uint8 newRank)
{
    FOREACH_SCRIPT(GuildScript)->OnEvent(guild, eventType, playerGuid1, playerGuid2, newRank);
}

void ScriptMgr::OnGuildBankEvent(Guild* guild, uint8 eventType, uint8 tabId, uint32 playerGuid, uint32 itemOrMoney, uint16 itemStackCount, uint8 destTabId)
{
    FOREACH_SCRIPT(GuildScript)->OnBankEvent(guild, eventType, tabId, playerGuid, itemOrMoney, itemStackCount, destTabId);
}

// Group
void ScriptMgr::OnGroupAddMember(Group* group, uint64 guid)
{
    ASSERT(group);
    FOREACH_SCRIPT(GroupScript)->OnAddMember(group, guid);
}

void ScriptMgr::OnGroupInviteMember(Group* group, uint64 guid)
{
    ASSERT(group);
    FOREACH_SCRIPT(GroupScript)->OnInviteMember(group, guid);
}

void ScriptMgr::OnGroupRemoveMember(Group* group, uint64 guid, RemoveMethod method, uint64 kicker, const char* reason)
{
    ASSERT(group);
    FOREACH_SCRIPT(GroupScript)->OnRemoveMember(group, guid, method, kicker, reason);
}

void ScriptMgr::OnGroupChangeLeader(Group* group, uint64 newLeaderGuid, uint64 oldLeaderGuid)
{
    ASSERT(group);
    FOREACH_SCRIPT(GroupScript)->OnChangeLeader(group, newLeaderGuid, oldLeaderGuid);
}

void ScriptMgr::OnGroupDisband(Group* group)
{
    ASSERT(group);
    FOREACH_SCRIPT(GroupScript)->OnDisband(group);
}

// Unit
void ScriptMgr::OnHeal(Unit* healer, Unit* reciever, uint32& gain)
{
    FOREACH_SCRIPT(UnitScript)->OnHeal(healer, reciever, gain);
}

void ScriptMgr::OnDamage(Unit* attacker, Unit* victim, uint32& damage)
{
    FOREACH_SCRIPT(UnitScript)->OnDamage(attacker, victim, damage);
}

void ScriptMgr::ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& damage)
{
    FOREACH_SCRIPT(UnitScript)->ModifyPeriodicDamageAurasTick(target, attacker, damage);
}

void ScriptMgr::ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage)
{
    FOREACH_SCRIPT(UnitScript)->ModifyMeleeDamage(target, attacker, damage);
}

void ScriptMgr::ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage)
{
    FOREACH_SCRIPT(UnitScript)->ModifySpellDamageTaken(target, attacker, damage);
}

SpellScriptLoader::SpellScriptLoader(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<SpellScriptLoader>::AddScript(this);
}

ServerScript::ServerScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<ServerScript>::AddScript(this);
}

WorldScript::WorldScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<WorldScript>::AddScript(this);
}

FormulaScript::FormulaScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<FormulaScript>::AddScript(this);
}

UnitScript::UnitScript(const char* name, bool addToScripts)
    : ScriptObject(name)
{
    if (addToScripts)
        ScriptRegistry<UnitScript>::AddScript(this);
}

WorldMapScript::WorldMapScript(const char* name, uint32 mapId)
    : ScriptObject(name), MapScript<Map>(mapId)
{
    if (GetEntry() && !GetEntry()->IsWorldMap())
        SF_LOG_ERROR("scripts", "WorldMapScript for map %u is invalid.", mapId);

    ScriptRegistry<WorldMapScript>::AddScript(this);
}

InstanceMapScript::InstanceMapScript(const char* name, uint32 mapId)
    : ScriptObject(name), MapScript<InstanceMap>(mapId)
{
    if (GetEntry() && !GetEntry()->IsInstance())
        SF_LOG_ERROR("scripts", "InstanceMapScript for map %u is invalid.", mapId);

    ScriptRegistry<InstanceMapScript>::AddScript(this);
}

BattlegroundMapScript::BattlegroundMapScript(const char* name, uint32 mapId)
    : ScriptObject(name), MapScript<BattlegroundMap>(mapId)
{
    if (GetEntry() && !GetEntry()->IsBattleground())
        SF_LOG_ERROR("scripts", "BattlegroundMapScript for map %u is invalid.", mapId);

    ScriptRegistry<BattlegroundMapScript>::AddScript(this);
}

ItemScript::ItemScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<ItemScript>::AddScript(this);
}

CreatureScript::CreatureScript(const char* name)
    : UnitScript(name, false)
{
    ScriptRegistry<CreatureScript>::AddScript(this);
}

GameObjectScript::GameObjectScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<GameObjectScript>::AddScript(this);
}

AreaTriggerScript::AreaTriggerScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<AreaTriggerScript>::AddScript(this);
}

SpellAreaTriggerScript::SpellAreaTriggerScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<SpellAreaTriggerScript>::AddScript(this);
}

BattlegroundScript::BattlegroundScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<BattlegroundScript>::AddScript(this);
}

OutdoorPvPScript::OutdoorPvPScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<OutdoorPvPScript>::AddScript(this);
}

CommandScript::CommandScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<CommandScript>::AddScript(this);
}

WeatherScript::WeatherScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<WeatherScript>::AddScript(this);
}

AuctionHouseScript::AuctionHouseScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<AuctionHouseScript>::AddScript(this);
}

ConditionScript::ConditionScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<ConditionScript>::AddScript(this);
}

VehicleScript::VehicleScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<VehicleScript>::AddScript(this);
}

DynamicObjectScript::DynamicObjectScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<DynamicObjectScript>::AddScript(this);
}

TransportScript::TransportScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<TransportScript>::AddScript(this);
}

AchievementCriteriaScript::AchievementCriteriaScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<AchievementCriteriaScript>::AddScript(this);
}

PlayerScript::PlayerScript(const char* name)
    : UnitScript(name, false)
{
    ScriptRegistry<PlayerScript>::AddScript(this);
}

GuildScript::GuildScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<GuildScript>::AddScript(this);
}

GroupScript::GroupScript(const char* name)
    : ScriptObject(name)
{
    ScriptRegistry<GroupScript>::AddScript(this);
}

PvPScript::PvPScript(char const* name) : ScriptObject(name)
{
    ScriptRegistry<PvPScript>::AddScript(this);
}

bool ScriptMgr::SelectBGGroups(BattlegroundQueue* q, Battleground* bg, uint8 bracket, uint32 min, uint32 max, bool fill) const
{
    FOR_SCRIPTS_RET(PvPScript, itr, end, false)
        if (itr->second->SelectBGGroups(q, bg, bracket, min, max, fill))
            return true;
    return false;
}

bool ScriptMgr::CanJoinBG(Player* p, Group* g) const
{
    FOR_SCRIPTS_RET(PvPScript, itr, end, true)
        if (!itr->second->CanJoinBG(p, g))
            return false;
    return true;
}

bool ScriptMgr::HandleBGQueueAnnounce(BattlegroundQueue* q, Battleground* bg, Player* p, uint8 bracket, uint32 minLevel, uint32 maxLevel) const
{
    FOR_SCRIPTS_RET(PvPScript, itr, end, false)
        if (itr->second->HandleBGQueueAnnounce(q, bg, p, bracket, minLevel, maxLevel))
            return true;
    return false;
}

void ScriptMgr::BeforeBGAddPlayer(Battleground* bg, Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeBGAddPlayer(bg, p);
}

void ScriptMgr::AfterBGAddPlayer(Battleground* bg, Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->AfterBGAddPlayer(bg, p);
}

void ScriptMgr::AfterBGRemovePlayer(Battleground* bg, Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->AfterBGRemovePlayer(bg, p);
}

void ScriptMgr::BeforeBGStart(Battleground* bg) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeBGStart(bg);
}

void ScriptMgr::OnFactionUpdate(Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->OnFactionUpdate(p);
}

void ScriptMgr::OnResurrect(Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->OnResurrect(p);
}

void ScriptMgr::BeforeTeamChat(Player* p, ChatMsg type, Language& lang) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeTeamChat(p, type, lang);
}

void ScriptMgr::BeforeReputation(Player* p, uint32& faction, int32& amount, bool incremental) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeReputation(p, faction, amount, incremental);
}

void ScriptMgr::BeforeBFEnter(Battlefield* bf, Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeBFEnter(bf, p);
}

void ScriptMgr::BeforeBFJoin(Battlefield* bf, Player* p, TeamId& team) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeBFJoin(bf, p, team);
}

void ScriptMgr::AfterBFJoin(Battlefield* bf, Player* p, bool success) const
{
    FOREACH_SCRIPT(PvPScript)->AfterBFJoin(bf, p, success);
}

void ScriptMgr::AfterBFLeave(Battlefield* bf, Player* p) const
{
    FOREACH_SCRIPT(PvPScript)->AfterBFLeave(bf, p);
}

void ScriptMgr::BeforeBFEnd(Battlefield* bf) const
{
    FOREACH_SCRIPT(PvPScript)->BeforeBFEnd(bf);
}

void ScriptMgr::AfterBFEnd(Battlefield* bf) const
{
    FOREACH_SCRIPT(PvPScript)->AfterBFEnd(bf);
}

void ScriptMgr::OnBFKill(Battlefield* bf, Player* killer, Unit* victim) const
{
    FOREACH_SCRIPT(PvPScript)->OnBFKill(bf, killer, victim);
}

// Instantiate static members of ScriptRegistry.
template<class TScript> std::map<uint32, TScript*> ScriptRegistry<TScript>::ScriptPointerList;
template<class TScript> uint32 ScriptRegistry<TScript>::_scriptIdCounter = 0;

// Specialize for each script type class like so:
template class ScriptRegistry<SpellScriptLoader>;
template class ScriptRegistry<ServerScript>;
template class ScriptRegistry<WorldScript>;
template class ScriptRegistry<FormulaScript>;
template class ScriptRegistry<GlobalScript>;
template class ScriptRegistry<WorldMapScript>;
template class ScriptRegistry<InstanceMapScript>;
template class ScriptRegistry<BattlegroundMapScript>;
template class ScriptRegistry<ItemScript>;
template class ScriptRegistry<CreatureScript>;
template class ScriptRegistry<GameObjectScript>;
template class ScriptRegistry<AreaTriggerScript>;
template class ScriptRegistry<SpellAreaTriggerScript>;
template class ScriptRegistry<BattlegroundScript>;
template class ScriptRegistry<OutdoorPvPScript>;
template class ScriptRegistry<PvPScript>;
template class ScriptRegistry<CommandScript>;
template class ScriptRegistry<WeatherScript>;
template class ScriptRegistry<AuctionHouseScript>;
template class ScriptRegistry<ConditionScript>;
template class ScriptRegistry<VehicleScript>;
template class ScriptRegistry<DynamicObjectScript>;
template class ScriptRegistry<TransportScript>;
template class ScriptRegistry<AchievementCriteriaScript>;
template class ScriptRegistry<PlayerScript>;
template class ScriptRegistry<GuildScript>;
template class ScriptRegistry<GroupScript>;
template class ScriptRegistry<UnitScript>;

// Undefine utility macros.
#undef GET_SCRIPT_RET
#undef GET_SCRIPT
#undef FOREACH_SCRIPT
#undef FOR_SCRIPTS_RET
#undef FOR_SCRIPTS
#undef SCR_REG_LST
#undef SCR_REG_ITR
#undef SCR_REG_MAP

GlobalScript::GlobalScript(char const* name) : ScriptObject(name)
{
    ScriptRegistry<GlobalScript>::AddScript(this);
}

bool ScriptMgr::OnBeforeCommand(Player* player, char const* text)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        if (!script.second->OnCommand(player, text)) return false;
    return true;
}

void ScriptMgr::OnGlobalBeforeCast(Spell* spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnBeforeCast(spell);
}

void ScriptMgr::OnGlobalAfterCast(Spell* spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnAfterCast(spell);
}

uint32 ScriptMgr::OnGlobalCheckCast(Spell* spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
    {
        uint32 result = script.second->OnCheckCast(spell);
        if (result != uint32(SpellCastResult::SPELL_CAST_OK))
            return result;
    }
    return uint32(SpellCastResult::SPELL_CAST_OK);
}

void ScriptMgr::OnGlobalSpellCast(Spell* spell, bool skipCheck)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnSpellCast(spell, skipCheck);
}

void ScriptMgr::OnGlobalObjectAreaTargetSelect(Spell* spell, uint8 index, std::list<WorldObject*>& targets)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnObjectAreaTargetSelect(spell, index, targets);
}

void ScriptMgr::OnGlobalObjectTargetSelect(Spell* spell, uint8 index, WorldObject*& target)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnObjectTargetSelect(spell, index, target);
}

void ScriptMgr::OnGlobalDestinationTargetSelect(Spell* spell, uint8 index, SpellDestination& target)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnDestinationTargetSelect(spell, index, target);
}

void ScriptMgr::OnGlobalBeforeSpellHit(Spell* spell, uint8 miss)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnBeforeSpellHit(spell, miss);
}

void ScriptMgr::OnGlobalSpellHit(Spell* spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnSpellHit(spell);
}

void ScriptMgr::OnGlobalAfterSpellHit(Spell* spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnAfterSpellHit(spell);
}

bool ScriptMgr::OnGlobalEffectLaunch(Spell* spell, uint8 index, uint8 mode, bool preventDefault)
{
    bool result = preventDefault;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnEffectLaunch(spell, index, mode, preventDefault) || result;
    return result;
}

bool ScriptMgr::OnGlobalEffectLaunchTarget(Spell* spell, uint8 index, uint8 mode, bool preventDefault)
{
    bool result = preventDefault;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnEffectLaunchTarget(spell, index, mode, preventDefault) || result;
    return result;
}

bool ScriptMgr::OnGlobalEffectHit(Spell* spell, uint8 index, uint8 mode, bool preventDefault)
{
    bool result = preventDefault;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnEffectHit(spell, index, mode, preventDefault) || result;
    return result;
}

bool ScriptMgr::OnGlobalEffectHitTarget(Spell* spell, uint8 index, uint8 mode, bool preventDefault)
{
    bool result = preventDefault;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnEffectHitTarget(spell, index, mode, preventDefault) || result;
    return result;
}

void ScriptMgr::OnGlobalAuraDispel(Aura* aura, DispelInfo* info)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnAuraDispel(aura, info);
}

bool ScriptMgr::OnGlobalAuraApplication(Aura* aura, AuraEffect const* effect, Unit* target, uint8 mode, bool apply)
{
    bool result = false;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnAuraApplication(aura, effect, target, mode, apply) || result;
    return result;
}

bool ScriptMgr::OnGlobalPeriodicTick(Aura* aura, AuraEffect const* effect, Unit* target)
{
    bool result = false;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnPeriodicTick(aura, effect, target) || result;
    return result;
}

void ScriptMgr::OnGlobalPeriodicUpdate(Aura* aura, AuraEffect const* effect)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnPeriodicUpdate(aura, effect);
}

void ScriptMgr::OnGlobalAuraCalcAmount(Aura* aura, AuraEffect const* effect, int32& amount, bool& recalculate)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnAuraCalcAmount(aura, effect, amount, recalculate);
}

void ScriptMgr::OnGlobalCalcPeriodic(Aura* aura, AuraEffect const* effect, bool& periodic, int32& amplitude)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnCalcPeriodic(aura, effect, periodic, amplitude);
}

bool ScriptMgr::OnGlobalAuraCanProc(Aura* aura, ProcEventInfo& info)
{
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnAuraCanProc(aura, info) && result;
    return result;
}

bool ScriptMgr::OnGlobalAuraProc(Aura* aura, ProcEventInfo& info)
{
    bool result = false;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnAuraProc(aura, info) || result;
    return result;
}

void ScriptMgr::OnAdapterRepop(Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnRepop(player);
}

void ScriptMgr::OnAdapterLearnSpell(Player* player, uint32 spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnLearnSpell(player, spell);
}

void ScriptMgr::OnAdapterLearnTalents(Player* player, uint32 talent, uint32 rank, uint32 spell)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnLearnTalents(player, talent, rank, spell);
}

void ScriptMgr::OnAdapterUpdateArea(Player* player, uint32 oldArea, uint32 newArea)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnUpdateArea(player, oldArea, newArea);
}

void ScriptMgr::OnAdapterSkillChange(Player* player, uint32 skill, uint32& value)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnSkillChange(player, skill, value);
}

void ScriptMgr::OnAdapterPlayerEnterCombat(Player* player, Unit* enemy)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnPlayerEnterCombat(player, enemy);
}

void ScriptMgr::OnAdapterPlayerLeaveCombat(Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnPlayerLeaveCombat(player);
}

void ScriptMgr::OnAdapterPlayerKilledByEnvironment(Player* player, uint8 type)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnPlayerKilledByEnvironment(player, type);
}

void ScriptMgr::OnAdapterAchievementComplete(Player* player, uint32 achievement)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnAchievementComplete(player, achievement);
}

void ScriptMgr::OnAdapterDiscoverArea(Player* player, uint32 area)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnDiscoverArea(player, area);
}

void ScriptMgr::OnAdapterQuestStatusChanged(Player* player, uint32 quest, uint8 status)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnQuestStatusChanged(player, quest, status);
}

void ScriptMgr::OnAdapterQuestAbandon(Player* player, uint32 quest)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnQuestAbandon(player, quest);
}

void ScriptMgr::OnAdapterResurrected(Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnResurrected(player);
}

bool ScriptMgr::OnAdapterPacketReceiveFilter(WorldSession* session, WorldPacket& packet)
{
    auto originalOpcode = packet.GetOpcode();
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnPacketReceiveFilter(session, packet) && result;
    return result && packet.GetOpcode() == originalOpcode;
}

bool ScriptMgr::OnAdapterPacketSendFilter(WorldSession* session, WorldPacket const& packet)
{
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnPacketSendFilter(session, packet) && result;
    return result;
}

void ScriptMgr::OnAdapterBGCreate(Battleground* bg)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnBGCreate(bg);
}

void ScriptMgr::OnAdapterBGStart(Battleground* bg)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnBGStart(bg);
}

void ScriptMgr::OnAdapterBGDestroy(Battleground* bg)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnBGDestroy(bg);
}

void ScriptMgr::OnAdapterBGEnd(Battleground* bg, uint32 winner)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnBGEnd(bg, winner);
}

void ScriptMgr::OnAdapterGroupCreate(Group* group, uint64 leader, uint8 type)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGroupCreate(group, leader, type);
}

bool ScriptMgr::OnAdapterGroupAccept(Group* group, Player* player)
{
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnGroupAccept(group, player) && result;
    return result;
}

bool ScriptMgr::OnAdapterTradeInit(Player* player, Player* target)
{
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnTradeInit(player, target) && result;
    return result;
}

bool ScriptMgr::OnAdapterTradeAccept(Player* player, Player* target)
{
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnTradeAccept(player, target) && result;
    return result;
}

bool ScriptMgr::OnAdapterSendMail(Player* player, uint64 recipient)
{
    bool result = true;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnSendMail(player, recipient) && result;
    return result;
}

void ScriptMgr::OnAdapterItemAdded(Player* player, Item* item)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnItemAdded(player, item);
}

void ScriptMgr::OnAdapterItemRemoved(Player* player, Item* item)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnItemRemoved(player, item);
}

void ScriptMgr::OnAdapterItemEquipped(Player* player, Item* item, uint8 slot)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnItemEquipped(player, item, slot);
}

void ScriptMgr::OnAdapterItemUnequipped(Player* player, Item* item, uint8 slot)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnItemUnequipped(player, item, slot);
}

uint32 ScriptMgr::OnAdapterCanUseItem(Player const* player, uint32 item)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
    { auto result = script.second->OnCanUseItem(player, item); if (result != 0) return result; }
    return 0;
}

void ScriptMgr::OnAdapterLootReceived(Player* player, Item* item, uint32 count)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnLootReceived(player, item, count);
}

void ScriptMgr::OnAdapterLootMoney(Player* player, uint32 amount)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnLootMoney(player, amount);
}

void ScriptMgr::OnAdapterCreatureAdded(Creature* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnCreatureAdded(object);
}

void ScriptMgr::OnAdapterCreatureRemoved(Creature* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnCreatureRemoved(object);
}

void ScriptMgr::OnAdapterCreatureDeleted(Creature* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnCreatureDeleted(object);
}

void ScriptMgr::OnAdapterGameObjectAdded(GameObject* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGameObjectAdded(object);
}

void ScriptMgr::OnAdapterGameObjectRemoved(GameObject* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGameObjectRemoved(object);
}

void ScriptMgr::OnAdapterGameObjectDeleted(GameObject* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGameObjectDeleted(object);
}

void ScriptMgr::OnAdapterMapPlayerEnter(Map* map, Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnMapPlayerEnter(map, player);
}

void ScriptMgr::OnAdapterMapPlayerLeave(Map* map, Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnMapPlayerLeave(map, player);
}

void ScriptMgr::OnAdapterObjectDamaged(GameObject* object, Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnObjectDamaged(object, player);
}

void ScriptMgr::OnAdapterObjectDestroyed(GameObject* object, Player* player)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnObjectDestroyed(object, player);
}

void ScriptMgr::OnAdapterObjectStateChanged(GameObject* object, uint32 state)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnObjectStateChanged(object, state);
}

void ScriptMgr::OnAdapterObjectLootChanged(GameObject* object, uint32 state)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnObjectLootChanged(object, state);
}

bool ScriptMgr::OnAdapterObjectUse(Player* player, GameObject* object)
{
    bool result = false;
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        result = script.second->OnObjectUse(player, object) || result;
    return result;
}

void ScriptMgr::OnAdapterDummyItem(Unit* caster, uint32 spell, uint8 index, Item* target)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnDummyItem(caster, spell, index, target);
}

void ScriptMgr::OnAdapterDummyCreature(Unit* caster, uint32 spell, uint8 index, Creature* target)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnDummyCreature(caster, spell, index, target);
}

void ScriptMgr::OnAdapterDummyGameObject(Unit* caster, uint32 spell, uint8 index, GameObject* target)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnDummyGameObject(caster, spell, index, target);
}

void ScriptMgr::OnAdapterWeatherChanged(Weather* weather, uint32 state, float grade)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnWeatherChanged(weather, state, grade);
}

void ScriptMgr::OnAdapterCreatureDialog(Player* player, Creature* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnCreatureDialog(player, object);
}

void ScriptMgr::OnAdapterGameObjectDialog(Player* player, GameObject* object)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGameObjectDialog(player, object);
}

void ScriptMgr::OnAdapterEffectCalcAbsorb(Spell* spell, DamageInfo const& info, uint32& resist, int32& absorb)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnEffectCalcAbsorb(spell, info, resist, absorb);
}

void ScriptMgr::OnAdapterItemGossipSelected(Player* player, Item* item, uint32 sender, uint32 action, std::string const& code)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnItemGossipSelected(player, item, sender, action, code);
}

void ScriptMgr::OnAdapterPlayerGossipSelected(Player* player, uint32 menu, uint32 sender, uint32 action, std::string const& code)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnPlayerGossipSelected(player, menu, sender, action, code);
}

void ScriptMgr::OnAdapterGameEventStart(uint32 event)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGameEventStart(event);
}

void ScriptMgr::OnAdapterGameEventStop(uint32 event)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGameEventStop(event);
}

void ScriptMgr::OnAdapterGridLoad(Map* map)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGridLoad(map);
}

void ScriptMgr::OnAdapterGridUnload(Map* map)
{
    for (auto const& script : ScriptRegistry<GlobalScript>::ScriptPointerList)
        script.second->OnGridUnload(map);
}
