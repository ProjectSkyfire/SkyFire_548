-- The Field Banners had no script.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` IN (201743, 201781, 201810);
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (201743, 201781, 201810);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(201743, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 80, 2017430, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - On Activated - Run Script (Horde quest)'),
(201743, 1, 1, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 80, 2017431, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - On Activated - Run Script (Alliance quest)'),
(201781, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 80, 2017430, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - On Activated - Run Script (Horde quest)'),
(201781, 1, 1, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 80, 2017431, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - On Activated - Run Script (Alliance quest)'),
(201810, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 80, 2017430, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - On Activated - Run Script (Horde quest)'),
(201810, 1, 1, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 80, 2017431, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - On Activated - Run Script (Alliance quest)');
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (2017430, 2017431);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2017430, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 33, 37667, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - Script - Capture Point Kill Credit Horde'),
(2017430, 9, 1, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 33, 37668, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - Script - Capture Point Defend Credit Horde'),
(2017431, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 33, 39029, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - Script - Capture Point Kill Credit Alliance'),
(2017431, 9, 1, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 33, 39030, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Field Banner - Script - Capture Point Defend Credit Alliance');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 1 AND `SourceEntry` IN (201743, 201781, 201810);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 201743, 1, 0, 9, 0, 24546, 0, 0, 0, 0, 0, '', 'A Line in the Dirt - Horde'),
(22, 2, 201743, 1, 0, 9, 0, 25045, 0, 0, 0, 0, 0, '', 'A Line in the Dirt - Alliance'),
(22, 1, 201781, 1, 0, 9, 0, 24546, 0, 0, 0, 0, 0, '', 'A Line in the Dirt - Horde'),
(22, 2, 201781, 1, 0, 9, 0, 25045, 0, 0, 0, 0, 0, '', 'A Line in the Dirt - Alliance'),
(22, 1, 201810, 1, 0, 9, 0, 24546, 0, 0, 0, 0, 0, '', 'A Line in the Dirt - Horde'),
(22, 2, 201810, 1, 0, 9, 0, 25045, 0, 0, 0, 0, 0, '', 'A Line in the Dirt - Alliance');
