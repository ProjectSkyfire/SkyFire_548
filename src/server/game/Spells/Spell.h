/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SF_SPELL_H
#define SF_SPELL_H

#include "ByteBuffer.h"
#include "GridDefines.h"
#include "ObjectMgr.h"
#include "PathGenerator.h"
#include "SharedDefines.h"
#include "SpellInfo.h"
#include <list>
#include <map>
#include <set>

class Unit;
class Player;
class Corpse;
class GameObject;
class DynamicObject;
class WorldObject;
class Aura;
class AuraEffect;
class SpellScript;
class ByteBuffer;

#define SPELL_CHANNEL_UPDATE_INTERVAL (1 * IN_MILLISECONDS)

enum SpellCastFlags
{
    CAST_FLAG_NONE = 0x00000000,
    CAST_FLAG_PENDING = 0x00000001,              // aoe combat log?
    CAST_FLAG_HAS_TRAJECTORY = 0x00000002,
    CAST_FLAG_UNKNOWN_3 = 0x00000004,
    CAST_FLAG_UNKNOWN_4 = 0x00000008,              // ignore AOE visual
    CAST_FLAG_UNKNOWN_5 = 0x00000010,
    CAST_FLAG_PROJECTILE = 0x00000020,
    CAST_FLAG_UNKNOWN_7 = 0x00000040,
    CAST_FLAG_UNKNOWN_8 = 0x00000080,
    CAST_FLAG_UNKNOWN_9 = 0x00000100,
    CAST_FLAG_UNKNOWN_10 = 0x00000200,
    CAST_FLAG_UNKNOWN_11 = 0x00000400,
    CAST_FLAG_POWER_LEFT_SELF = 0x00000800,
    CAST_FLAG_UNKNOWN_13 = 0x00001000,
    CAST_FLAG_UNKNOWN_14 = 0x00002000,
    CAST_FLAG_UNKNOWN_15 = 0x00004000,
    CAST_FLAG_UNKNOWN_16 = 0x00008000,
    CAST_FLAG_UNKNOWN_17 = 0x00010000,
    CAST_FLAG_ADJUST_MISSILE = 0x00020000,
    CAST_FLAG_UNKNOWN_19 = 0x00040000,
    CAST_FLAG_VISUAL_CHAIN = 0x00080000,
    CAST_FLAG_UNKNOWN_21 = 0x00100000,
    CAST_FLAG_RUNE_LIST = 0x00200000,
    CAST_FLAG_UNKNOWN_23 = 0x00400000,
    CAST_FLAG_UNKNOWN_24 = 0x00800000,
    CAST_FLAG_UNKNOWN_25 = 0x01000000,
    CAST_FLAG_UNKNOWN_26 = 0x02000000,
    CAST_FLAG_IMMUNITY = 0x04000000,
    CAST_FLAG_UNKNOWN_28 = 0x08000000,
    CAST_FLAG_UNKNOWN_29 = 0x10000000,
    CAST_FLAG_UNKNOWN_30 = 0x20000000,
    CAST_FLAG_HEAL_PREDICTION = 0x40000000,
    CAST_FLAG_NO_COOLDOWN = 0x80000000             // client must not start RecoveryTime CD (charge spells)
};

enum SpellRangeFlag
{
    SPELL_RANGE_DEFAULT = 0,
    SPELL_RANGE_MELEE = 1,     //melee
    SPELL_RANGE_RANGED = 2      //hunter range and ranged weapon
};

struct SpellDestination
{
    SpellDestination();
    SpellDestination(float x, float y, float z, float orientation = 0.0f, uint32 mapId = MAPID_INVALID);
    SpellDestination(Position const& pos);
    SpellDestination(WorldObject const& wObj);

    void Relocate(Position const& pos);
    void RelocateGround(float height);

    WorldLocation _position;
    uint64 _transportGUID;
    WorldLocation _transportOffset;
};

struct SpellLogEnergizeHelper
{
    uint32 Value;
    float Multiplier;
    uint32 PowerType;
    ObjectGuid Guid;
};

struct SpellLogExtraAttacksHelper
{
    uint32 Count;
    ObjectGuid Guid;
};

struct SpellLogHelper
{
    std::list<ObjectGuid> Targets;
    std::list<SpellLogEnergizeHelper> Energizes;
    std::list<SpellLogExtraAttacksHelper> ExtraAttacks;
    std::list<uint32> PetFeed;
    std::list<uint32> CreatedItems;

    void AddTarget(ObjectGuid guid)
    {
        Targets.push_back(guid);
    }

    void AddCreatedItem(uint32 id)
    {
        CreatedItems.push_back(id);
    }

    void AddPetFeed(uint32 entry)
    {
        PetFeed.push_back(entry);
    }

    void AddEnergize(ObjectGuid guid, float multiplier, uint32 value, uint32 powerType)
    {
        SpellLogEnergizeHelper helper;
        helper.Value = value;
        helper.Multiplier = multiplier;
        helper.PowerType = powerType;
        helper.Guid = guid;

        Energizes.push_back(helper);
    }

    void AddExtraAttacks(ObjectGuid guid, uint32 count)
    {
        SpellLogExtraAttacksHelper helper;
        helper.Count = count;
        helper.Guid = guid;

        ExtraAttacks.push_back(helper);
    }
};

class SpellCastTargets
{
public:
    SpellCastTargets();
    SpellCastTargets(Unit* caster, uint32 targetMask, uint64 targetGuid, uint64 itemTargetGuid, uint64 srcTransportGuid, uint64 destTransportGuid, Position srcPos, Position destPos, float elevation, float missileSpeed, std::string targetString);
    ~SpellCastTargets();

    void Read(ByteBuffer& data, Unit* caster);
    void Write(ByteBuffer& data);

    void Initialize(uint32 flags, uint64 target, uint64 itemTarget, uint64 dest, WorldLocation destPos, uint64 src, WorldLocation srcPos)
    {
        m_targetMask = flags;
        m_objectTargetGUID = target;
        m_itemTargetGUID = itemTarget;

        // dest
        m_dst._transportGUID = dest;
        m_dst._position = destPos;
        if (dest)
            m_dst._transportOffset = destPos;

        // src
        m_src._transportGUID = src;
        m_src._position = srcPos;
        if (src)
            m_src._transportOffset = srcPos;
    }

    uint32 GetTargetMask() const { return m_targetMask; }
    void SetTargetMask(uint32 newMask) { m_targetMask = newMask; }

    void SetTargetFlag(SpellCastTargetFlags flag) { m_targetMask |= flag; }

    uint64 GetUnitTargetGUID() const;
    Unit* GetUnitTarget() const;
    void SetUnitTarget(Unit* target);

    uint64 GetGOTargetGUID() const;
    GameObject* GetGOTarget() const;
    void SetGOTarget(GameObject* target);

    uint64 GetCorpseTargetGUID() const;
    Corpse* GetCorpseTarget() const;

    WorldObject* GetObjectTarget() const;
    uint64 GetObjectTargetGUID() const;
    void RemoveObjectTarget();

    uint64 GetItemTargetGUID() const { return m_itemTargetGUID; }
    Item* GetItemTarget() const { return m_itemTarget; }
    uint32 GetItemTargetEntry() const { return m_itemTargetEntry; }
    void SetItemTarget(Item* item);
    void SetTradeItemTarget(Player* caster);
    void UpdateTradeSlotItem();

    SpellDestination const* GetSrc() const;
    Position const* GetSrcPos() const;
    void SetSrc(float x, float y, float z);
    void SetSrc(Position const& pos);
    void SetSrc(WorldObject const& wObj);
    void ModSrc(Position const& pos);
    void RemoveSrc();

    SpellDestination const* GetDst() const;
    WorldLocation const* GetDstPos() const;
    void SetDst(float x, float y, float z, float orientation, uint32 mapId = MAPID_INVALID);
    void SetDst(Position const& pos);
    void SetDst(WorldObject const& wObj);
    void SetDst(SpellCastTargets const& spellTargets);
    void SetDst(SpellDestination const& spellDest);
    void ModDst(Position const& pos);
    void RemoveDst();

    bool HasSrc() const { return GetTargetMask() & TARGET_FLAG_SOURCE_LOCATION; }
    bool HasDst() const { return GetTargetMask() & TARGET_FLAG_DEST_LOCATION; }
    bool HasTraj() const { return m_speed != 0; }

    float GetElevation() const { return m_elevation; }
    void SetElevation(float elevation) { m_elevation = elevation; }
    float GetSpeed() const { return m_speed; }
    void SetSpeed(float speed) { m_speed = speed; }

    float GetDist2d() const { return m_src._position.GetExactDist2d(&m_dst._position); }
    float GetSpeedXY() const { return m_speed * std::cos(m_elevation); }
    float GetSpeedZ() const { return m_speed * std::sin(m_elevation); }

    void Update(Unit* caster);
    void OutDebug() const;

    std::string const& GetTargetString() { return m_strTarget; }

private:
    uint32 m_targetMask;

    // objects (can be used at spell creating and after Update at casting)
    WorldObject* m_objectTarget;
    Item* m_itemTarget;

    // object GUID/etc, can be used always
    uint64 m_objectTargetGUID;
    uint64 m_itemTargetGUID;
    uint32 m_itemTargetEntry;

    SpellDestination m_src;
    SpellDestination m_dst;

    float m_elevation, m_speed;
    std::string m_strTarget;
};

struct SpellValue
{
    explicit  SpellValue(SpellInfo const* proto);
    int32     EffectBasePoints[MAX_SPELL_EFFECTS];
    uint32    MaxAffectedTargets;
    float     RadiusMod;
    uint8     AuraStackAmount;
};

enum SpellState
{
    SPELL_STATE_NULL = 0,
    SPELL_STATE_PREPARING = 1,
    SPELL_STATE_CASTING = 2,
    SPELL_STATE_FINISHED = 3,
    SPELL_STATE_IDLE = 4,
    SPELL_STATE_DELAYED = 5
};

enum SpellEffectHandleMode
{
    SPELL_EFFECT_HANDLE_LAUNCH,
    SPELL_EFFECT_HANDLE_LAUNCH_TARGET,
    SPELL_EFFECT_HANDLE_HIT,
    SPELL_EFFECT_HANDLE_HIT_TARGET
};

struct SpellResearchData
{
    uint32 keystoneItemId;
    uint32 keystoneCount;
    uint32 fragmentCurrencyId;
    uint32 fragmentCount;
};

class Spell
{
    friend void Unit::SetCurrentCastedSpell(Spell* pSpell);
    friend class SpellScript;
public:
    void EffectNULL(SpellEffIndex effIndex);
    void EffectUnused(SpellEffIndex effIndex);
    void EffectDistract(SpellEffIndex effIndex);
    void EffectPull(SpellEffIndex effIndex);
    void EffectSchoolDMG(SpellEffIndex effIndex);
    void EffectEnvironmentalDMG(SpellEffIndex effIndex);
    void EffectInstaKill(SpellEffIndex effIndex);
    void EffectDummy(SpellEffIndex effIndex);
    void EffectTeleportUnits(SpellEffIndex effIndex);
    void EffectApplyAura(SpellEffIndex effIndex);
    void EffectSendEvent(SpellEffIndex effIndex);
    void EffectPowerBurn(SpellEffIndex effIndex);
    void EffectPowerDrain(SpellEffIndex effIndex);
    void EffectHeal(SpellEffIndex effIndex);
    void EffectBind(SpellEffIndex effIndex);
    void EffectHealthLeech(SpellEffIndex effIndex);
    void EffectQuestComplete(SpellEffIndex effIndex);
    void EffectCreateItem(SpellEffIndex effIndex);
    void EffectCreateItem2(SpellEffIndex effIndex);
    void EffectCreateRandomItem(SpellEffIndex effIndex);
    void EffectPersistentAA(SpellEffIndex effIndex);
    void EffectEnergize(SpellEffIndex effIndex);
    void EffectOpenLock(SpellEffIndex effIndex);
    void EffectSummonChangeItem(SpellEffIndex effIndex);
    void EffectProficiency(SpellEffIndex effIndex);
    void EffectApplyAreaAura(SpellEffIndex effIndex);
    void EffectSummonType(SpellEffIndex effIndex);
    void EffectLearnSpell(SpellEffIndex effIndex);
    void EffectDispel(SpellEffIndex effIndex);
    void EffectDualWield(SpellEffIndex effIndex);
    void EffectPickPocket(SpellEffIndex effIndex);
    void EffectAddFarsight(SpellEffIndex effIndex);
    void EffectUntrainTalents(SpellEffIndex effIndex);
    void EffectHealMechanical(SpellEffIndex effIndex);
    void EffectJump(SpellEffIndex effIndex);
    void EffectJumpDest(SpellEffIndex effIndex);
    void EffectLeapBack(SpellEffIndex effIndex);
    void EffectQuestClear(SpellEffIndex effIndex);
    void EffectTeleUnitsFaceCaster(SpellEffIndex effIndex);
    void EffectLearnSkill(SpellEffIndex effIndex);
    void EffectPlayMovie(SpellEffIndex effIndex);
    void EffectTradeSkill(SpellEffIndex effIndex);
    void EffectEnchantItemPerm(SpellEffIndex effIndex);
    void EffectEnchantItemTmp(SpellEffIndex effIndex);
    void EffectTameCreature(SpellEffIndex effIndex);
    void EffectSummonPet(SpellEffIndex effIndex);
    void EffectLearnPetSpell(SpellEffIndex effIndex);
    void EffectWeaponDmg(SpellEffIndex effIndex);
    void EffectForceCast(SpellEffIndex effIndex);
    void EffectTriggerSpell(SpellEffIndex effIndex);
    void EffectTriggerMissileSpell(SpellEffIndex effIndex);
    void EffectThreat(SpellEffIndex effIndex);
    void EffectHealMaxHealth(SpellEffIndex effIndex);
    void EffectInterruptCast(SpellEffIndex effIndex);
    void EffectSummonObjectWild(SpellEffIndex effIndex);
    void EffectScriptEffect(SpellEffIndex effIndex);
    void EffectSanctuary(SpellEffIndex effIndex);
    void EffectAddComboPoints(SpellEffIndex effIndex);
    void EffectDuel(SpellEffIndex effIndex);
    void EffectStuck(SpellEffIndex effIndex);
    void EffectSummonPlayer(SpellEffIndex effIndex);
    void EffectActivateObject(SpellEffIndex effIndex);
    void EffectApplyGlyph(SpellEffIndex effIndex);
    void EffectEnchantHeldItem(SpellEffIndex effIndex);
    void EffectSummonObject(SpellEffIndex effIndex);
    void EffectResurrect(SpellEffIndex effIndex);
    void EffectDodge(SpellEffIndex effIndex);
    void EffectParry(SpellEffIndex effIndex);
    void EffectBlock(SpellEffIndex effIndex);
    void EffectLeap(SpellEffIndex effIndex);
    void EffectTransmitted(SpellEffIndex effIndex);
    void EffectDisEnchant(SpellEffIndex effIndex);
    void EffectInebriate(SpellEffIndex effIndex);
    void EffectFeedPet(SpellEffIndex effIndex);
    void EffectDismissPet(SpellEffIndex effIndex);
    void EffectReputation(SpellEffIndex effIndex);
    void EffectForceDeselect(SpellEffIndex effIndex);
    void EffectSelfResurrect(SpellEffIndex effIndex);
    void EffectSkinning(SpellEffIndex effIndex);
    void EffectCharge(SpellEffIndex effIndex);
    void EffectChargeDest(SpellEffIndex effIndex);
    void EffectProspecting(SpellEffIndex effIndex);
    void EffectMilling(SpellEffIndex effIndex);
    void EffectRenamePet(SpellEffIndex effIndex);
    void EffectSendTaxi(SpellEffIndex effIndex);
    void EffectKnockBack(SpellEffIndex effIndex);
    void EffectPullTowards(SpellEffIndex effIndex);
    void EffectDispelMechanic(SpellEffIndex effIndex);
    void EffectSummonDeadPet(SpellEffIndex effIndex);
    void EffectDestroyAllTotems(SpellEffIndex effIndex);
    void EffectDurabilityDamage(SpellEffIndex effIndex);
    void EffectSkill(SpellEffIndex effIndex);
    void EffectTaunt(SpellEffIndex effIndex);
    void EffectDurabilityDamagePCT(SpellEffIndex effIndex);
    void EffectModifyThreatPercent(SpellEffIndex effIndex);
    void EffectResurrectNew(SpellEffIndex effIndex);
    void EffectAddExtraAttacks(SpellEffIndex effIndex);
    void EffectSpiritHeal(SpellEffIndex effIndex);
    void EffectSkinPlayerCorpse(SpellEffIndex effIndex);
    void EffectStealBeneficialBuff(SpellEffIndex effIndex);
    void EffectUnlearnSpecialization(SpellEffIndex effIndex);
    void EffectHealPct(SpellEffIndex effIndex);
    void EffectEnergizePct(SpellEffIndex effIndex);
    void EffectTriggerRitualOfSummoning(SpellEffIndex effIndex);
    void EffectSummonRaFFriend(SpellEffIndex effIndex);
    void EffectUnlockGuildVaultTab(SpellEffIndex effIndex);
    void EffectKillCreditPersonal(SpellEffIndex effIndex);
    void EffectKillCredit(SpellEffIndex effIndex);
    void EffectQuestFail(SpellEffIndex effIndex);
    void EffectQuestStart(SpellEffIndex effIndex);
    void EffectRedirectThreat(SpellEffIndex effIndex);
    void EffectGameObjectDamage(SpellEffIndex effIndex);
    void EffectGameObjectRepair(SpellEffIndex effIndex);
    void EffectGameObjectSetDestructionState(SpellEffIndex effIndex);
    void EffectActivateRune(SpellEffIndex effIndex);
    void EffectCreateTamedPet(SpellEffIndex effIndex);
    void EffectDiscoverTaxi(SpellEffIndex effIndex);
    void EffectTitanGrip(SpellEffIndex effIndex);
    void EffectEnchantItemPrismatic(SpellEffIndex effIndex);
    void EffectPlayMusic(SpellEffIndex effIndex);
    void EffectSpecCount(SpellEffIndex effIndex);
    void EffectActivateSpec(SpellEffIndex effIndex);
    void EffectPlaySound(SpellEffIndex effIndex);
    void EffectRemoveAura(SpellEffIndex effIndex);
    void EffectDamageFromMaxHealthPCT(SpellEffIndex effIndex);
    void EffectCastButtons(SpellEffIndex effIndex);
    void EffectRechargeManaGem(SpellEffIndex effIndex);
    void EffectGiveCurrency(SpellEffIndex effIndex);
    void EffectDestroyItem(SpellEffIndex effIndex);
    void EffectResurrectWithAura(SpellEffIndex effIndex);
    void EffectCreateAreaTrigger(SpellEffIndex effIndex);
    void EffectRemoveTalent(SpellEffIndex effIndex);
    void EffectHealBattlePetPct(SpellEffIndex effIndex);
    void EffectBattlePetsUnlock(SpellEffIndex effIndex);

    typedef std::set<Aura*> UsedSpellMods;

    Spell(Unit* caster, SpellInfo const* info, TriggerCastFlags triggerFlags, uint64 originalCasterGUID = 0, bool skipCheck = false);
    ~Spell();

    void InitExplicitTargets(SpellCastTargets const& targets);
    void SelectExplicitTargets();

    void SelectSpellTargets();
    void SelectEffectImplicitTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType, uint32& processedEffectMask);
    void SelectImplicitChannelTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    void SelectImplicitNearbyTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType, uint32 effMask);
    void SelectImplicitLineTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType, uint32 effMask);
    void SelectImplicitConeTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType, uint32 effMask);
    void SelectImplicitAreaTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType, uint32 effMask);
    void SelectImplicitCasterDestTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    void SelectImplicitTargetDestTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    void SelectImplicitDestDestTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    void SelectImplicitCasterObjectTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    void SelectImplicitTargetObjectTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    void SelectImplicitChainTargets(SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType, WorldObject* target, uint32 effMask);
    void SelectImplicitTrajTargets();

    void SelectEffectTypeImplicitTargets(uint8 effIndex);

    uint32 GetSearcherTypeMask(SpellTargetObjectTypes objType, ConditionList* condList) const;
    template<class SEARCHER> void SearchTargets(SEARCHER& searcher, uint32 containerMask, Unit* referer, Position const* pos, float radius);

    // Snapshot both threat containers before scripts or effects can change them.
    static void CollectThreatListTargets(Unit* caster, std::list<WorldObject*>& targets);
    static void CollectTapListTargets(Unit* caster, std::list<WorldObject*>& targets);
    WorldObject* SearchNearbyTarget(float range, SpellTargetObjectTypes objectType, SpellTargetCheckTypes selectionType, ConditionList* condList = NULL);
    void SearchAreaTargets(std::list<WorldObject*>& targets, float range, Position const* position, Unit* referer, SpellTargetObjectTypes objectType, SpellTargetCheckTypes selectionType, ConditionList* condList);
    void SearchChainTargets(std::list<WorldObject*>& targets, uint32 chainTargets, WorldObject* target, SpellTargetObjectTypes objectType, SpellTargetCheckTypes selectType, ConditionList* condList, bool isChainHeal);

    GameObject* SearchSpellFocus();

    void prepare(SpellCastTargets const* targets, AuraEffect const* triggeredByAura = NULL);
    void cancel();
    void update(uint32 difftime);
    void cast(bool skipCheck = false);
    void finish(bool ok = true);
    void TakePower();

    void TakeRunePower(bool didHit);
    void TakeReagents();
    void TakeCastItem();

    SpellCastResult CheckCast(bool strict);
    SpellCastResult CheckPetCast(Unit* target);

    // handlers
    void handle_immediate();
    uint64 handle_delayed(uint64 t_offset);
    // handler helpers
    void _handle_immediate_phase();
    void _handle_finish_phase();

    SpellCastResult CheckItems();
    SpellCastResult CheckRange(bool strict);
    SpellCastResult CheckPower();
    SpellCastResult CheckRuneCost(uint32 runeCostID);
    SpellCastResult CheckCasterAuras() const;
    SpellCastResult CheckArenaAndRatedBattlegroundCastRules();

    int32 CalculateDamage(uint8 i, Unit const* target) const { return m_caster->CalculateSpellDamage(target, m_spellInfo, i, &m_spellValue->EffectBasePoints[i]); }

    bool HaveTargetsForEffect(uint8 effect) const;
    void Delayed();
    void DelayedChannel();
    uint32 getState() const { return m_spellState; }
    void setState(uint32 state) { m_spellState = state; }

    void DoCreateItem(uint32 i, uint32 itemtype);

    bool CheckEffectTarget(Unit const* target, uint32 eff) const;
    bool CanAutoCast(Unit* target);
    void CheckSrc() { if (!m_targets.HasSrc()) m_targets.SetSrc(*m_caster); }
    void CheckDst() { if (!m_targets.HasDst()) m_targets.SetDst(*m_caster); }

    static void SendCastResult(Player* caster, SpellInfo const* spellInfo, uint8 cast_count, SpellCastResult result, SpellCustomErrors customError = SPELL_CUSTOM_ERROR_NONE, Opcodes opcode = SMSG_CAST_FAILED);
    void SendCastResult(SpellCastResult result);
    void SendPetCastResult(SpellCastResult result);
    void SendSpellStart();
    void SendSpellGo();
    void SendSpellCooldown();
    void SendLogExecute();
    void ExecuteLogEffectTakeTargetPower(uint8 effIndex, Unit* target, uint32 powerType, uint32 powerTaken, float gainMultiplier);
    void ExecuteLogEffectExtraAttacks(uint8 effIndex, Unit* victim, uint32 attCount);
    void ExecuteLogEffectInterruptCast(uint8 effIndex, Unit* victim, uint32 spellId);
    void ExecuteLogEffectDurabilityDamage(uint8 effIndex, Unit* victim, int32 itemId, int32 slot);
    void ExecuteLogEffectOpenLock(uint8 effIndex, Object* obj);
    void ExecuteLogEffectCreateItem(uint8 effIndex, uint32 entry);
    void ExecuteLogEffectDestroyItem(uint8 effIndex, uint32 entry);
    void ExecuteLogEffectSummonObject(uint8 effIndex, WorldObject* obj);
    void ExecuteLogEffectUnsummonObject(uint8 effIndex, WorldObject* obj);
    void ExecuteLogEffectResurrect(uint8 effIndex, Unit* target);
    void SendInterrupted(uint8 result);
    void SendChannelUpdate(uint32 time);
    void SendChannelStart(uint32 duration);
    void SendResurrectRequest(Player* target);

    void HandleEffects(Unit* pUnitTarget, Item* pItemTarget, GameObject* pGOTarget, uint32 i, SpellEffectHandleMode mode, Corpse* pCorpseTarget = nullptr);
    void HandleThreatSpells();

    SpellInfo const* const m_spellInfo;
    Item* m_CastItem;
    uint64 m_castItemGUID;
    uint8 m_cast_count;
    uint32 m_glyphIndex;
    SpellCastTargets m_targets;
    int8 m_comboPointGain;
    SpellCustomErrors m_customError;
    SpellResearchData const* m_researchData;

    UsedSpellMods m_appliedMods;

    int32 GetCastTime() const { return m_casttime; }
    bool IsAutoRepeat() const { return m_autoRepeat; }
    void SetAutoRepeat(bool rep) { m_autoRepeat = rep; }
    void ReSetTimer() { m_timer = m_casttime > 0 ? m_casttime : 0; }
    bool IsNextMeleeSwingSpell() const;
    bool IsTriggered() const { return _triggeredCastFlags & TRIGGERED_FULL_MASK; }
    bool IsIgnoringCooldowns() const { return (_triggeredCastFlags & TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD) != 0; }
    bool IsProcDisabled() const { return (_triggeredCastFlags & TRIGGERED_DISALLOW_PROC_EVENTS) != 0; }
    bool IsTriggeredByAura(SpellInfo const* info) const { return m_triggeredByAuraSpell == info; }
    uint8 GetRuneState() const { return m_runesState; }
    void SetRuneState(uint8 state) { m_runesState = state; }
    uint32 GetUnitTargetCountForEffect(uint8 index) const
    {
        if (index >= MAX_SPELL_EFFECTS) return 0;
        uint32 count = 0; for (auto const& target : m_UniqueTargetInfo) if (target.effectMask & (1u << index)) ++count;
        return count;
    }
    uint32 GetGameObjectTargetCountForEffect(uint8 index) const
    {
        if (index >= MAX_SPELL_EFFECTS) return 0;
        uint32 count = 0; for (auto const& target : m_UniqueGOTargetInfo) if (target.effectMask & (1u << index)) ++count;
        return count;
    }
    uint32 GetItemTargetCountForEffect(uint8 index) const
    {
        if (index >= MAX_SPELL_EFFECTS) return 0;
        uint32 count = 0; for (auto const& target : m_UniqueItemInfo) if (target.effectMask & (1u << index)) ++count;
        return count;
    }

    bool IsChannelActive() const { return m_caster->GetUInt32Value(UNIT_FIELD_CHANNEL_SPELL) != 0; }
    bool IsAutoActionResetSpell() const;

    bool IsDeletable() const { return !m_referencedFromCurrentSpell && !m_executedCurrently; }
    void SetReferencedFromCurrent(bool yes) { m_referencedFromCurrentSpell = yes; }
    bool IsInterruptable() const { return !m_executedCurrently; }
    void SetExecutedCurrently(bool yes) { m_executedCurrently = yes; }
    bool IsSuccessfulInterrupt() const { return m_successfulInterrupt; }
    uint64 GetDelayStart() const { return m_delayStart; }
    void SetDelayStart(uint64 m_time) { m_delayStart = m_time; }
    uint64 GetDelayMoment() const { return m_delayMoment; }

    bool IsNeedSendToClient() const;

    CurrentSpellTypes GetCurrentContainer() const;

    Unit* GetCaster() const { return m_caster; }
    Unit* GetOriginalCaster() const { return m_originalCaster; }
    SpellInfo const* GetSpellInfo() const { return m_spellInfo; }
    int32 GetPowerCost() const { return m_powerCost; }
    int32 GetPowerType() const { return m_powerType; }
    DiminishingLevels GetDiminishingLevel() const { return m_diminishLevel; }
    uint32 GetSpellGoTime() const { return m_spellGoTime; }
    static void ApplySmartHeal(Unit const* caster, std::list<WorldObject*>& targets, uint32 count, bool ignoreLos = false, Position const* losPos = nullptr);

    void UpdatePointers();                              // must be used at call Spell code after time delay (non triggered spell cast/update spell call/etc)

    void CleanupTargetList();

    void SetSpellValue(SpellValueMod mod, int32 value);
protected:
    bool HasGlobalCooldown() const;
    void TriggerGlobalCooldown();
    void CancelGlobalCooldown();

    void SendLoot(uint64 guid, LootType loottype);

    Unit* const m_caster;

    SpellValue* const m_spellValue;

    uint64 m_originalCasterGUID;                        // real source of cast (aura caster/etc), used for spell targets selection
    // e.g. damage around area spell trigered by victim aura and damage enemies of aura caster
    Unit* m_originalCaster;                             // cached pointer for m_originalCaster, updated at Spell::UpdatePointers()

    Spell** m_selfContainer;                            // pointer to our spell container (if applicable)

    //Spell data
    SpellSchoolMask m_spellSchoolMask;                  // Spell school (can be overwrite for some spells (wand shoot for example)
    WeaponAttackType m_attackType;                      // For weapon based attack
    int32 m_powerType;
    int32 m_periodicPowerTimer;
    int32 m_periodicPowerCost;
    int32 m_powerCost;                                  // Calculated spell cost initialized only in Spell::prepare
    int32 m_casttime;                                   // Calculated spell cast time initialized only in Spell::prepare
    uint32 m_spellGoTime = 0;
    bool m_canReflect;                                  // can reflect this spell?
    bool m_autoRepeat;
    bool m_darkSimulacrum = false;
    uint8 m_runesState;

    uint8 m_delayAtDamageCount;
    bool isDelayableNoMore()
    {
        if (m_delayAtDamageCount >= 2)
            return true;

        m_delayAtDamageCount++;
        return false;
    }

    // Delayed spells system
    uint64 m_delayStart;                                // time of spell delay start, filled by event handler, zero = just started
    uint64 m_delayMoment;                               // moment of next delay call, used internally
    bool m_immediateHandled;                            // were immediate actions handled? (used by delayed spells only)

    // These vars are used in both delayed spell system and modified immediate spell system
    bool m_referencedFromCurrentSpell;                  // mark as references to prevent deleted and access by dead pointers
    bool m_executedCurrently;                           // mark as executed to prevent deleted and access by dead pointers
    bool m_needComboPoints;
    uint8 m_applyMultiplierMask;
    float m_damageMultipliers[3];

    // Current targets, to be used in SpellEffects (MUST BE USED ONLY IN SPELL EFFECTS)
    Unit* unitTarget;
    Item* itemTarget;
    GameObject* gameObjTarget;
    Corpse* corpseTarget;
    WorldLocation* destTarget;
    int32 damage;
    int32 m_dispelCount = 0;
    bool m_successfulInterrupt = false;
    SpellEffectHandleMode effectHandleMode;
    // used in effects handlers
    Aura* m_spellAura;

    // this is set in Spell Hit, but used in Apply Aura handler
    DiminishingLevels m_diminishLevel;
    DiminishingGroup m_diminishGroup;

    // -------------------------------------------
    GameObject* focusObject;

    // Damage and healing in effects need just calculate
    int32 m_damage;           // Damge   in effects count here
    int32 m_healing;          // Healing in effects count here

    // ******************************************
    // Spell trigger system
    // ******************************************
    uint32 m_procAttacker;                // Attacker trigger flags
    uint32 m_procVictim;                  // Victim   trigger flags
    uint32 m_procEx;
    void   prepareDataForTriggerSystem(AuraEffect const* triggeredByAura);

    // *****************************************
    // Spell target subsystem
    // *****************************************
    // Targets store structures and data
    struct TargetInfo
    {
        uint64 targetGUID;
        uint64 timeDelay;
        SpellMissInfo missCondition : 8;
        SpellMissInfo reflectResult : 8;
        uint8  effectMask : 8;
        bool   processed : 1;
        bool   alive : 1;
        bool   crit : 1;
        bool   scaleAura : 1;
        int32  damage;
        int32  unmitigated;                                 // Damage of a dodged or parried attack
    };
    std::list<TargetInfo> m_UniqueTargetInfo;
    uint8 m_channelTargetEffectMask;                        // Mask req. alive targets

    // Gameobjects and corpses share non-unit hit packet and delay records.
    struct GOTargetInfo
    {
        uint64 targetGUID;
        uint64 timeDelay;
        uint8  effectMask : 8;
        bool   processed : 1;
    };
    std::list<GOTargetInfo> m_UniqueGOTargetInfo;

    struct ItemTargetInfo
    {
        Item* item;
        uint8 effectMask;
    };
    std::list<ItemTargetInfo> m_UniqueItemInfo;

    SpellDestination m_destTargets[MAX_SPELL_EFFECTS];

    void AddUnitTarget(Unit* target, uint32 effectMask, bool checkIfValid = true, bool implicit = true);
    void AddGOTarget(GameObject* target, uint32 effectMask);
    void AddCorpseTarget(Corpse* target, uint32 effectMask);
    void AddNonUnitTarget(WorldObject* target, uint32 effectMask);
    void AddItemTarget(Item* item, uint32 effectMask);
    void AddDestTarget(SpellDestination const& dest, uint32 effIndex);

    void DoAllEffectOnTarget(TargetInfo* target);
    SpellMissInfo DoSpellHitOnUnit(Unit* unit, uint32 effectMask, bool scaleAura);
    void DoTriggersOnSpellHit(Unit* unit, uint32 effMask);
    void DoAllEffectOnTarget(GOTargetInfo* target);
    void DoAllEffectOnTarget(ItemTargetInfo* target);
    bool UpdateChanneledTargetList();
    bool IsValidDeadOrAliveTarget(Unit const* target) const;
    void HandleLaunchPhase();
    void DoAllEffectOnLaunchTarget(TargetInfo& targetInfo, float* multiplier);

    void PrepareTargetProcessing();
    void FinishTargetProcessing();

    // spell execution log
    void CheckEffectExecuteData() const;

    // Scripting system
    void LoadScripts();
    void CallScriptOnSpellStartHandlers();
    void CallScriptBeforeCastHandlers();
    void CallScriptOnCastHandlers();
    void CallScriptAfterCastHandlers();
    SpellCastResult CallScriptCheckCastHandlers();
    SpellCastResult CallScriptCheckAutoCastHandlers();
    void PrepareScriptHitHandlers();
    bool CallScriptEffectHandlers(SpellEffIndex effIndex, SpellEffectHandleMode mode);
    void CallScriptBeforeHitHandlers();
    void CallScriptOnHitHandlers();
    void CallScriptAfterHitHandlers();
    void CallScriptObjectAreaTargetSelectHandlers(std::list<WorldObject*>& targets, SpellEffIndex effIndex);
    void CallScriptObjectTargetSelectHandlers(WorldObject*& target, SpellEffIndex effIndex);
    void CallScriptDestinationTargetSelectHandlers(SpellDestination& target, SpellEffIndex effIndex, SpellImplicitTargetInfo const& targetType);
    bool CheckScriptEffectImplicitTargets(uint32 effIndex, uint32 effIndexToCheck);
    std::list<SpellScript*> m_loadedScripts;

    struct HitTriggerSpell
    {
        SpellInfo const* triggeredSpell;
        SpellInfo const* triggeredByAura;
        // uint8 triggeredByEffIdx          This might be needed at a later stage - No need known for now
        int32 chance;
    };

    bool CanExecuteTriggersOnHit(uint32 effMask, SpellInfo const* triggeredByAura = NULL) const;
    void PrepareTriggersExecutedOnHit();
    typedef std::list<HitTriggerSpell> HitTriggerSpellList;
    HitTriggerSpellList m_hitTriggerSpells;

    // effect helpers
    void SummonGuardian(uint32 i, uint32 entry, SummonPropertiesEntry const* properties, uint32 numSummons);
    void CalculateJumpSpeeds(uint8 i, float dist, float& speedxy, float& speedz);

    SpellCastResult CanOpenLock(uint32 effIndex, uint32 lockid, SkillType& skillid, int32& reqSkillValue, int32& skillValue);
    // -------------------------------------------

    uint32 m_spellState;
    int32 m_timer;

    TriggerCastFlags _triggeredCastFlags;

    // if need this can be replaced by Aura copy
    // we can't store original aura link to prevent access to deleted auras
    // and in same time need aura data and after aura deleting.
    SpellInfo const* m_triggeredByAuraSpell;

    bool m_skipCheck;
    uint8 m_auraScaleMask;
    PathGenerator m_preGeneratedPath;

    typedef std::map<uint32, SpellLogHelper> LogHelperMap;
    LogHelperMap m_effectExecuteData;

#ifdef MAP_BASED_RAND_GEN
    int32 irand(int32 min, int32 max) { return int32(m_caster->GetMap()->mtRand.randInt(max - min)) + min; }
    uint32 urand(uint32 min, uint32 max) { return m_caster->GetMap()->mtRand.randInt(max - min) + min; }
    int32 rand32() { return m_caster->GetMap()->mtRand.randInt(); }
    double rand_norm() { return m_caster->GetMap()->mtRand.randExc(); }
    double rand_chance() { return m_caster->GetMap()->mtRand.randExc(100.0); }
#endif
private:
    Spell(Spell const& right) = delete;
    Spell& operator=(Spell const& right) = delete;
};

namespace Skyfire
{
    struct WorldObjectSpellTargetCheck
    {
        Unit* _caster;
        Unit* _referer;
        SpellInfo const* _spellInfo;
        SpellTargetCheckTypes _targetSelectionType;
        ConditionSourceInfo* _condSrcInfo;
        ConditionList* _condList;

        WorldObjectSpellTargetCheck(Unit* caster, Unit* referer, SpellInfo const* spellInfo,
            SpellTargetCheckTypes selectionType, ConditionList* condList);
        ~WorldObjectSpellTargetCheck();
        bool operator()(WorldObject* target);
    };

    struct WorldObjectSpellNearbyTargetCheck : public WorldObjectSpellTargetCheck
    {
        float _range;
        Position const* _position;
        WorldObjectSpellNearbyTargetCheck(float range, Unit* caster, SpellInfo const* spellInfo,
            SpellTargetCheckTypes selectionType, ConditionList* condList);
        bool operator()(WorldObject* target);
    };

    struct WorldObjectSpellAreaTargetCheck : public WorldObjectSpellTargetCheck
    {
        float _range;
        Position const* _position;
        SpellTargetObjectTypes _objectType;
        WorldObjectSpellAreaTargetCheck(float range, Position const* position, Unit* caster,
            Unit* referer, SpellInfo const* spellInfo, SpellTargetCheckTypes selectionType, ConditionList* condList,
            SpellTargetObjectTypes objectType = TARGET_OBJECT_TYPE_NONE);
        bool operator()(WorldObject* target);
    };

    struct WorldObjectSpellConeTargetCheck : public WorldObjectSpellAreaTargetCheck
    {
        Position _coneSource;
        float _coneAngle;
        WorldObjectSpellConeTargetCheck(float coneAngle, float range, Unit* caster,
            SpellInfo const* spellInfo, SpellTargetCheckTypes selectionType, ConditionList* condList, Position const* coneSource = nullptr);
        bool operator()(WorldObject* target);
    };

    struct WorldObjectSpellLineTargetCheck : public WorldObjectSpellAreaTargetCheck
    {
        Position _lineSource;
        float _halfWidth;
        WorldObjectSpellLineTargetCheck(Position const* destination, float halfWidth, float range, Unit* caster,
            SpellInfo const* spellInfo, SpellTargetCheckTypes selectionType, ConditionList* condList);
        bool operator()(WorldObject* target);
    };

    struct WorldObjectSpellTrajTargetCheck : public WorldObjectSpellAreaTargetCheck
    {
        WorldObjectSpellTrajTargetCheck(float range, Position const* position, Unit* caster, SpellInfo const* spellInfo);
        bool operator()(WorldObject* target);
    };
}

typedef void(Spell::* pEffect)(SpellEffIndex effIndex);

class SpellEvent : public BasicEvent
{
public:
    SpellEvent(Spell* spell);
    virtual ~SpellEvent();

    virtual bool Execute(uint64 e_time, uint32 p_time);
    virtual void Abort(uint64 e_time);
    virtual bool IsDeletable() const;
    Spell* GetSpell() const { return m_Spell; }
protected:
    Spell* m_Spell;
};

class MissileData
{
public:
    bool Initialized() { return m_spellId != 0; }

    void Initialize(Spell const* spell, float dist);

    void Update(uint32 currentTime, Unit* caster, AuraEffect const* eff);

    bool CheckTarget(WorldObject const* target, float dist);

private:
    uint32 m_spellId = 0;
    uint32 m_timer = 0;
    uint32 m_currentTime = 0;
    uint32 m_prevTime = 0;
    Position m_srcPos;
    Position m_destPos;
    Position m_currentPos;
    Position m_prevPos;
    float m_calculatedDist = 0.0f;
    float m_totalDist = 0.0f;
    float m_currentDist = 0.0f;
    float m_speed = 0.0f;
    bool m_reversed = false;
    bool m_done = false;
    std::set<uint64> m_affectedTargets;
};
#endif
