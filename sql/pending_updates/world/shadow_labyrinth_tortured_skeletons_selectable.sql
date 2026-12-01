-- Shadow Labyrinth: the Tortured Skeletons (18797) lie dead and unselectable until they attack, but they had no script,
-- so nothing raised them or made them selectable. Ported from TrinityCore 3.3.5 (on aggro remove the dead stand state
-- and the not selectable flag).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 18797 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 18797 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18797, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tortured Skeleton - On Aggro - Remove Flag Standstate Dead'),
(18797, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 19, 33554432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tortured Skeleton - On Aggro - Remove Flag Not Selectable');
