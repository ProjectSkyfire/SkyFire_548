-- Will of the Necropolis (81164): the client data gives the talent a 45 second internal cooldown (SpellAuraOptions), which
-- the core does not read, so the free Rune Tap (96171) could trigger on every hit below 30% health. The proc entry keeps
-- the spell's own proc flags and chance (zeros) and adds the cooldown in seconds.
DELETE FROM `spell_proc_event` WHERE `entry` = 81164;
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `SpellFamilyMask3`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
(81164, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45);
