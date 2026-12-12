-- Restore the quest-only Darkshire attack scene.

-- https://www.wowhead.com/mop-classic/quest=26727/the-embalmers-revenge

UPDATE `creature_template` SET `VehicleId`=2387,`ScriptName`='npc_duskwood_stitches',`AIName`='' WHERE `entry`=43862;

DELETE FROM `smart_scripts` WHERE `entryorguid`=43862 AND `source_type`=0;

UPDATE `creature_template` SET `minlevel`=22,`maxlevel`=22 WHERE `entry`=43915;

UPDATE `creature_template` SET `minlevel`=20,`maxlevel`=20,`faction_A`=12,`faction_H`=12 WHERE `entry`=43903;

UPDATE `creature_template` SET `flags_extra`=`flags_extra`|128,`unit_flags`=`unit_flags`|33554434 WHERE `entry`=43918;

INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES (43918,0,0,0,0,0,'82182') ON DUPLICATE KEY UPDATE `auras`='82182';

UPDATE `spell_area` SET `quest_start_status`=10 WHERE `spell`=82071 AND `area`=42 AND `quest_start`=26727;

DELETE FROM `creature` WHERE `guid`=9003111 AND `id`=43903;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003111,43903,0,1,26727,0,0,0,-10544.2,-1170.16,27.8042,0,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003112 AND `id`=43903;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003112,43903,0,1,26727,0,0,0,-10552.6,-1168.39,28.0728,0,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003113 AND `id`=43903;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003113,43903,0,1,26727,0,0,0,-10565.3,-1163.3,28.15,0,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003120 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003120,43918,0,1,26727,0,0,0,-10545.3,-1157.48,35.3566,5.72592,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003121 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003121,43918,0,1,26727,0,0,0,-10541.5,-1157.69,36.2903,5.64346,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003122 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003122,43918,0,1,26727,0,0,0,-10540.5,-1151.45,39.3519,5.6356,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003123 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003123,43918,0,1,26727,0,0,0,-10543.0,-1163.81,32.5347,6.1736,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003124 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003124,43918,0,1,26727,0,0,0,-10538.7,-1169.66,35.454,0.51481,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003125 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003125,43918,0,1,26727,0,0,0,-10540.9,-1167.28,43.698,6.24036,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003126 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003126,43918,0,1,26727,0,0,0,-10539.6,-1162.33,39.4921,5.12981,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003127 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003127,43918,0,1,26727,0,0,0,-10563.5,-1147.69,27.9035,0.264271,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003128 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003128,43918,0,1,26727,0,0,0,-10591.9,-1164.04,30.0608,0.0208011,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003129 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003129,43918,0,1,26727,0,0,0,-10582.1,-1153.07,27.803,2.88672,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003130 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003130,43918,0,1,26727,0,0,0,-10584.6,-1159.58,38.9481,3.90381,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003131 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003131,43918,0,1,26727,0,0,0,-10586.4,-1154.72,38.5815,3.49383,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003132 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003132,43918,0,1,26727,0,0,0,-10584.6,-1188.17,27.729,4.2054,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003133 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003133,43918,0,1,26727,0,0,0,-10583.0,-1195.04,32.1158,3.22758,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003134 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003134,43918,0,1,26727,0,0,0,-10583.8,-1194.88,34.627,3.22758,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003135 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003135,43918,0,1,26727,0,0,0,-10581.8,-1187.2,40.8011,3.6517,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003136 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003136,43918,0,1,26727,0,0,0,-10584.1,-1194.03,40.2778,3.6517,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003137 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003137,43918,0,1,26727,0,0,0,-10580.0,-1217.35,26.4503,4.59496,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003138 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003138,43918,0,1,26727,0,0,0,-10573.7,-1223.22,26.9896,4.59496,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003139 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003139,43918,0,1,26727,0,0,0,-10582.6,-1201.24,34.6223,3.13098,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003140 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003140,43918,0,1,26727,0,0,0,-10580.6,-1198.94,42.5118,3.45692,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003141 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003141,43918,0,1,26727,0,0,0,-10591.1,-1157.61,30.0608,2.10682,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003142 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003142,43918,0,1,26727,0,0,0,-10575.6,-1140.47,27.5673,1.72355,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003143 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003143,43918,0,1,26727,0,0,0,-10570.5,-1136.97,27.8935,1.95288,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003144 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003144,43918,0,1,26727,0,0,0,-10541.3,-1197.42,27.0006,3.51976,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003145 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003145,43918,0,1,26727,0,0,0,-10545.4,-1197.82,27.2339,3.22445,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003146 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003146,43918,0,1,26727,0,0,0,-10545.3,-1197.84,33.3238,3.22445,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003147 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003147,43918,0,1,26727,0,0,0,-10546.4,-1197.55,37.5938,4.36249,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003148 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003148,43918,0,1,26727,0,0,0,-10539.3,-1204.82,33.9446,4.89265,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003149 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003149,43918,0,1,26727,0,0,0,-10544.4,-1204.78,38.8289,1.03242,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003150 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003150,43918,0,1,26727,0,0,0,-10564.9,-1221.53,26.5428,4.74028,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003151 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003151,43918,0,1,26727,0,0,0,-10570.4,-1221.68,26.094,4.74028,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003152 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003152,43918,0,1,26727,0,0,0,-10534.0,-1201.41,41.6294,4.93114,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003153 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003153,43918,0,1,26727,0,0,0,-10524.5,-1204.38,37.0972,4.69552,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003154 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003154,43918,0,1,26727,0,0,0,-10542.6,-1159.84,28.0883,6.26003,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003155 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003155,43918,0,1,26727,0,0,0,-10542.3,-1166.7,28.6776,4.82589,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003156 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003156,43918,0,1,26727,0,0,0,-10543.0,-1166.34,34.968,0.939744,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003157 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003157,43918,0,1,26727,0,0,0,-10541.8,-1214.18,34.2644,0.425308,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003158 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003158,43918,0,1,26727,0,0,0,-10540.3,-1226.38,34.3298,0.0168982,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003159 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003159,43918,0,1,26727,0,0,0,-10542.4,-1224.49,25.9223,5.22802,120,0,0,0,0,0,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003160 AND `id`=43918;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003160,43918,0,1,26727,0,0,0,-10540.7,-1220.92,29.8723,0.0695262,120,0,0,0,0,0,0,0,0);
