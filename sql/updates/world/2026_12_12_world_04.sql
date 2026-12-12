-- Restore missing Duskwood rare spawns with existing combat and loot templates.
-- https://www.wowhead.com/mop-classic/npc=507/fenros
-- https://www.wowhead.com/mop-classic/npc=521/lupos
UPDATE `creature_template` SET `minlevel`=20,`maxlevel`=20 WHERE `entry`=521;
DELETE FROM `creature` WHERE `guid`=9003102 AND `id`=507;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003102,507,0,1,0,0,0,0,-10451.066,-867.6667,46.0091,0,7200,5,0,0,0,1,0,0,0);
DELETE FROM `creature` WHERE `guid`=9003103 AND `id`=521;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003103,521,0,1,0,0,0,0,-10170.266,-225.0667,39.85,0,7200,5,0,0,0,1,0,0,0);
