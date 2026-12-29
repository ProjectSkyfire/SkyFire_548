-- Glyph of Distracting Shot (123632): Distracting Shot makes the target attack the pet instead of the hunter
DELETE FROM `spell_script_names` WHERE `spell_id` = 20736 AND `ScriptName` = 'spell_hun_distracting_shot';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(20736, 'spell_hun_distracting_shot');
