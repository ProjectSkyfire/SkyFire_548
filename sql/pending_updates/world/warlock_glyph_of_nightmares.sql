-- Glyph of Nightmares: the warlock mounts give water walking while the glyph is known
DELETE FROM `spell_script_names` WHERE `spell_id` IN (5784, 23161, 148970, 148972) AND `ScriptName` = 'spell_warl_glyph_of_nightmares';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(5784, 'spell_warl_glyph_of_nightmares'),
(23161, 'spell_warl_glyph_of_nightmares'),
(148970, 'spell_warl_glyph_of_nightmares'),
(148972, 'spell_warl_glyph_of_nightmares');
