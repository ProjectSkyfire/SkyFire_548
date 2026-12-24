-- Glyph of Solace: Scatter Shot and Freezing Trap remove the damage over time effects from the target.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (3355, 19503) AND `ScriptName` = 'spell_hun_glyph_of_solace';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(3355, 'spell_hun_glyph_of_solace'),
(19503, 'spell_hun_glyph_of_solace');
