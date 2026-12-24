-- Spawns, camera vehicle and the use condition of the telescope.
UPDATE `creature_template` SET `VehicleId` = 1105 WHERE `entry` = 45427 AND `ScriptName` = '';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 84936;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 84936, 0, 0, 9, 0, 27401, 0, 0, 0, 0, 0, '', 'Summon Gilneas Camera - caster has What Tomorrow Brings');
DELETE FROM `gameobject` WHERE `guid` = 1068390;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(1068390, 205417, 0, 1, 0, 0, -1461.3, 1713.24, 20.7516, 0.942477, 0, 0, 0.45399, 0.891007, 300, 255, 1);
DELETE FROM `creature` WHERE `guid` = 9311790;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(9311790, 45430, 0, 1, 0, 0, 0, 0, -1200.5, 2063.86, 82.5887, 0.628318, 60, 0, 0, 0, 0, 0, 0, 0, 0);

-- A player on the camera seat controls the camera, which switches its SmartAI off, so the telescope gives the credit.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 205417 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 205417 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(205417, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 33, 45430, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, '7th Legion Telescope - On Use - Give What Tomorrow Brings credit');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 205417 AND `SourceId` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 205417, 1, 0, 9, 0, 27401, 0, 0, 0, 0, 0, '', '7th Legion Telescope - credit only with What Tomorrow Brings taken');
