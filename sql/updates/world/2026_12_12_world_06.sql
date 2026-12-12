-- NPC-tamer teams are world data; no auth database changes are required.

-- https://www.wowhead.com/mop-classic/npc=65655/eric-davidson

CREATE TABLE IF NOT EXISTS `battle_pet_tamer_pet` (
 `entry` INT UNSIGNED NOT NULL,
 `slot` TINYINT UNSIGNED NOT NULL,
 `species` SMALLINT UNSIGNED NOT NULL,
 `level` TINYINT UNSIGNED NOT NULL,
 `quality` TINYINT UNSIGNED NOT NULL,
 `breed` TINYINT UNSIGNED NOT NULL,
 PRIMARY KEY (`entry`,`slot`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `battle_pet_tamer_pet` WHERE `entry`=65655;

INSERT INTO `battle_pet_tamer_pet` (`entry`,`slot`,`species`,`level`,`quality`,`breed`) VALUES (65655,0,881,7,1,8),(65655,1,882,7,1,9),(65655,2,880,7,1,7);

UPDATE `creature_template` SET `npcflag`=`npcflag`|1,`gossip_menu_id`=62010,`ScriptName`='npc_battle_pet_tamer',`AIName`='' WHERE `entry`=65655;

DELETE FROM `creature` WHERE `guid`=9003110 AND `id`=65655;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES (9003110,65655,0,1,0,0,0,0,-10523.06641,298.73331,31.17511,4.5,120,0,0,0,0,0,0,0,0);

DELETE FROM `gossip_menu` WHERE `MenuID`=62010;

INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (62010,62010,18414);

DELETE FROM `npc_text` WHERE `ID`=62010;

INSERT INTO `npc_text` (`ID`,`text0_0`,`prob0`,`WDBVerified`) VALUES (62010,'Are you afraid of spiders? Some feel them crawling on their skin as they wander through the endless woods.',1,18414);
