-- Tranquility heals the 5 (12 in 25 player instances) most injured party or raid members on each tick. The heal spell
-- 44203 had no target limit, so it healed everyone in range.
DELETE FROM `spell_script_names` WHERE `spell_id` = 44203 AND `ScriptName` = 'spell_dru_tranquility';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(44203, 'spell_dru_tranquility');
