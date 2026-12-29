-- Glyph of Barkskin (63057) has no effect of its own. Barkskin casts spell 63058 (25% less critical chance against
-- the druid) while the glyph is socketed.
DELETE FROM `spell_script_names` WHERE `spell_id` = 22812 AND `ScriptName` = 'spell_dru_glyph_of_barkskin';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(22812, 'spell_dru_glyph_of_barkskin');
