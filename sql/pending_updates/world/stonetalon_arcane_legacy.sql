-- "Arcane Legacy" (25766): the Highborne Prison trap casts 77303 on Enraged Highborne Spirits (41231) in the Ruins of
-- Eldre'thar. The spirits were not spawned, their template was a level 1 friendly stub and the spell had no target
-- conditions, so the objective "Highborne Spirit Bound" never advanced.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 77303;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 77303, 0, 0, 31, 0, 3, 41231, 0, 0, 0, 0, '', 'Highborne Prison - Target Enraged Highborne Spirit');

DELETE FROM `spell_script_names` WHERE `spell_id` = 77303;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(77303, 'spell_q25766_highborne_prison');

UPDATE `creature_template` SET `minlevel` = 26, `maxlevel` = 27, `faction_A` = 14, `faction_H` = 14, `speed_walk` = 1.11111, `mindmg` = 81, `maxdmg` = 150, `attackpower` = 12, `dmg_multiplier` = 1.1, `baseattacktime` = 2000, `rangeattacktime` = 2000, `unit_class` = 2, `unit_flags` = 32768, `rangedattackpower` = 10, `AIName` = 'SmartAI' WHERE `entry` = 41231;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41231 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(41231, 0, 0, 0, 0, 0, 100, 0, 4000, 4500, 11000, 17800, 0, 11, 43512, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Enraged Highborne Spirit - In Combat - Cast \'Mind Flay\'');

DELETE FROM `creature` WHERE `guid` BETWEEN 9255280 AND 9255299 AND `id` = 41231;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(9255280, 41231, 1, 1, 0, 0, 0, 0, 576.391, 1087.87, 118.744, 4.04253, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255281, 41231, 1, 1, 0, 0, 0, 0, 574.882, 1094.45, 119.747, 4.42309, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255282, 41231, 1, 1, 0, 0, 0, 0, 580.861, 1085.64, 119.115, 4.03003, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255283, 41231, 1, 1, 0, 0, 0, 0, 584.334, 1084.59, 119.951, 3.74992, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255284, 41231, 1, 1, 0, 0, 0, 0, 590.916, 1083.29, 121.304, 3.01821, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255285, 41231, 1, 1, 0, 0, 0, 0, 587.347, 1084.64, 120.904, 3.08685, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255286, 41231, 1, 1, 0, 0, 0, 0, 446.409, 1063.54, 120.658, 1.7178, 300, 3, 0, 0, 0, 1, 0, 0, 0),
(9255287, 41231, 1, 1, 0, 0, 0, 0, 443.233, 1021.51, 123.782, 1.84162, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255288, 41231, 1, 1, 0, 0, 0, 0, 441.336, 1025.43, 124.38, 2.02071, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255289, 41231, 1, 1, 0, 0, 0, 0, 496.367, 973.578, 115.526, 5.93153, 300, 3, 0, 0, 0, 1, 0, 0, 0),
(9255290, 41231, 1, 1, 0, 0, 0, 0, 538.882, 971.38, 117.07, 4.03814, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255291, 41231, 1, 1, 0, 0, 0, 0, 539.824, 969.221, 117.07, 3.40243, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255292, 41231, 1, 1, 0, 0, 0, 0, 542.11, 971.473, 117.07, 3.64907, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255293, 41231, 1, 1, 0, 0, 0, 0, 533.656, 959.592, 116.485, 5.39236, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255294, 41231, 1, 1, 0, 0, 0, 0, 544.719, 974.867, 117.07, 3.81056, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255295, 41231, 1, 1, 0, 0, 0, 0, 535.567, 972.963, 117.07, 4.7557, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255296, 41231, 1, 1, 0, 0, 0, 0, 536.373, 970.749, 117.07, 4.39681, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255297, 41231, 1, 1, 0, 0, 0, 0, 402.525, 1040.03, 133.956, 6.18449, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255298, 41231, 1, 1, 0, 0, 0, 0, 390.269, 1009.84, 140.492, 0.791609, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9255299, 41231, 1, 1, 0, 0, 0, 0, 383.066, 1041.63, 140.217, 5.41974, 300, 0, 0, 0, 0, 0, 0, 0, 0);
