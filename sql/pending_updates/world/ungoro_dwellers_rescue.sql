-- Rescue credit of the three Dwellers and the mount of Maximillian.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (38238, 38239, 38240);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (38238, 38239, 38240);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(38238, 0, 0, 0, 10, 0, 100, 0, 1, 10, 5000, 5000, 1, 33, 38238, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dweller by the Shore - Player in range on the quest - Rescue credit'),
(38239, 0, 0, 0, 10, 0, 100, 0, 1, 10, 5000, 5000, 1, 33, 38239, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dweller in the Cliffs - Player in range on the quest - Rescue credit'),
(38240, 0, 0, 0, 10, 0, 100, 0, 1, 10, 5000, 5000, 1, 33, 38240, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dweller of the North - Player in range on the quest - Rescue credit');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` IN (38238, 38239, 38240) AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 38238, 0, 0, 9, 0, 24705, 0, 0, 0, 0, 0, '', 'Dweller by the Shore: the player is on Damsels Were Made to be Saved'),
(22, 1, 38239, 0, 0, 9, 0, 24705, 0, 0, 0, 0, 0, '', 'Dweller in the Cliffs: the player is on Damsels Were Made to be Saved'),
(22, 1, 38240, 0, 0, 9, 0, 24705, 0, 0, 0, 0, 0, '', 'Dweller of the North: the player is on Damsels Were Made to be Saved');
DELETE FROM `creature_template_addon` WHERE `entry` = 38255;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES (38255, 0, 2410, 0, 0, 0, '');
