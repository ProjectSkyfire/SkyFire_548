/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Creature.h"
#include "Corpse.h"
#include "DatabaseEnv.h"
#include "ObjectMgr.h"
#include "Group.h"
#include "GroupMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <limits>
#include <iostream>

uint32 realmID = 0;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32, std::string> realmNameStore;

namespace
{
    CreatureTemplate const creatureTemplate = {};
    class TestCreature : public Creature
    {
    public:
        void SetDeadForTargetTest(bool dead)
        {
            m_deathState = dead ? DeathState::CORPSE : DeathState::ALIVE;
        }
        void SetTapOwner(uint64 player, uint32 group = 0)
        {
            m_lootRecipient = player;
            m_lootRecipientGroup = group;
        }
        explicit TestCreature(uint32 guid)
        {
            Object::_Create(guid, 1, HIGHGUID_UNIT);
            m_creatureInfo = &creatureTemplate;
            Relocate(0.0f, 0.0f, 0.0f);
        }
    };
    class TestGroup : public Group
    {
    public:
        TestGroup()
        {
            m_guid = MAKE_NEW_GUID(777000, 0, HIGHGUID_GROUP);
        }
        void AddTapMember(uint64 guid)
        {
            MemberSlot member;
            member.guid = guid;
            m_memberSlots.push_back(member);
        }
    };
    class TestSummon : public TempSummon
    {
    public:
        TestSummon(uint32 guid, Unit* owner) : TempSummon(nullptr, owner, false)
        {
            Object::_Create(guid, 1, HIGHGUID_UNIT);
            m_creatureInfo = &creatureTemplate;
            Relocate(2.0f, 0.0f, 0.0f);
        }
    };
    class TestCorpse : public Corpse
    {
    public:
        TestCorpse(uint32 guid, CorpseType type) : Corpse(type)
        {
            Object::_Create(guid, 0, HIGHGUID_CORPSE);
            SetUInt64Value(CORPSE_FIELD_OWNER, 0);
        }
    };
    void Check(bool value, char const* message)
    {
        if (!value)
        {
            std::cerr << message << '\n';
            std::exit(EXIT_FAILURE);
        }
    }
}

int main()
{
    SpellEntry entry = {};
    entry.Id = 79528;
    SpellEffectEntry effect = {};
    effect.Effect = SPELL_EFFECT_APPLY_AURA;
    effect.EffectApplyAuraName = SPELL_AURA_MOD_INVISIBILITY;
    effect.EffectImplicitTargetA = TARGET_UNIT_CASTER_AND_SUMMONS;
    SpellEffectEntry const* effects[MAX_SPELL_EFFECTS] = {};
    effects[0] = &effect;
    SpellInfo spell(&entry, effects);
    SpellRangeEntry range = {};
    range.maxRangeFriend = range.maxRangeHostile = 30.0f;
    spell.RangeEntry = &range;
    // Avoid map visibility in this isolated ownership/range fixture. Actual
    // targeting still runs the normal spell eligibility and condition checks.
    spell.AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
    spell._InitializeExplicitTargetMask();

    TestCreature caster(1), otherCaster(2), ordinaryCreature(3);
    TestSummon ownSummon(4, &caster), otherSummon(5, &otherCaster), orphan(6, nullptr);
    Check(spell.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
        "A caster-and-summons spell must cast without a selected target");
    Check(!(spell.GetExplicitTargetMask() & TARGET_FLAG_UNIT_MASK),
        "Mode 120 must not fall back to an explicit unit requirement");

    Skyfire::WorldObjectSpellAreaTargetCheck check(30.0f, &caster, &caster, &caster,
        &spell, TARGET_CHECK_SUMMONED, nullptr);
    Check(check(&ownSummon), "The caster's nearby summon must be included");
    Check(!check(&otherSummon), "Another caster's summon must be excluded");
    Check(!check(&orphan), "An unowned summon must be excluded");
    Check(!check(&ordinaryCreature), "Nearby ordinary creatures must be excluded");
    Check(!check(&caster), "The area search must not add the separately included caster twice");
    ordinaryCreature.SetUInt64Value(UNIT_FIELD_SUMMONED_BY, caster.GetGUID());
    Check(!check(&ordinaryCreature), "An owner field alone must not make an ordinary creature a summon");
    ownSummon.Relocate(50.0f, 0.0f, 0.0f);
    Check(!check(&ownSummon), "The spell radius must exclude a distant owned summon");
    ownSummon.Relocate(2.0f, 0.0f, 0.0f);
    spell.AttributesEx3 |= SPELL_ATTR3_ONLY_TARGET_PLAYERS;
    Check(!check(&ownSummon), "Summon selection must preserve spell-specific target restrictions");
    // Mode 132 supplies a destination but still requires a selected ally.
    effect.Effect = SPELL_EFFECT_HEAL;
    effect.EffectApplyAuraName = 0;
    effect.EffectImplicitTargetA = TARGET_DEST_TARGET_ALLY;
    SpellInfo allyDestination(&entry, effects);
    allyDestination.RangeEntry = &range;
    allyDestination._InitializeExplicitTargetMask();
    Check(allyDestination.GetExplicitTargetMask() == TARGET_FLAG_UNIT_ALLY,
        "An ally destination must not require a client-supplied ground location");
    Check(allyDestination.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_FAILED_BAD_TARGETS,
        "An ally destination must reject a missing unit target");
    Check(allyDestination.CheckExplicitTarget(&caster, &caster) == SpellCastResult::SPELL_CAST_OK,
        "An ally destination must support self-targeted healing");
    SpellDestination ground(100.0f, -200.0f, 30.0f, 1.25f, 0);
    ground.RelocateGround(12.0f);
    Check(ground._position.GetPositionX() == 100.0f && ground._position.GetPositionY() == -200.0f &&
        ground._position.GetPositionZ() == 12.0f && ground._position.GetOrientation() == 1.25f,
        "Ground placement must change only height, without a radius or facing offset");
    ground.RelocateGround(-40.0f);
    Check(ground._position.GetPositionZ() == -40.0f, "Valid below-sea-level ground must be accepted");
    ground.RelocateGround(INVALID_HEIGHT);
    ground.RelocateGround(std::numeric_limits<float>::quiet_NaN());
    ground.RelocateGround(std::numeric_limits<float>::infinity());
    ground.RelocateGround(-std::numeric_limits<float>::infinity());
    Check(ground._position.GetPositionZ() == -40.0f, "Missing or non-finite ground must preserve the prior height");

    SpellDestination transported(10.0f, 20.0f, 30.0f, 1.25f, 0);
    transported._transportGUID = 42;
    transported._transportOffset.Relocate(3.0f, 4.0f, 5.0f, 0.5f);
    transported.RelocateGround(20.0f);
    Check(std::abs(transported._transportOffset.GetPositionZ() + 5.0f) < 0.001f &&
        transported._transportOffset.GetPositionX() == 3.0f && transported._transportOffset.GetPositionY() == 4.0f,
        "Ground placement must keep transport-relative height synchronized without horizontal drift");
    SpellCastTargets targets;
    targets.SetDst(transported);
    Check(targets.GetDst()->_transportGUID == 42 && targets.GetDst()->_position.GetPositionZ() == 20.0f &&
        targets.GetDst()->_transportOffset.GetPositionZ() == -5.0f && targets.GetDst()->_position.GetMapId() == 0,
        "Installing the ground destination must preserve transport identity, offsets, and map");
    effect.Effect = SPELL_EFFECT_RESURRECT;
    effect.EffectImplicitTargetA = TARGET_CORPSE_TARGET_ALLY;
    effect.EffectImplicitTargetB = 0;
    SpellInfo resurrection(&entry, effects);
    resurrection.RangeEntry = &range;
    resurrection.AttributesEx2 |= SPELL_ATTR2_CAN_TARGET_DEAD;
    resurrection._InitializeExplicitTargetMask();
    Check(resurrection.GetExplicitTargetMask() == TARGET_FLAG_CORPSE_ALLY,
        "Resurrection must retain a corpse GUID and must not auto-select a living caster");
    Check(resurrection.HasTargetType(TARGET_CORPSE_TARGET_ALLY), "Resurrection selector must be recognized");
    Check(resurrection.Effects[0].IsFarUnitTargetEffect() && !resurrection.Effects[0].GetMissingTargetMask(),
        "The corpse selector must provide its target while resurrection can reach an owner at a graveyard");
    Check(resurrection.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_FAILED_BAD_TARGETS,
        "Resurrection must reject a missing target");
    Check(resurrection.CheckExplicitTarget(&caster, &caster) == SpellCastResult::SPELL_FAILED_BAD_TARGETS,
        "Resurrection must reject living and non-player targets");
    TestCorpse bones(7, CorpseType::CORPSE_BONES), abandonedBody(8, CorpseType::CORPSE_RESURRECTABLE_PVE);
    Check(resurrection.CheckExplicitTarget(&caster, &bones) == SpellCastResult::SPELL_FAILED_BAD_TARGETS,
        "Bones must never be resurrectable");
    Check(resurrection.CheckExplicitTarget(&caster, &abandonedBody) == SpellCastResult::SPELL_FAILED_BAD_TARGETS,
        "A corpse without an online owner must never receive resurrection");
    effect.EffectImplicitTargetA = 0;
    effect.EffectImplicitTargetB = TARGET_CORPSE_TARGET_ALLY;
    SpellInfo secondaryResurrection(&entry, effects);
    secondaryResurrection.RangeEntry = &range;
    secondaryResurrection._InitializeExplicitTargetMask();
    Check(secondaryResurrection.HasTargetType(TARGET_CORPSE_TARGET_ALLY) &&
        secondaryResurrection.GetExplicitTargetMask() == TARGET_FLAG_CORPSE_ALLY && secondaryResurrection.IsAllowingDeadTarget(),
        "A corpse selector must work as a secondary target and allow dead targets without a DBC flag");
    effect.Effect = SPELL_EFFECT_DUMMY;
    effect.EffectImplicitTargetA = TARGET_UNIT_CASTER_AND_PASSENGERS;
    effect.EffectImplicitTargetB = 0;
    SpellInfo casterPassengers(&entry, effects);
    casterPassengers.RangeEntry = &range;
    casterPassengers._InitializeExplicitTargetMask();
    Check(casterPassengers.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
        "Caster and passengers must cast without a selected target");
    effect.Effect = SPELL_EFFECT_SUMMON;
    effect.EffectImplicitTargetA = TARGET_DEST_NEARBY_ENTRY_2;
    effect.EffectImplicitTargetB = 0;
    SpellInfo nearbyDestination(&entry, effects);
    nearbyDestination.RangeEntry = &range;
    nearbyDestination._InitializeExplicitTargetMask();
    Check(nearbyDestination.GetExplicitTargetMask() == TARGET_FLAG_NONE &&
        nearbyDestination.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
        "A mode 107 summon must not require a selected unit or client destination");
    effect.EffectImplicitTargetA = TARGET_DEST_NEARBY_ENTRY;
    effect.EffectImplicitTargetB = TARGET_DEST_NEARBY_ENTRY_2;
    SpellInfo secondaryNearbyDestination(&entry, effects);
    secondaryNearbyDestination.RangeEntry = &range;
    secondaryNearbyDestination._InitializeExplicitTargetMask();
    Check(secondaryNearbyDestination.GetExplicitTargetMask() == TARGET_FLAG_NONE,
        "Mode 107 must also work as a secondary destination selector");
    effect.Effect = SPELL_EFFECT_ENERGIZE;
    effect.EffectImplicitTargetA = TARGET_UNIT_AREA_THREAT_LIST;
    effect.EffectImplicitTargetB = 0;
    SpellInfo threatSpell(&entry, effects);
    threatSpell.RangeEntry = &range;
    threatSpell._InitializeExplicitTargetMask();
    Check(threatSpell.GetExplicitTargetMask() == TARGET_FLAG_NONE &&
        threatSpell.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
        "A zero-radius threat-list spell must not fall back to a selected unit");
    std::list<WorldObject*> threatTargets;
    Spell::CollectThreatListTargets(&caster, threatTargets);
    Check(threatTargets.empty(), "An empty threat list must not include the caster or nearby units");
    ordinaryCreature.SetUInt64Value(UNIT_FIELD_SUMMONED_BY, 0);
    ThreatManager& threat = caster.getThreatManager();
    threat.doAddThreat(&ordinaryCreature, 0.0f);
    threat.doAddThreat(&otherCaster, 10.0f);
    ordinaryCreature.Relocate(1000.0f, 0.0f, 0.0f);
    HostileReference* offline = threat.getOnlineContainer().getReferenceByTarget(&otherCaster);
    Check(offline != nullptr, "The threat fixture must contain the second victim");
    offline->setOnlineOfflineState(false);
    Spell::CollectThreatListTargets(&caster, threatTargets);
    Check(threatTargets.size() == 2 &&
        std::find(threatTargets.begin(), threatTargets.end(), &ordinaryCreature) != threatTargets.end() &&
        std::find(threatTargets.begin(), threatTargets.end(), &otherCaster) != threatTargets.end(),
        "Threat selection must include distant zero-threat and temporarily offline victims only");
    offline->invalidate();
    threatTargets.clear();
    Spell::CollectThreatListTargets(&caster, threatTargets);
    Check(threatTargets.size() == 1 && threatTargets.front() == &ordinaryCreature,
        "An invalidated threat reference must not add a null target");
    threat.clearReferences();
    threatTargets.clear();
    Spell::CollectThreatListTargets(&caster, threatTargets);
    Check(threatTargets.empty(), "Clearing threat must remove every selected victim");
    for (Targets mode : { TARGET_UNIT_AREA_TAP_LIST, TARGET_UNIT_TARGET_TAP_LIST })
    {
        effect.Effect = SPELL_EFFECT_KILL_CREDIT2;
        effect.EffectImplicitTargetA = mode;
        effect.EffectImplicitTargetB = 0;
        SpellInfo tapSpell(&entry, effects);
        tapSpell.RangeEntry = &range;
        tapSpell._InitializeExplicitTargetMask();
        Check(tapSpell.GetExplicitTargetMask() == TARGET_FLAG_NONE &&
            tapSpell.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
            "Both tap-list selectors must cast without a selected target, including zero-radius spells");
    }
    std::list<WorldObject*> tapTargets;
    Spell::CollectTapListTargets(&caster, tapTargets);
    Check(tapTargets.empty() && caster.GetTapList().empty(),
        "An untapped creature must not target itself, bystanders, or threat-list units");
    uint64 ownerGuid = MAKE_NEW_GUID(100, 0, HIGHGUID_PLAYER);
    uint64 memberGuid = MAKE_NEW_GUID(101, 0, HIGHGUID_PLAYER);
    caster.SetTapOwner(ownerGuid);
    Check(caster.GetTapList() == std::set<uint64>{ ownerGuid },
        "A solo tap must contain only its original owner, without needing an online player");
    TestGroup tapGroup;
    tapGroup.AddTapMember(ownerGuid);
    tapGroup.AddTapMember(memberGuid);
    tapGroup.AddTapMember(memberGuid);
    sGroupMgr->AddGroup(&tapGroup);
    caster.SetTapOwner(ownerGuid, tapGroup.GetLowGUID());
    Check(caster.GetTapList() == std::set<uint64>({ ownerGuid, memberGuid }),
        "The bound loot group must share the tap without duplicating its owner or members");
    caster.SetTapOwner(0, tapGroup.GetLowGUID());
    Check(caster.GetTapList() == std::set<uint64>({ ownerGuid, memberGuid }),
        "The bound loot group must resolve independently of an individual owner");
    sGroupMgr->RemoveGroup(&tapGroup);
    caster.SetTapOwner(ownerGuid, tapGroup.GetLowGUID());
    Check(caster.GetTapList() == std::set<uint64>{ ownerGuid },
        "A disbanded loot group must not create stale group recipients");
    caster.SetLootRecipient(nullptr);
    Check(caster.GetTapList().empty(), "Resetting loot ownership must clear tap recipients");
    effect.Effect = SPELL_EFFECT_TRIGGER_MISSILE;
    effect.EffectImplicitTargetA = TARGET_DEST_SUMMONER;
    effect.EffectImplicitTargetB = 0;
    SpellInfo summonerDestination(&entry, effects);
    summonerDestination.RangeEntry = &range;
    summonerDestination._InitializeExplicitTargetMask();
    Check(summonerDestination.GetExplicitTargetMask() == TARGET_FLAG_NONE &&
        summonerDestination.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
        "A summoner-destination missile must not require a selected unit or client destination");
    effect.Effect = SPELL_EFFECT_LEAP;
    effect.EffectImplicitTargetA = TARGET_UNIT_CASTER;
    effect.EffectImplicitTargetB = TARGET_DEST_SUMMONER;
    SpellInfo summonerBlink(&entry, effects);
    summonerBlink.RangeEntry = &range;
    summonerBlink._InitializeExplicitTargetMask();
    Check(summonerBlink.GetExplicitTargetMask() == TARGET_FLAG_NONE &&
        summonerBlink.CheckExplicitTarget(&caster, nullptr) == SpellCastResult::SPELL_CAST_OK,
        "A summoner destination used as target B must not require an explicit target for the caster's movement");
    effect.Effect = SPELL_EFFECT_DUMMY;
    effect.EffectImplicitTargetA = TARGET_UNIT_RECT_CASTER;
    effect.EffectImplicitTargetB = 0;
    SpellInfo lineSpell(&entry, effects);
    lineSpell.RangeEntry = &range;
    lineSpell.AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
    caster.Relocate(0.0f, 0.0f, 0.0f, 0.0f);
    ordinaryCreature.Relocate(10.0f, 0.0f, 0.0f);
    Skyfire::WorldObjectSpellLineTargetCheck forwardLine(nullptr, 1.0f, 30.0f, &caster, &lineSpell, TARGET_CHECK_DEFAULT, nullptr);
    Check(forwardLine(&ordinaryCreature), "A forward line must include a unit on its centerline");
    ordinaryCreature.Relocate(-10.0f, 0.0f, 0.0f);
    Check(!forwardLine(&ordinaryCreature), "A forward line must reject units behind its source");
    ordinaryCreature.Relocate(10.0f, 10.0f, 0.0f);
    Check(!forwardLine(&ordinaryCreature), "A line must reject units beyond its half-width");
    Position north(0.0f, 20.0f, 0.0f, 0.0f);
    Skyfire::WorldObjectSpellLineTargetCheck northLine(&north, 1.0f, 20.0f, &caster, &lineSpell, TARGET_CHECK_DEFAULT, nullptr);
    ordinaryCreature.Relocate(0.0f, 10.0f, 0.0f);
    Check(northLine(&ordinaryCreature), "A destination line must aim toward the destination rather than caster facing");
    ordinaryCreature.Relocate(0.0f, 40.0f, 0.0f);
    Check(!northLine(&ordinaryCreature), "A destination line must reject units past its endpoint range");
    Position coneSource(caster);
    coneSource.SetOrientation(float(M_PI / 2));
    Skyfire::WorldObjectSpellConeTargetCheck northCone(float(M_PI / 6), 30.0f, &caster, &lineSpell, TARGET_CHECK_DEFAULT, nullptr, &coneSource);
    ordinaryCreature.Relocate(0.0f, 10.0f, 0.0f);
    Check(northCone(&ordinaryCreature), "A destination-facing cone must include a target along its aim");
    ordinaryCreature.Relocate(10.0f, 0.0f, 0.0f);
    Check(!northCone(&ordinaryCreature), "A narrow destination-facing cone must reject the caster's old facing");
    effect.Effect = SPELL_EFFECT_DUMMY;
    effect.EffectImplicitTargetA = TARGET_SRC_CASTER;
    effect.EffectImplicitTargetB = TARGET_CORPSE_SRC_AREA_ENEMY;
    SpellInfo corpseAreaSpell(&entry, effects);
    corpseAreaSpell.RangeEntry = &range;
    corpseAreaSpell.AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_INVISIBLE;
    corpseAreaSpell._InitializeExplicitTargetMask();
    Check(corpseAreaSpell.IsAllowingDeadTarget() && corpseAreaSpell.GetExplicitTargetMask() == TARGET_FLAG_NONE,
        "A corpse-area selector must allow dead units without a DBC flag or selected corpse");
    TestCreature deadBody(20), livingBody(21);
    deadBody.SetDeadForTargetTest(true);
    deadBody.Relocate(5.0f, 0.0f, 0.0f);
    livingBody.Relocate(5.0f, 0.0f, 0.0f);
    Skyfire::WorldObjectSpellAreaTargetCheck corpseAreaCheck(10.0f, &caster, &caster, &caster,
        &corpseAreaSpell, TARGET_CHECK_DEFAULT, nullptr, TARGET_OBJECT_TYPE_CORPSE);
    Check(corpseAreaCheck(&deadBody), "A corpse area must include a dead unit inside the source radius");
    Check(!corpseAreaCheck(&livingBody), "A corpse area must reject living units even when dead targets are allowed");
    deadBody.Relocate(50.0f, 0.0f, 0.0f);
    Check(!corpseAreaCheck(&deadBody), "A corpse area must exclude bodies outside the source radius");
    TestCorpse areaBones(22, CorpseType::CORPSE_BONES), ownerlessBody(23, CorpseType::CORPSE_RESURRECTABLE_PVP);
    Check(!corpseAreaCheck(&areaBones) && !corpseAreaCheck(&ownerlessBody),
        "Corpse areas must reject bones and bodies without an online owner");
    effect.EffectImplicitTargetB = 0;
    SpellInfo ordinaryAreaSpell(&entry, effects);
    ordinaryAreaSpell.RangeEntry = &range;
    ordinaryAreaSpell._InitializeExplicitTargetMask();
    Check(!ordinaryAreaSpell.IsAllowingDeadTarget(), "A normal spell must not inherit another spell's corpse eligibility");
    deadBody.SetDeadForTargetTest(false);
    return EXIT_SUCCESS;
}
