-- A New Fate (31450): captured build-18019 menu 13726 and mainland handoff.
-- Faction choice is permanent; the departure script completes the movie before transfer.
UPDATE `creature_template` SET `npcflag`=`npcflag`|3, `gossip_menu_id`=13726,
`AIName`='', `ScriptName`='npc_wandering_isle_faction_master' WHERE `entry`=56013;
DELETE FROM `gossip_menu` WHERE `MenuID`=13726;
INSERT INTO `gossip_menu` (`MenuID`,`TextID`) VALUES (13726,19723);
DELETE FROM `npc_text` WHERE `ID`=19723;
INSERT INTO `npc_text` (`ID`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`lang0`,`lang1`,`lang2`,`lang3`,`lang4`,`lang5`,`lang6`,`lang7`,`prob0`,`prob1`,`prob2`,`prob3`,`prob4`,`prob5`,`prob6`,`prob7`,`text0_0`,`text0_1`,`text1_0`,`text1_1`,`text2_0`,`text2_1`,`text3_0`,`text3_1`,`text4_0`,`text4_1`,`text5_0`,`text5_1`,`text6_0`,`text6_1`,`text7_0`,`text7_1`,`WDBVerified`) VALUES
(19723,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1.0,0,0,0,0,0,0,0,'There''s a broken world that could use your help, my student. Have you decided who you would like to accompany in your journey?','','','','','','','','','','','','','','','',18019);

-- Dedicated mainland actors must remain visible after the island phases are removed.
UPDATE `creature_template` SET `npcflag`=`npcflag`|2, `AIName`='',
`ScriptName`='npc_wandering_isle_faction_guide' WHERE `entry` IN (60566,60570);
DELETE FROM `creature` WHERE `guid`=9004500 AND `id`=60566;
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) VALUES
(60566,0,9004500,0,0,0,169,0,1,0.0,0,-9061.310546875,433.7604064941406,93.13917541503906,0,0.6489324569702148,0,0,0,120,0);
DELETE FROM `creature` WHERE `guid`=9004501 AND `id`=60570;
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) VALUES
(60570,1,9004501,0,0,0,169,0,1,0.0,0,1364.183349609375,-4373.599609375,26.1299991607666,0,3.140000104904175,0,0,0,120,0);

DELETE FROM `creature_questender` WHERE `quest`=31450 AND `id` IN(60566,60570);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES (60566,31450),(60570,31450);
DELETE FROM `creature_queststarter` WHERE (`id`=60566 AND `quest`=30987) OR (`id`=60570 AND `quest`=31012);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (60566,30987),(60570,31012);
-- The mainland introduction follows the completed faction-choice handoff.
UPDATE `quest_template` SET `PrevQuestId`=31450, `RequiredRaces`=16777216 WHERE `Id`=30987;
UPDATE `quest_template` SET `PrevQuestId`=31450, `RequiredRaces`=33554432 WHERE `Id`=31012;
