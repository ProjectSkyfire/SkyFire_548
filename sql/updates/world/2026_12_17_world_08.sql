-- Booty Bay confirmed quest, service, and holiday repairs for MoP 5.4.8.
-- https://www.wowhead.com/mop-classic/quest=26595/kill-collect
-- https://www.wowhead.com/mop-classic/quest=26600/a-giants-feast
-- https://www.wowhead.com/mop-classic/quest=26602/a-dish-best-served-huge
-- https://www.wowhead.com/mop-classic/quest=26612/details-of-the-attack
-- https://www.wowhead.com/mop-classic/quest=26630/looks-like-a-tauren-pirate-to-me
-- https://www.wowhead.com/mop-classic/quest=26697/the-final-voyage-of-the-brashtide
-- https://www.wowhead.com/mop-classic/quest=26703/bloodsails-end
-- https://www.wowhead.com/mop-classic/quest=3721/an-oox-of-your-own
-- https://www.wowhead.com/mop-classic/quest=9259/traitor-to-the-bloodsail
-- https://www.wowhead.com/mop-classic/npc=10060/grimestack
-- https://www.wowhead.com/mop-classic/npc=2699/rikqiz
-- https://www.wowhead.com/mop-classic/event=398/pirates-day
-- Scripts supply private encounter actors and reconstructed flight circuits.

UPDATE `creature_template` SET `npcflag`=`npcflag`|4194305 WHERE `entry`=10060;
UPDATE `creature_template` SET `npcflag`=`npcflag`|128 WHERE `entry`=2491;
DELETE FROM `npc_vendor` WHERE (`entry`=10060 AND `item`=37460) OR (`entry`=2699 AND `item`=18239)
 OR (`entry`=2664 AND `item`=59036) OR (`entry`=2491 AND `item`=59037);
INSERT INTO `npc_vendor` (`entry`,`slot`,`item`,`maxcount`,`incrtime`,`ExtendedCost`,`type`) VALUES
 (10060,1,37460,0,0,0,1),(2699,87,18239,1,3600,0,1),(2664,14,59036,0,0,0,1),(2491,1,59037,0,0,0,1);
-- Quest stock is only available while collecting the two crates.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=23 AND ((`SourceGroup`=2664 AND `SourceEntry`=59036) OR (`SourceGroup`=2491 AND `SourceEntry`=59037));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionValue1`,`Comment`) VALUES
 (23,2664,59036,9,26600,'Kelsey Yance - meat crate requires quest 26600'),
 (23,2491,59037,9,26600,'Whiskey Slim - port crate requires quest 26600');

DELETE FROM `npc_trainer` WHERE `entry`=2834 AND `spell`=110412;
INSERT INTO `npc_trainer` (`entry`,`spell`,`reqlevel`,`reqskill`,`spellcost`,`reqskillvalue`) VALUES (2834,110412,1,356,300000,500);

DELETE FROM `quest_objective` WHERE `questId` IN(9259,26630);
INSERT INTO `quest_objective` (`questId`,`id`,`index`,`type`,`objectId`,`amount`,`flags`,`description`) VALUES
 (9259,9004100,0,1,4306,40,0,''),(9259,9004101,1,1,2604,4,0,''),
 (26630,9004102,0,1,59147,1,0,''),(26630,9004103,1,1,59148,1,0,'');
UPDATE `quest_template` SET `PrevQuestId`=-26629 WHERE `Id`=26630;
UPDATE `quest_template` SET `ExclusiveGroup`=-648 WHERE `Id` IN(648,836,25476);
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE `Id`=26696;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE `Id` IN(26596,28749);

UPDATE `creature_template` SET `npcflag`=`npcflag`|1,`AIName`='',`ScriptName`='npc_booty_bay_andorhal' WHERE `entry` IN(49635,49636);
DELETE FROM `spell_target_position` WHERE `id` IN(92580,92581) AND `effIndex`=0;
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
 (92580,0,0,1347.3,-1346.0,49.5,4.7),(92581,0,0,1497.6,-1634.5,66.45,4.7);

UPDATE `creature_template` SET `faction_A`=35,`faction_H`=35,`npcflag`=1,`AIName`='',`ScriptName`='npc_booty_bay_encounter',`lootid`=`entry` WHERE `entry` IN(43376,43377);
DELETE FROM `creature_loot_template` WHERE `entry` IN(43376,43377) AND `item` IN(59034,59035);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
 (43376,59034,-100,1,0,1,1),(43377,59035,-100,1,0,1,1);
UPDATE `gameobject_template` SET `AIName`='',`ScriptName`='go_booty_bay_lifeboat' WHERE `entry`=2289;
DELETE FROM `smart_scripts` WHERE `entryorguid`=2289 AND `source_type`=1 AND `event_type`=20 AND `event_param1`=619;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_booty_bay_encounter' WHERE `entry`=1494;
UPDATE `gameobject_loot_template` SET `item`=59145 WHERE `entry`=1853 AND `item`=3921;
UPDATE `creature_template` SET `npcflag`=`npcflag`|1,`AIName`='',`ScriptName`='npc_booty_bay_story' WHERE `entry` IN(43505,2663,2487);
-- Seahorn's scripted choice rechecks both items before proceeding.
UPDATE `gossip_menu_option` SET `OptionType`=0 WHERE `MenuID`=11744 AND `OptionID`=0;

-- Repair the three parallel battle branches and require all three for the finale.
UPDATE `quest_template` SET `PrevQuestId`=26679 WHERE `Id` IN(26695,26698);
UPDATE `quest_template` SET `PrevQuestId`=26695,`ExclusiveGroup`=-26697 WHERE `Id`=26697;
UPDATE `quest_template` SET `PrevQuestId`=26698,`ExclusiveGroup`=-26697 WHERE `Id` IN(26699,26700);
UPDATE `quest_template` SET `NextQuestId`=26703 WHERE `Id` IN(26697,26699,26700);
UPDATE `quest_template` SET `PrevQuestId`=0 WHERE `Id`=26703;
UPDATE `creature_template` SET `npcflag`=1,`AIName`='',`ScriptName`='npc_booty_bay_kebok' WHERE `entry`=737;
UPDATE `creature_template` SET `ScriptName`='npc_booty_bay_firallon' WHERE `entry`=2546;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_booty_bay_wind_rider',`VehicleId`=765,`InhabitType`=4,`minlevel`=35,`maxlevel`=35,`spell1`=81885,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0 WHERE `entry`=43777;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_booty_bay_encounter',`minlevel`=33,`maxlevel`=35,`Health_mod`=1,`npcflag`=0 WHERE `entry` IN(43716,43717,43726,43790);
DELETE FROM `spell_script_names` WHERE `spell_id`=81885 AND `ScriptName`='spell_booty_bay_handbomb';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (81885,'spell_booty_bay_handbomb');
DELETE FROM `creature_template` WHERE `entry`=9004200;
INSERT INTO `creature_template` (`exp`,`name`,`type`,`entry`,`scale`,`AIName`,`family`,`lootid`,`maxdmg`,`mindmg`,`spell1`,`spell2`,`spell3`,`spell4`,`spell5`,`spell6`,`spell7`,`spell8`,`exp_unk`,`maxgold`,`mingold`,`npcflag`,`subname`,`IconName`,`Mana_mod`,`ModLevel`,`maxlevel`,`minlevel`,`modelid1`,`modelid2`,`modelid3`,`modelid4`,`npc_rank`,`skinloot`,`Armor_mod`,`VehicleId`,`dmgschool`,`faction_A`,`faction_H`,`speed_run`,`Health_mod`,`ScriptName`,`movementId`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`speed_walk`,`type_flags`,`unit_class`,`unit_flags`,`HoverHeight`,`InhabitType`,`KillCredit1`,`KillCredit2`,`RegenHealth`,`WDBVerified`,`attackpower`,`flags_extra`,`maxrangedmg`,`minrangedmg`,`resistance1`,`resistance2`,`resistance3`,`resistance4`,`resistance5`,`resistance6`,`type_flags2`,`unit_flags2`,`MovementType`,`RacialLeader`,`dynamicflags`,`trainer_race`,`trainer_type`,`trainer_class`,`Mana_mod_extra`,`PetSpellDataId`,`baseattacktime`,`dmg_multiplier`,`gossip_menu_id`,`pickpocketloot`,`detection_range`,`rangeattacktime`,`rangedattackpower`,`difficulty_entry_1`,`difficulty_entry_2`,`difficulty_entry_3`,`mechanic_immune_mask`) VALUES (0,'Fleet Master Firallon',7,9004200,1.0,'',0,0,83.0,62.0,0,0,0,0,0,0,0,0,0,124,91,0,NULL,NULL,1.0,0,35,35,797,0,0,0,0,0,1.0,0,0,14,14,1.1428600549697876,2,'npc_booty_bay_encounter',0,57990,3897,3910,0,0,0,1.0,0,1,0,1.0,3,0,0,1,15595,152,0,63.0,43.0,0,0,0,0,0,0,0,2048,0,0,0,0,0,0,1.0,0,1300,1.0,0,2546,20.0,2000,15,0,0,0,0);
DELETE FROM `gameobject_template` WHERE `entry`=9004200;
INSERT INTO `gameobject_template` (`name`,`size`,`type`,`unk1`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`entry`,`flags`,`AIName`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`data24`,`data25`,`data26`,`data27`,`data28`,`data29`,`data30`,`data31`,`faction`,`IconName`,`unkInt32`,`displayId`,`ScriptName`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`WDBVerified`,`castBarCaption`) VALUES ('Narkk''s Handbombs',1.0,10,'',0,0,0,1000,0,0,0,0,0,0,9004200,0,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'',0,225,'go_booty_bay_battle_supplies',3900,0,0,0,0,0,15595,'Collecting');
DELETE FROM `gameobject_template` WHERE `entry`=9004201;
INSERT INTO `gameobject_template` (`name`,`size`,`type`,`unk1`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`entry`,`flags`,`AIName`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`data24`,`data25`,`data26`,`data27`,`data28`,`data29`,`data30`,`data31`,`faction`,`IconName`,`unkInt32`,`displayId`,`ScriptName`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`WDBVerified`,`castBarCaption`) VALUES ('Boarding Rope',1.0,10,'',0,0,0,1000,0,0,0,0,0,0,9004201,0,'',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'',0,7538,'go_booty_bay_battle_supplies',0,0,0,0,0,0,15595,'');

-- Allocate free spawn GUIDs once; reapplying preserves existing placements.
SET @BB_GO_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT @BB_GO_GUID,9004200,0,1,0,0,-14336.0,422.5,6.72,0,0,0,0,1,300,255,1 WHERE NOT EXISTS(SELECT 1 FROM `gameobject` WHERE `id`=9004200);
SET @BB_GO_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT @BB_GO_GUID,9004201,0,1,0,0,-14457.0,488.5,15.22,0,0,0,0,1,300,255,1 WHERE NOT EXISTS(SELECT 1 FROM `gameobject` WHERE `id`=9004201);
SET @BB_GO_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT @BB_GO_GUID,9004201,0,1,0,0,-15023.0,265.7,8.02,0,0,0,0,1,300,255,1 WHERE NOT EXISTS(SELECT 1 FROM `gameobject` WHERE `id`=9004201 AND `position_x`<-15000);

-- Calendar scheduling uses the local September 19 date rather than 365-day drift.
UPDATE `game_event` SET `start_time`='2026-09-19 00:00:00',`end_time`='2037-01-01 00:00:00',`occurence`=525600,`length`=1440 WHERE `eventEntry`=50;
SET @BB_C_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) SELECT 28048,0,@BB_C_GUID,0,0,0,0,0,1,0,0,-14445,525,22.8823,0,3.0,0,0,0,300,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` WHERE `id`=28048 AND `map`=0 AND ABS(`position_x`-(-14445))<0.1 AND ABS(`position_y`-(525))<0.1);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) SELECT 50,`guid` FROM `creature` WHERE `id`=28048 AND `map`=0 AND ABS(`position_x`-(-14445))<0.1 AND ABS(`position_y`-(525))<0.1 AND NOT EXISTS(SELECT 1 FROM `game_event_creature` g WHERE g.`guid`=`creature`.`guid` AND g.`eventEntry`=50);
SET @BB_C_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) SELECT 28049,0,@BB_C_GUID,0,0,0,0,0,1,0,0,-14440,525,24.0619,0,3.0,0,0,0,300,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` WHERE `id`=28049 AND `map`=0 AND ABS(`position_x`-(-14440))<0.1 AND ABS(`position_y`-(525))<0.1);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) SELECT 50,`guid` FROM `creature` WHERE `id`=28049 AND `map`=0 AND ABS(`position_x`-(-14440))<0.1 AND ABS(`position_y`-(525))<0.1 AND NOT EXISTS(SELECT 1 FROM `game_event_creature` g WHERE g.`guid`=`creature`.`guid` AND g.`eventEntry`=50);
SET @BB_C_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) SELECT 28050,0,@BB_C_GUID,0,0,0,0,0,1,0,0,-14450,530,21.258,0,3.0,0,0,0,300,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` WHERE `id`=28050 AND `map`=0 AND ABS(`position_x`-(-14450))<0.1 AND ABS(`position_y`-(530))<0.1);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) SELECT 50,`guid` FROM `creature` WHERE `id`=28050 AND `map`=0 AND ABS(`position_x`-(-14450))<0.1 AND ABS(`position_y`-(530))<0.1 AND NOT EXISTS(SELECT 1 FROM `game_event_creature` g WHERE g.`guid`=`creature`.`guid` AND g.`eventEntry`=50);
SET @BB_C_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) SELECT 28051,0,@BB_C_GUID,0,0,0,0,0,1,0,0,-14445,540,21.2056,0,3.0,0,0,0,300,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` WHERE `id`=28051 AND `map`=0 AND ABS(`position_x`-(-14445))<0.1 AND ABS(`position_y`-(540))<0.1);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) SELECT 50,`guid` FROM `creature` WHERE `id`=28051 AND `map`=0 AND ABS(`position_x`-(-14445))<0.1 AND ABS(`position_y`-(540))<0.1 AND NOT EXISTS(SELECT 1 FROM `game_event_creature` g WHERE g.`guid`=`creature`.`guid` AND g.`eventEntry`=50);
SET @BB_C_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) SELECT 28052,0,@BB_C_GUID,0,0,0,0,0,1,0,0,-14443,526,23.0,0,2.0,0,0,0,300,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` WHERE `id`=28052 AND `map`=0 AND ABS(`position_x`-(-14443))<0.1 AND ABS(`position_y`-(526))<0.1);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) SELECT 50,`guid` FROM `creature` WHERE `id`=28052 AND `map`=0 AND ABS(`position_x`-(-14443))<0.1 AND ABS(`position_y`-(526))<0.1 AND NOT EXISTS(SELECT 1 FROM `game_event_creature` g WHERE g.`guid`=`creature`.`guid` AND g.`eventEntry`=50);
SET @BB_C_GUID=(SELECT COALESCE(MAX(`guid`),0)+1 FROM `creature`);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) SELECT 28052,0,@BB_C_GUID,0,0,0,0,0,1,0,0,-14448,528,22.0,0,1.0,0,0,0,300,0 WHERE NOT EXISTS(SELECT 1 FROM `creature` WHERE `id`=28052 AND `map`=0 AND ABS(`position_x`-(-14448))<0.1 AND ABS(`position_y`-(528))<0.1);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) SELECT 50,`guid` FROM `creature` WHERE `id`=28052 AND `map`=0 AND ABS(`position_x`-(-14448))<0.1 AND ABS(`position_y`-(528))<0.1 AND NOT EXISTS(SELECT 1 FROM `game_event_creature` g WHERE g.`guid`=`creature`.`guid` AND g.`eventEntry`=50);

-- Complete missing player-facing handoffs with original concise text.
UPDATE `quest_template` SET `RequestItemsText`='Bring forty pieces of silk cloth and four measures of red dye if you want to make amends.' WHERE `Id`=9259;
UPDATE `quest_template` SET `RequestItemsText`='Have you brought the replacement head and the hat?',`OfferRewardText`='That will do nicely. Take this disguised head back to Yancey.' WHERE `Id`=26630;
UPDATE `quest_template` SET `OfferRewardText`='Good work. Shaky can get back to his job.' WHERE `Id`=26593;
UPDATE `quest_template` SET `OfferRewardText`='You handled that well. I have another collection job for you.' WHERE `Id`=26594;
UPDATE `quest_template` SET `RequestItemsText`='Have you collected all three valuables?',`OfferRewardText`='All three debts collected. Here is your payment.' WHERE `Id`=26595;
