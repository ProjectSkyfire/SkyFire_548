-- Drak'Tharon Keep: trash that had no AI. Taken from AzerothCore.
-- Drakkari Guardian in Drak'Tharon Keep.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 26620;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 26620;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(26620, 0, 0, 0, 0, 0, 100, 0, 1000, 6000, 7000, 12000, 0, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Drakkari Guardian - In Combat - Cast Hamstring');

-- Drakkari Commander in Drak'Tharon Keep.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 27431;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 27431;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(27431, 0, 0, 0, 0, 0, 100, 0, 0, 0, 30000, 30000, 0, 11, 49724, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drakkari Commander - In Combat - Cast Battle Shout'),
(27431, 0, 1, 0, 0, 0, 100, 4, 4000, 7000, 8000, 10000, 0, 11, 49807, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drakkari Commander - In Combat - Cast Whirlwind'),
(27431, 0, 2, 0, 0, 0, 100, 8, 4000, 7000, 8000, 10000, 0, 11, 24236, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drakkari Commander - In Combat - Cast Whirlwind'),
(27431, 0, 3, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 11, 8269, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drakkari Commander - Between Health 0-30% - Cast Frenzy');
