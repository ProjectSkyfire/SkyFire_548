-- Spirit Bond (109212): the dummy aura of the talent gives the pet the aura that heals the hunter and the pet
DELETE FROM `spell_pet_auras` WHERE `spell` = 109212;
INSERT INTO `spell_pet_auras` (`spell`, `effectId`, `pet`, `aura`) VALUES
(109212, 1, 0, 118694);
