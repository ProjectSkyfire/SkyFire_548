-- Vault of Archavon: trash that had no AI. Taken from AzerothCore.
-- Tempest Warder in Vault of Archavon.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34015;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 34015;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(34015, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 4000, 7000, 0, 11, 64363, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Tempest Warder - In Combat - Cast ''Shock'''),
(34015, 0, 1, 2, 2, 0, 100, 1, 0, 40, 0, 0, 0, 11, 64379, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tempest Warder - Between 0-40% Health - Cast ''Overcharge'' (No Repeat)'),
(34015, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tempest Warder - On Link - Say Line 0');
DELETE FROM `creature_text` WHERE (`entry` = 34015 AND `groupid` = 0 AND `id` = 0);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(34015, 0, 0, '%s crackles and surges with raw energy!', 41, 0, 100, 0, 0, 0, 'Tempest Warder');
