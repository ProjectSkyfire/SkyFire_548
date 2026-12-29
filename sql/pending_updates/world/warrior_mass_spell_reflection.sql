-- Mass Spell Reflection (114028) reflects for the whole party including the warrior. The WotLK
-- Improved Spell Reflection script removes the caster from the targets, so the warrior never got the aura.
DELETE FROM `spell_script_names` WHERE `spell_id` = 114028 AND `ScriptName` = 'spell_warr_improved_spell_reflection';

-- Mass Spell Reflection (114028): the reflect charge is only used by a proc event on reflected spells (procEx 2048), as on Spell Reflection (23920)
DELETE FROM `spell_proc_event` WHERE `entry` = 114028;
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `SpellFamilyMask3`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
(114028, 0, 0, 0, 0, 0, 0, 0, 2048, 0, 0, 0);
