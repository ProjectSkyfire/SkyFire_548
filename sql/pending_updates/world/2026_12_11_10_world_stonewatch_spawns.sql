-- Move Gath'Ilzogg and the horn off the vanished bridge onto the surviving path.
-- https://www.wowhead.com/mop-classic/npc=334/gathilzogg
UPDATE `creature` SET `position_x`=-9465.0,`position_y`=-2980.0,`position_z`=129.041,`orientation`=5.75 WHERE `id`=334 AND `map`=0;
UPDATE `gameobject` SET `position_x`=-9463.5,`position_y`=-2978.5,`position_z`=128.599 WHERE `id`=9026714 AND `map`=0;
UPDATE `quest_poi_points` SET `x`=-9465,`y`=-2980 WHERE `questId`=26713 AND `id`=1 AND `idx`=0;
UPDATE `quest_poi_points` SET `x`=-9464,`y`=-2979 WHERE `questId`=26714 AND `id`=1 AND `idx`=0;

-- Restore Stonewatch troops only while Showdown is in the player's quest log.
-- Preserve the ordinary world phase so commanders and companions remain visible.
-- https://www.wowhead.com/mop-classic/quest=26713/showdown-at-stonewatch
INSERT IGNORE INTO `phase_area` (`AreaId`,`PhaseId`) VALUES (70,169),(70,26713);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=26713 AND `SourceEntry`=70;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
VALUES (26,26713,70,0,0,47,0,26713,10,0,0,0,0,'','Stonewatch troops - Showdown at Stonewatch active or ready to turn in');

SET @StonewatchGuid := (SELECT COALESCE(MAX(`guid`),0) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4065,0,1,26713,0,-9323.7393,-3021.7009,133.382,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4065 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9323.7393))<0.5 AND ABS(`position_y`-(-3021.7009))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4065,0,1,26713,0,-9322.0268,-3034.5447,132.838,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4065 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9322.0268))<0.5 AND ABS(`position_y`-(-3034.5447))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4065,0,1,26713,0,-9360.5580,-3031.9759,136.823,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4065 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9360.5580))<0.5 AND ABS(`position_y`-(-3031.9759))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4065,0,1,26713,0,-9363.9830,-3010.1416,136.841,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4065 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9363.9830))<0.5 AND ABS(`position_y`-(-3010.1416))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),435,0,1,26713,0,-9370.8330,-3040.9666,136.837,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=435 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9370.8330))<0.5 AND ABS(`position_y`-(-3040.9666))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),435,0,1,26713,0,-9391.3830,-3020.4166,136.837,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=435 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9391.3830))<0.5 AND ABS(`position_y`-(-3020.4166))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),435,0,1,26713,0,-9405.0000,-3020.0000,136.857,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=435 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9405.0000))<0.5 AND ABS(`position_y`-(-3020.0000))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),435,0,1,26713,0,-9430.7705,-3030.6916,136.837,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=435 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9430.7705))<0.5 AND ABS(`position_y`-(-3030.6916))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),436,0,1,26713,0,-9383.6768,-3049.9572,136.840,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=436 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9383.6768))<0.5 AND ABS(`position_y`-(-3049.9572))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),436,0,1,26713,0,-9384.5330,-3006.2884,136.844,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=436 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9384.5330))<0.5 AND ABS(`position_y`-(-3006.2884))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),436,0,1,26713,0,-9411.9330,-3040.9666,136.841,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=436 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9411.9330))<0.5 AND ABS(`position_y`-(-3040.9666))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),436,0,1,26713,0,-9439.3330,-3002.4353,137.668,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=436 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9439.3330))<0.5 AND ABS(`position_y`-(-3002.4353))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4464,0,1,26713,0,-9357.1330,-3022.9853,136.837,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4464 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9357.1330))<0.5 AND ABS(`position_y`-(-3022.9853))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4464,0,1,26713,0,-9399.9455,-3035.8291,136.852,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4464 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9399.9455))<0.5 AND ABS(`position_y`-(-3035.8291))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4464,0,1,26713,0,-9425.6330,-3012.7103,136.837,0.3,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4464 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9425.6330))<0.5 AND ABS(`position_y`-(-3012.7103))<0.5);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@StonewatchGuid := @StonewatchGuid + 1),4464,0,1,26713,0,-9449.6080,-2989.5916,135.686,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=4464 AND `map`=0 AND `phaseId`=26713 AND ABS(`position_x`-(-9449.6080))<0.5 AND ABS(`position_y`-(-2989.5916))<0.5);
