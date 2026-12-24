-- Glyph of Paralysis: Paralysis removes the damage over time effects from the target.
DELETE FROM `spell_script_names` WHERE `spell_id` = 115078 AND `ScriptName` = 'spell_monk_glyph_of_paralysis';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(115078, 'spell_monk_glyph_of_paralysis');
