-- Divine Insight (Discipline 123266, Holy 123267) never lost its charge, so every Power Word: Shield
-- and Prayer of Mending in the 10 seconds was the free variant.
DELETE FROM `spell_proc_event` WHERE `entry` IN (123266, 123267);
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `SpellFamilyMask3`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
(123266, 0, 6, 1, 0, 0, 0, 0, 3, 0, 0, 0),
(123267, 0, 6, 0, 32, 0, 0, 1024, 3, 0, 0, 0);
