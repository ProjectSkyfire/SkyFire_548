-- Powershot hits the enemies between the hunter and the target, and the target for twice as much
DELETE FROM `spell_script_names` WHERE `spell_id` = 109259 AND `ScriptName` = 'spell_hun_powershot';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(109259, 'spell_hun_powershot');
