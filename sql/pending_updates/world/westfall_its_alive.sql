-- Overloaded Harvest Golem vehicle, target condition and quest credit.
UPDATE `creature_template` SET `VehicleId` = 907, `spell1` = 79425, `spell2` = 79430 WHERE `entry` = 42601;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 2 AND `SourceEntry` = 79436;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 79436, 0, 0, 31, 0, 3, 42381, 0, 0, 0, 0, '', 'Wake Harvest Golem - summon next to the Overloaded Harvest Golem');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 42381;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 42381 AND `source_type` = 0 AND `id` IN (1, 2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42381, 0, 1, 2, 8, 0, 100, 0, 79436, 0, 0, 0, 0, 33, 42601, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Overloaded Harvest Golem - On Spell Hit Wake Harvest Golem - Quest Credit Overloaded Harvest Golem'),
(42381, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Overloaded Harvest Golem - Linked - Despawn');
