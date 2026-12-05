/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "Creature.h"
#include "DatabaseEnv.h"
#include "ObjectMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include <cstdlib>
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
        explicit TestCreature(uint32 guid)
        {
            Object::_Create(guid, 1, HIGHGUID_UNIT);
            m_creatureInfo = &creatureTemplate;
            Relocate(0.0f, 0.0f, 0.0f);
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
    return EXIT_SUCCESS;
}
