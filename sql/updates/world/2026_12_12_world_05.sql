-- Restore missing Duskwood rares and the Nightbane Shadow Weaver summon.

-- https://www.wowhead.com/mop-classic/zone=10/duskwood

UPDATE `creature_template` SET `minlevel`=21,`maxlevel`=21,`faction_A`=7,`faction_H`=7,`lootid`=45740,`AIName`='SmartAI' WHERE `entry`=45740;

UPDATE `creature_template` SET `lootid`=`entry`,`AIName`='SmartAI' WHERE `entry` IN(45771,45785,45801);

UPDATE `creature_template` SET `minlevel`=22,`maxlevel`=23,`faction_A`=14,`faction_H`=14 WHERE `entry`=45554;

DELETE FROM `creature` WHERE `guid`=9003104 AND `id`=534;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003104,534,0,1,0,0,0,0,-11214.26562,-873.06671,79.41488,0,7200,3,0,0,0,1,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003105 AND `id`=574;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003105,574,0,1,0,0,0,0,-10580.52734,-1499.49683,92.22488,0,7200,3,0,0,0,1,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003106 AND `id`=45740;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003106,45740,0,1,0,0,0,0,-10868.58594,-1337.49353,51.26425,0,7200,3,0,0,0,1,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003107 AND `id`=45771;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003107,45771,0,1,0,0,0,0,-11048.66602,-851.46668,60.84725,0,7200,3,0,0,0,1,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003108 AND `id`=45785;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003108,45785,0,1,0,0,0,0,-11034.26562,-478.8667,30.46913,0,7200,3,0,0,0,1,0,0,0);

DELETE FROM `creature` WHERE `guid`=9003109 AND `id`=45801;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003109,45801,0,1,0,0,0,0,-10285.46582,82.73332,39.03126,0,7200,3,0,0,0,1,0,0,0);

-- Preserve each rare's quest loot and add a level-appropriate uncommon equipment roll.

DELETE FROM `creature_loot_template` WHERE `entry` IN(45740,45771,45785,45801) AND `item`=24064 AND `mincountOrRef`=-24064;

INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES (45740,24064,100,1,0,-24064,1),(45771,24064,100,1,0,-24064,1),(45785,24064,100,1,0,-24064,1),(45801,24064,100,1,0,-24064,1);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN(533,45740,45771,45785,45801);

INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(533,0,0,0,0,0,100,0,1000,1000,9000,9000,0,11,77721,0,0,0,0,0,2,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(533,0,1,0,0,0,100,0,2000,2000,20000,20000,0,11,85072,0,0,0,0,0,1,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45740,0,0,0,0,0,100,0,3000,3000,6000,6000,0,11,57846,0,0,0,0,0,2,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45740,0,1,0,0,0,100,0,9000,9000,20000,20000,0,11,34322,0,0,0,0,0,1,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45740,0,2,0,0,0,100,0,6000,6000,14000,14000,0,11,81764,0,0,0,0,0,2,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45771,0,0,0,0,0,100,0,8000,8000,25000,25000,0,11,79853,0,0,0,0,0,1,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45771,0,1,0,0,0,100,0,3000,3000,15000,15000,0,11,80576,0,0,0,0,0,2,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45771,0,2,0,0,0,100,0,12000,12000,20000,20000,0,11,81173,0,0,0,0,0,1,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45785,0,0,0,0,0,100,0,4000,4000,10000,10000,0,11,78472,0,0,0,0,0,2,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45785,0,1,0,0,0,100,0,8000,8000,16000,16000,0,11,85253,0,0,0,0,0,1,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45801,0,0,0,4,0,100,1,0,0,0,0,0,11,3107,0,0,0,0,0,1,0,0,0,0,0,0,0,'Duskwood creature - Combat ability'),
(45801,0,1,0,0,0,100,0,3000,3000,10000,10000,0,11,81764,0,0,0,0,0,2,0,0,0,0,0,0,0,'Duskwood creature - Combat ability');
