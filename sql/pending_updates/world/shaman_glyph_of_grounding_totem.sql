-- Grounding Totem (89523): the reflect charge is only used by a proc event on reflected spells (procEx 2048), as on Spell Reflection (23920)
DELETE FROM `spell_proc_event` WHERE `entry` = 89523;
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `SpellFamilyMask3`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
(89523, 0, 0, 0, 0, 0, 0, 0, 2048, 0, 0, 0);
