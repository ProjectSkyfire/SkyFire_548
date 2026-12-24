-- Old Hillsbrad Foothills: trash that had no AI. Taken from AzerothCore.
-- The three guard templates are immune to players on normal, so they only fight on heroic.

-- Tarren Mill Guardsman in Old Hillsbrad Foothills.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 23175;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 23175;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23175, 0, 0, 0, 0, 0, 100, 0, 0, 5000, 8500, 10500, 0, 11, 16856, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Guardsman - In Combat - Cast Mortal Strike');

-- Tarren Mill Lookout in Old Hillsbrad Foothills.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 23177;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 23177;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23177, 0, 0, 0, 0, 0, 100, 4, 0, 1000, 3500, 3500, 0, 11, 15232, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Lookout - In Combat - Cast Shadow Bolt'),
(23177, 0, 1, 0, 0, 0, 100, 8, 0, 1000, 3500, 3500, 0, 11, 38386, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Lookout - In Combat - Cast Shadow Bolt'),
(23177, 0, 2, 0, 0, 0, 100, 0, 5000, 6000, 13000, 15000, 0, 11, 21068, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Lookout - In Combat - Cast Corruption (random target, no range limit)'),
(23177, 0, 3, 0, 0, 0, 100, 4, 0, 10000, 25000, 35000, 0, 11, 31977, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Lookout - In Combat - Cast Curse of Infinity (random target, no range limit)'),
(23177, 0, 4, 0, 0, 0, 100, 8, 0, 10000, 25000, 35000, 0, 11, 38387, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Lookout - In Combat - Cast Bane of Infinity (random target, no range limit)');

-- Tarren Mill Protector in Old Hillsbrad Foothills.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 23179;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 23179;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23179, 0, 0, 0, 0, 0, 100, 0, 0, 5000, 8500, 10500, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Protector - In Combat - Cast Cleave'),
(23179, 0, 1, 0, 0, 0, 100, 0, 6000, 10000, 20000, 30000, 0, 11, 31976, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Protector - In Combat - Cast Shadow Shield'),
(23179, 0, 2, 0, 0, 0, 100, 0, 5000, 6000, 13000, 15000, 0, 11, 17234, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Tarren Mill Protector - In Combat - Cast Shadow Shock (random target, no range limit)');
