-- Utgarde Pinnacle: trash that had no AI. Taken from AzerothCore.
-- Mindless Servant in Utgarde Pinnacle.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 26536;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 26536;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(26536, 0, 0, 0, 1, 0, 100, 0, 3000, 5000, 12000, 20000, 0, 80, 2653600, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Mindless Servant - Out of Combat - Run Script');

-- Mindless Servant emote sequence.
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = 2653600;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2653600, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 17, 398, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'On Script - Set Emote State 398'),
(2653600, 9, 1, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'On Script - Set Emote State 0');
