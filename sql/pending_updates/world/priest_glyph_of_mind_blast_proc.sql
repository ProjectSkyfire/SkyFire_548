-- Glyph of Mind Blast (87195) had no proc row, so any harmful spell rooted the target.
-- It should root only after a critical Mind Blast.
DELETE FROM `spell_proc_event` WHERE `entry` = 87195;
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `SpellFamilyMask3`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
(87195, 0, 6, 8192, 0, 0, 0, 0, 2, 0, 0, 0);
