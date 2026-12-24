-- Disengage (781) has its own leap back in 5.4.8. The 3.x linked spell 56446 adds a second leap that
-- Spell::EffectLeapBack sends forward, so the two knockbacks cancel each other and the hunter hops forward.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 781 AND `spell_effect` = 56446;
