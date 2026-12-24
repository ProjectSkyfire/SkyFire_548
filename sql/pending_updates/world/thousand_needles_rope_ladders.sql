-- The ladder spells have no handler.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` IN (203152, 203153) AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (203152, 203153);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(203152, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 62, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, -6131.1, -4306.48, 9.07651, 0.541635, 'Rope Ladder - On Gossip Hello - Teleport'),
(203153, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 62, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, -6228.46, -4321.41, 12.8921, 2.06923, 'Rope Ladder - On Gossip Hello - Teleport');
UPDATE `gameobject` SET `rotation2` = -0.566406, `rotation3` = 0.824126 WHERE `guid` = 83476 AND `id` = 203153 AND `rotation2` = 0 AND `rotation3` = 1;
UPDATE `gameobject` SET `rotation2` = 0.25038, `rotation3` = 0.968148 WHERE `guid` = 83483 AND `id` = 203152 AND `rotation2` = 0 AND `rotation3` = 1;
