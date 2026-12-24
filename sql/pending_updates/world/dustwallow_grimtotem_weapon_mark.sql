-- Quest credit only with the Captured Totem aura.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (4344, 4345);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4344 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4344, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 33, 23811, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Mottled Drywallow Crocolisk - On Death - Quest Credit');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (4344, 4345) AND `SourceId` = 0 AND `SourceGroup` = 2;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 4344, 0, 0, 1, 1, 42454, 0, 0, 0, 0, 0, '', 'Mottled Drywallow Crocolisk - Quest credit only with the Captured Totem mark'),
(22, 2, 4345, 0, 0, 1, 1, 42454, 0, 0, 0, 0, 0, '', 'Drywallow Daggermaw - Quest credit only with the Captured Totem mark');
