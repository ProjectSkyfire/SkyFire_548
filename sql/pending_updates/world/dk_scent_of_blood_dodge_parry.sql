-- Scent of Blood 148211 is the half of the passive that procs on dodges and parries. Without an event row it
-- fired on every melee hit taken instead.
-- Based on Legends of Azeroth 5.4.8.
DELETE FROM `spell_proc_event` WHERE `entry` = 148211;
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `SpellFamilyMask3`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
(148211, 0, 0, 0, 0, 0, 0, 0, 48, 0, 0, 0);
