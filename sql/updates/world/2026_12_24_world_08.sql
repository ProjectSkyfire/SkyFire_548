-- Implement Shrine of Inner-Light flame cycles and captured cave dialogue.
-- Retail build 18019: 114686 warns about 2400 ms before the five-second
-- 114684 channel, which triggers existing damage spell 114685 each second.
-- Monk proximity warning: spell 92571 plus existing creature_text 60176/0.
-- Li Fei gossip: menu 13050, text 18327, broadcast 53180 in the capture;
-- wording corroborated at https://warcraft.wiki.gg/wiki/Master_Li_Fei.
UPDATE `creature_template` SET `AIName`='SmartAI',`ScriptName`='' WHERE `entry` IN(59626,60176);
UPDATE `creature_template` SET `gossip_menu_id`=13050,`npcflag`=`npcflag`|1 WHERE `entry`=54135;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN(59626,60176) AND `source_type`=0;
INSERT INTO `smart_scripts` (`id`,`link`,`comment`,`target_o`,`target_x`,`target_y`,`target_z`,`event_type`,`action_type`,`entryorguid`,`event_flags`,`source_type`,`target_type`,`event_chance`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_param1`,`target_param2`,`target_param3`,`event_phase_mask`) VALUES
(0,1,'Flame Spout - spawn - remain passive',0,0,0,0,11,8,59626,0,0,1,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0),
(1,0,'Flame Spout - reset - captured shrink',0,0,0,0,61,11,59626,0,0,1,100,0,0,0,0,0,96112,2,0,0,0,0,0,0,0,0),
(2,8,'Flame Spout - independent cycle - clear shrink before warning',0,0,0,0,60,28,59626,0,0,1,100,2000,8000,9000,18000,0,96112,0,0,0,0,0,0,0,0,0),
(8,3,'Flame Spout - captured warning visual',0,0,0,0,61,11,59626,0,0,1,100,0,0,0,0,0,114686,2,0,0,0,0,0,0,0,0),
(3,0,'Flame Spout - warning - wait 2400 ms before fire',0,0,0,0,61,67,59626,0,0,1,100,0,0,0,0,0,5962601,2400,2400,0,0,100,0,0,0,0),
(4,5,'Flame Spout - captured five-second damaging channel',0,0,0,0,59,11,59626,0,0,1,100,5962601,0,0,0,0,114684,0,0,0,0,0,0,0,0,0),
(5,0,'Flame Spout - channel - reset after 5000 ms',0,0,0,0,61,67,59626,0,0,1,100,0,0,0,0,0,5962602,5000,5000,0,0,100,0,0,0,0),
(6,7,'Flame Spout - channel complete - clear warning aura',0,0,0,0,59,28,59626,0,0,1,100,5962602,0,0,0,0,114686,0,0,0,0,0,0,0,0,0),
(7,0,'Flame Spout - channel complete - captured shrink',0,0,0,0,61,11,59626,0,0,1,100,0,0,0,0,0,96112,2,0,0,0,0,0,0,0,0),
(0,1,'Huojin Monk - player approaches - captured warning cooldown aura',0,0,0,0,10,11,60176,0,0,7,100,1,15,1000,1000,1,92571,2,0,0,0,0,0,0,0,0),
(1,0,'Huojin Monk - warn the approaching player about the fire spirit',0,0,0,0,61,1,60176,0,0,7,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=22 AND SourceGroup=1 AND SourceEntry=60176 AND SourceId=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTarget`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`ConditionTypeOrReference`,`ConditionValue1`,`Comment`) VALUES
(22,1,60176,0,0,0,0,0,1,0,0,'',1,92571,'Huojin Monk - warning only when captured cooldown aura is absent'),
(22,1,60176,0,0,0,0,0,0,0,0,'',36,0,'Huojin Monk - only warn living players');
DELETE FROM `gossip_menu` WHERE `MenuID`=13050;
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES
(13050,18327,18019);
DELETE FROM `npc_text` WHERE `ID`=18327;
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`lang0`,`prob0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`lang1`,`prob1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`lang2`,`prob2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`lang3`,`prob3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`lang4`,`prob4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`lang5`,`prob5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`lang6`,`prob6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`lang7`,`prob7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`WDBVerified`) VALUES
(18327,'Through the purity of the fire''s spirit are we cleansed. Through the passion of its being are we driven.','',0,1.0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,'','',0,0,0,0,0,0,0,0,18019);
