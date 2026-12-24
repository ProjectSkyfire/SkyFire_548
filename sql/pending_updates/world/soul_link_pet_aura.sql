-- Soul Link (108415) only has a dummy effect, so nothing applied its aura (108446), which splits damage with the demon
-- and shares the healing. Register it as a pet aura of the talent.
DELETE FROM `spell_pet_auras` WHERE `spell` = 108415;
INSERT INTO `spell_pet_auras` (`spell`, `effectId`, `pet`, `aura`) VALUES
(108415, 0, 0, 108446);
