-- Implement Hot Rod radio playback from retail data.
-- https://www.wowhead.com/mop-classic/spell=66299/radio
SET NAMES utf8mb4;
DELETE FROM `spell_script_names` WHERE `spell_id`=66299 AND `ScriptName`='spell_kezan_hot_rod_radio';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (66299,'spell_kezan_hot_rod_radio');
