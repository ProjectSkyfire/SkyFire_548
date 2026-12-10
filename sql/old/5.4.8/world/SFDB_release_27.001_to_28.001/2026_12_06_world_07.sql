-- Camp Everstill containers and quest-only materials.
UPDATE `gameobject_template` SET `flags`=`flags` & ~4,`ScriptName`='go_redridge_everstill_mission',`data8`=26636 WHERE `entry` IN(204424,204425);
UPDATE `creature_template` SET `lootid`=43532 WHERE `entry`=43532;
DELETE FROM `creature_loot_template` WHERE `entry`=43532 AND `item`=59156;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES(43532,59156,-100,1,0,1,1);

-- Parallel camp preparation must be finished before the infiltration mission.
UPDATE `quest_template` SET `PrevQuestId`=26616 WHERE `Id` IN(26636,26637,26638);
UPDATE `quest_template` SET `ExclusiveGroup`=-26646,`NextQuestId`=26646 WHERE `Id` IN(26636,26637,26638,26640);
UPDATE `quest_template` SET `RequiredSourceItemId1`=59261,`RequiredSourceItemCount1`=1 WHERE `Id`=26646;
UPDATE `quest_template` SET `PrevQuestId`=26651 WHERE `Id`=26668;
UPDATE `quest_template` SET `NextQuestIdChain`=26668 WHERE `Id`=26651;
UPDATE `quest_template` SET `PrevQuestId`=26668 WHERE `Id` IN(26692,26693) AND `PrevQuestId`=0;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_everstill_questgiver',`npcflag`=`npcflag` | 2 WHERE `entry` IN(43458,43459,43461,43462,43508,43611);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_everstill_questgiver',`npcflag`=1 WHERE `entry`=43443;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_guided_ride',`VehicleId`=971,`InhabitType`=4 WHERE `entry`=43450;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_guided_ride',`VehicleId`=765,`InhabitType`=4 WHERE `entry`=43618;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_distraction' WHERE `entry`=43518;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_field_jorgensen' WHERE `entry`=43546;
UPDATE `gameobject_template` SET `ScriptName`='go_redridge_everstill_mission' WHERE `entry` IN(204435,204441,204442);

DELETE FROM `spell_script_names` WHERE `spell_id` IN(82580,82587) AND `ScriptName`='spell_redridge_field_kit';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES(82580,'spell_redridge_field_kit'),(82587,'spell_redridge_field_kit');
DELETE FROM `spell_script_names` WHERE `spell_id` IN(82577,82578,82579,82585) AND `ScriptName`='spell_redridge_field_ability';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES(82577,'spell_redridge_field_ability'),(82578,'spell_redridge_field_ability'),(82579,'spell_redridge_field_ability'),(82585,'spell_redridge_field_ability');

-- Place the dock, camp, contact and canyon quest givers once each.
SET @EverstillCreatureGuid := (SELECT COALESCE(MAX(`guid`),0) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43443,0,1,0,0,-9283,-2357,58.4,4.3,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43443 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43458,0,1,0,0,-9463,-2829,65,1.5,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43458 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43459,0,1,0,0,-9460,-2825,65,2.0,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43459 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43460,0,1,0,0,-9467,-2823,65,2.0,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43460 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43461,0,1,0,0,-9460,-2833,65,2.0,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43461 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43462,0,1,0,0,-9467,-2833,65,2.0,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43462 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43508,0,1,0,0,-9676,-2842,54,1.5,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43508 AND c.`map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) SELECT (@EverstillCreatureGuid := @EverstillCreatureGuid + 1),43611,0,1,0,0,-9636,-3475,122.04,2.0,120,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` c WHERE c.`id`=43611 AND c.`map`=0);
INSERT IGNORE INTO `gameobject_template` (`name`,`size`,`type`,`unk1`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`entry`,`flags`,`AIName`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`data24`,`data25`,`data26`,`data27`,`data28`,`data29`,`data30`,`data31`,`faction`,`IconName`,`unkInt32`,`displayId`,`ScriptName`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`WDBVerified`,`castBarCaption`) VALUES (CONVERT(0x426c61636b726f636b20486f6c64696e672050656e204b6579 USING utf8mb4),0.6000000238418579,3,'',1691,9001001,1,0,0,0,0,0,26646,0,9001001,0,'',0,0,0,0,26365,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'',0,7144,CONVERT(0x676f5f72656472696467655f657665727374696c6c5f6d697373696f6e USING utf8mb4),59261,0,0,0,0,0,0,CONVERT(0x537465616c696e67 USING utf8mb4));
UPDATE `gameobject_template` SET `name`='Blackrock Holding Pen Key',`flags`=0,`data1`=9001001,`data8`=26646,`questItem1`=59261,`ScriptName`='go_redridge_everstill_mission' WHERE `entry`=9001001;
DELETE FROM `gameobject_loot_template` WHERE `entry`=9001001;
INSERT INTO `gameobject_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES(9001001,59261,-100,1,0,1,1);
DELETE FROM `gameobject_loot_template` WHERE `entry`=30914 AND `item`=59261;
SET @EverstillObjectGuid := (SELECT COALESCE(MAX(`guid`),0)+1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) SELECT @EverstillObjectGuid,9001001,0,1,0,0,-9822,-3265,59.2,0,0,0,0,1,120,255,1 WHERE NOT EXISTS(SELECT 1 FROM `gameobject` g WHERE g.`id`=9001001 AND g.`map`=0);
