-- Barrage hits the targets other than the main one for half of the main target's damage.
DELETE FROM `spell_script_names` WHERE `spell_id` = 120361 AND `ScriptName` = 'spell_hun_barrage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(120361, 'spell_hun_barrage');
