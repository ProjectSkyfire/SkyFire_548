-- Restore the Dragonmaw fleet deck, crew and return ladder during the introduction.

-- The fleet disappears after Return to the Highlands (26840); later port services keep their existing gates.

-- Creature GUIDs 1137500..1137509; gameobject GUID 1137500; phase 323. Events and rare pools are unchanged.

INSERT INTO `terrain_phase_info` (`Id`,`TerrainSwapMap`,`Comment`) VALUES
(323,736,'Dragonmaw fleet before Return to the Highlands')
ON DUPLICATE KEY UPDATE `TerrainSwapMap`=VALUES(`TerrainSwapMap`),`Comment`=VALUES(`Comment`);


INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(5136,323,'Dragonmaw fleet introduction'),
(5479,323,'Dragonmaw fleet introduction')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);


DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=323 AND `SourceEntry` IN(5136,5479);

INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,323,5136,0,0,6,0,67,0,0,0,0,'','Fleet remains until the return from Orgrimmar'),
(26,323,5136,0,0,8,0,26840,0,0,1,0,'','Fleet remains until the return from Orgrimmar'),
(26,323,5479,0,0,6,0,67,0,0,0,0,'','Fleet remains until the return from Orgrimmar'),
(26,323,5479,0,0,8,0,26840,0,0,1,0,'','Fleet remains until the return from Orgrimmar')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);


UPDATE `creature` SET `phaseId`=323 WHERE `guid` IN(1121001,1121034,1121035) AND `id` IN(43188,43193,42978);

INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(1137500,43192,0,1,323,0,32988,0,-3949.22998,-6787.600098,7.62071,0.017453,300,0,0,53681,0,0,0,0,0),
(1137501,43482,0,1,323,0,32993,0,-3912.060059,-6794.370117,9.29424,0.11471,300,0,0,53681,0,0,0,0,0),
(1137502,43482,0,1,323,0,32994,0,-3948.47998,-6789.259766,7.46585,1.85961,300,0,0,53681,0,0,0,0,0),
(1137503,43192,0,1,323,0,32991,0,-3911.949951,-6779.080078,10.0002,3.9619,300,0,0,53681,0,0,0,0,0),
(1137504,43186,0,1,323,0,33258,0,-3930.449951,-6790.049805,7.54843,1.90241,300,0,0,70946,0,0,0,0,0),
(1137505,43192,0,1,323,0,32989,0,-3936.75,-6798.700195,6.8039,2.21657,300,0,0,53681,0,0,0,0,0),
(1137506,43192,0,1,323,0,32994,0,-3946.389893,-6791.009766,7.41417,5.89921,300,0,0,53681,0,0,0,0,0),
(1137507,43192,0,1,323,0,32991,0,-3937.939941,-6794.720215,6.93699,4.20624,300,0,0,53681,0,0,0,0,0),
(1137508,43192,0,1,323,0,32991,0,-3914.959961,-6797.350098,9.04449,1.43117,300,0,0,53681,0,0,0,0,0),
(1137509,43192,0,1,323,0,32988,0,-3943.879883,-6799.52002,7.13159,0.994838,300,0,0,53681,0,0,0,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`currentwaypoint`=VALUES(`currentwaypoint`),`curhealth`=VALUES(`curhealth`),`curmana`=VALUES(`curmana`),`MovementType`=VALUES(`MovementType`),`npcflag`=VALUES(`npcflag`),`unit_flags`=VALUES(`unit_flags`),`dynamicflags`=VALUES(`dynamicflags`);


INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1137500,0,0,1,1,0,NULL),
(1137501,0,0,0,1,0,NULL),
(1137502,0,0,0,1,0,NULL),
(1137503,0,0,3,1,0,NULL),
(1137504,0,0,0,1,0,NULL),
(1137505,0,0,1,1,0,NULL),
(1137506,0,0,3,1,0,NULL),
(1137507,0,0,1,1,0,NULL),
(1137508,0,0,1,1,0,NULL),
(1137509,0,0,3,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);


INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(1137500,204353,0,1,323,0,-3928.659912,-6779.97998,-4.28453,1.90241,0.0,0.0,0.814116,0.580703,300,255,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);


INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(80693,0,0,-3931.0,-6785.0,6.8,5.8)
ON DUPLICATE KEY UPDATE `effIndex`=VALUES(`effIndex`),`target_map`=VALUES(`target_map`),`target_position_x`=VALUES(`target_position_x`),`target_position_y`=VALUES(`target_position_y`),`target_position_z`=VALUES(`target_position_z`),`target_orientation`=VALUES(`target_orientation`);
