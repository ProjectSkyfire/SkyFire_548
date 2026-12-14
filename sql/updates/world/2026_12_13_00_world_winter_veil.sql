-- Winter Veil quests, seasonal spawns, gifts and vendors (5.4.8).
-- Includes the explicitly requested early test-season calendar.
SET NAMES utf8mb4;
DELETE FROM `game_event_creature` WHERE guid IN(9003164,9003165,9003166,9003167,9003168,9003169,9003170,9003171,9003172,9003173,9003174,9003175,9003176,9003177,9003178,9003179,9003180,9003181,9003182,9003183,9003184);
DELETE FROM `game_event_gameobject` WHERE guid IN(9002514,9002515,9002516,9002517,9002518,9002519,9002520,9002521,9002522,9002523,9002524,9002525,9002526,9002527,9002528,9002529,9002530);
DELETE FROM `creature` WHERE id IN(1365,9550,13418,13420,13429,13430,13431,13432,13433,13434,13444,13445,13636,15664,23009,23010,23011,23012,54499,55003);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) VALUES
(13418,1,9003164,0,0,0,0,1,1,0,0,1593.18,-4420.13,14.5816,0,2.46091,0,0,0,120,0),
(13420,1,9003165,0,0,0,0,1,1,0,0,1590.45,-4422.6,14.7726,0,2.18166,0,0,0,120,0),
(13429,0,9003166,0,0,0,0,1,1,0,0,1629.23,218.479,-43.0193,0,2.21657,0,0,0,120,0),
(13430,0,9003167,0,0,0,0,1,1,0,0,1630.85,219.424,-43.0193,0,2.16421,0,0,0,120,0),
(13431,1,9003168,0,0,0,0,1,1,0,0,-1234.51,73.4529,129.591,0,2.80998,0,0,0,120,0),
(13432,1,9003169,0,0,0,0,1,1,0,0,-1232.38,75.3483,129.859,0,2.6529,0,0,0,120,0),
(13433,0,9003170,0,0,0,0,1,1,0,0,-4927.62,-979.135,501.563,0,1.41372,0,0,0,120,0),
(13434,0,9003171,0,0,0,0,1,1,0,0,-4924.1,-979.682,501.555,0,1.23918,0,0,0,120,0),
(23009,530,9003172,0,0,0,0,1,1,0,0,-3952.77,-11654.5,-138.587,0,2.21657,0,0,0,120,0),
(23010,530,9003173,0,0,0,0,1,1,0,0,-3953.78,-11656.2,-138.607,0,2.72271,0,0,0,120,0),
(23011,530,9003174,0,0,0,0,1,1,0,0,9513.9,-7169.18,14.1028,0,0.0023613,0,0,0,120,0),
(23012,530,9003175,0,0,0,0,1,1,0,0,9514.29,-7171.81,14.1117,0,0.0455572,0,0,0,120,0),
(13444,0,9003176,0,0,0,0,1,1,0,0,-4914.54,-975.695,501.537,0,1.95477,0,0,0,120,0),
(13445,1,9003177,0,0,0,0,1,1,0,0,1582.25,-4369.52,20.772,0,4.17134,0,0,0,120,0),
(1365,0,9003178,0,0,0,0,1,1,0,0,-4882.52,-952.796,501.547,0,3.28122,0,0,0,120,0),
(9550,1,9003179,0,0,0,0,1,1,0,0,1663.24,-4393.99,22.4547,0,4.45059,0,0,0,120,0),
(13636,0,9003180,0,0,0,0,1,1,0,0,147.423,-208.914,153.49,0,0.15708,0,0,0,120,0),
(15664,0,9003181,0,0,0,0,1,1,0,0,230.622,-295.328,151.438,0,3.31613,0,0,0,120,0),
(54499,0,9003182,0,0,0,0,1,1,0,0,213.448,-267.297,145.215,0,3.1765,0,0,0,300,0),
(55003,0,9003183,0,0,0,0,1,1,0,0,227.42,-294.53,151.523,0,6.05629,0,0,0,300,0),
(55003,0,9003184,0,0,0,0,1,1,0,0,227.585,-296.625,151.518,0,0.610865,0,0,0,300,0);
DELETE FROM `gameobject` WHERE id IN(180743,180746,180747,180748,180793,187236,209465,209473,209474);
INSERT INTO `gameobject` (`id`,`map`,`guid`,`state`,`phaseId`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawnMask`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`animprogress`,`spawntimesecs`) VALUES
(187236,0,9002514,1,0,0,0,0.346472,-0.93806,1,0,-4919.62,-983.516,501.455,5.57557,0,120),
(180747,0,9002515,1,0,0,0,0.881859,0.471514,1,0,-4919.58,-980.674,501.46,2.15958,0,120),
(187236,1,9002516,1,0,0,0,0,1,1,0,1586.62,-4365.35,20.8749,5.63741,255,120),
(180748,1,9002517,1,0,0,0,0,1,1,0,1584.95,-4362.07,21.2794,0.90757,255,120),
(180748,0,9002518,1,0,0,0,0.788382,0.615186,1,0,-4921.04,-981.624,501.464,1.81635,0,120),
(180793,0,9002519,1,0,0,0,0.760573,0.649253,1,0,-4916.73,-982.109,501.884,1.72839,0,120),
(180793,1,9002520,1,0,0,0,0,1,1,0,1584.34,-4367.93,20.7584,2.72271,255,120),
(180743,0,9002521,1,0,0,0,0.839164,0.543878,1,0,-4915.83,-981.304,501.759,1.99149,0,120),
(180746,1,9002522,1,0,0,0,0,1,1,0,1581.4,-4361.35,20.9021,2.11185,255,120),
(180746,0,9002523,1,0,0,0,0.351401,-0.936225,1,0,-4915.18,-978.104,501.451,5.56505,0,120),
(180747,1,9002524,1,0,0,0,0,1,1,0,1580.95,-4368.02,20.664,0.85521,255,120),
(180743,1,9002525,1,0,0,0,0,1,1,0,1579.14,-4363.66,20.7744,3.03684,255,120),
(209474,0,9002526,1,0,0,0,0,1,1,0,228.846,-297.946,151.239,0,255,120),
(209473,0,9002527,1,0,0,0,-0.66913,0.743145,1,0,227.849,-293.266,151.162,4.81711,255,120),
(209473,0,9002528,1,0,0,0,-0.996917,0.0784662,1,0,233.007,-292.398,150.953,3.29869,255,120),
(209473,0,9002529,1,0,0,0,0.731353,0.681999,1,0,234.031,-297.42,151.2,1.64061,255,120),
(209465,0,9002530,1,0,0,0,0.999657,0.0262017,1,0,227.911,-265.563,147.205,3.08918,255,120);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) VALUES
(2,9003164),
(2,9003165),
(2,9003166),
(2,9003167),
(2,9003168),
(2,9003169),
(2,9003170),
(2,9003171),
(2,9003172),
(2,9003173),
(2,9003174),
(2,9003175),
(2,9003176),
(2,9003177),
(2,9003178),
(2,9003179),
(2,9003180),
(2,9003181),
(2,9003182),
(2,9003183),
(2,9003184);
INSERT INTO `game_event_gameobject` (`eventEntry`,`guid`) VALUES
(52,9002514),
(52,9002515),
(52,9002516),
(52,9002517),
(52,9002518),
(52,9002519),
(52,9002520),
(52,9002521),
(52,9002522),
(52,9002523),
(52,9002524),
(52,9002525),
(2,9002526),
(2,9002527),
(2,9002528),
(2,9002529),
(2,9002530);
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=6961;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=6962;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=6964;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=7021;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7022;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7023;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=7024;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7025;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7042;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7043;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7045;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=7061;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7062;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=7063;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=8746;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=8762;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=8763;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=8799;
UPDATE `quest_template` SET `RequiredRaces`=18875469 WHERE Id=8827;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id=8828;
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE Id IN(6983,6984);
UPDATE `quest_template` SET `RewardItemId1`=93626,`RewardItemCount1`=1 WHERE Id IN(6983,7043);
UPDATE `quest_template` SET `RewardMailTemplateId`=108,`RewardMailDelay`=86400 WHERE Id=6984;
UPDATE `quest_template` SET `RewardMailTemplateId`=117,`RewardMailDelay`=86400 WHERE Id=7045;
UPDATE `quest_template` SET `OfferRewardText`='A small tag on this present reads:$B$BHappy holidays, $N!' WHERE Id=33252;
UPDATE quest_template SET Details=REPLACE(Details,'Ogrimmar','Orgrimmar') WHERE Id=6983;
UPDATE quest_template SET OfferRewardText=REPLACE(OfferRewardText,'public though','public thought') WHERE Id=7061;
DELETE FROM `creature_questender` WHERE quest=7061;
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(36648,7061);
DELETE FROM `gameobject_queststarter` WHERE id=187236;
DELETE FROM `gameobject_questender` WHERE id=187236;
INSERT INTO `gameobject_questender` (`id`,`quest`) VALUES
(187236,33252);
DELETE FROM `game_event_gameobject_quest` WHERE id=187236;
INSERT INTO `game_event_gameobject_quest` (`eventEntry`,`id`,`quest`) VALUES
(52,187236,33252);
DELETE FROM `game_event_seasonal_questrelation` WHERE questId=33252;
INSERT INTO `game_event_seasonal_questrelation` (`eventEntry`,`questId`) VALUES
(52,33252);
DELETE FROM `item_loot_template` WHERE entry IN(21310,21327,34426,43504,46740,67443,70938,73792,90892,93626,104319);
INSERT INTO `item_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(21310,21301,0,1,1,1,1),
(21310,21305,0,1,1,1,1),
(21310,21308,0,1,1,1,1),
(21310,21309,0,1,1,1,1),
(34426,34425,100,1,0,1,1),
(43504,37710,100,1,0,1,1),
(46740,46725,100,1,0,1,1),
(67443,46709,100,1,0,1,1),
(73792,34498,16.6818,1,0,1,1),
(73792,44481,16.5106,1,0,5,5),
(73792,44482,16.5677,1,0,5,5),
(73792,44599,16.8628,1,0,5,5),
(73792,44601,16.6005,1,0,5,5),
(73792,44606,0.034,1,0,1,1),
(73792,45057,0.0085,1,0,1,1),
(73792,46725,3.0843,1,0,1,1),
(73792,54436,0.1141,1,0,1,1),
(73792,54437,5.1874,1,0,1,1),
(73792,54438,5.27,1,0,1,1),
(73792,66540,1.0151,1,0,1,1),
(73792,73797,2.9349,1,0,1,1),
(93626,21215,100,1,0,1,1),
(93626,34498,19,1,0,1,1),
(93626,44482,19,1,0,5,5),
(93626,44599,19,1,0,5,5),
(93626,44601,18,1,0,5,5),
(93626,44481,18,1,0,5,5),
(93626,54437,4,1,0,1,1),
(93626,54438,4,1,0,1,1),
(93626,104317,3,1,0,1,1),
(93626,90888,1.9,1,0,1,1),
(93626,70923,3,1,0,1,1),
(93626,104318,2,1,0,1,1),
(93626,73797,3,1,0,1,1),
(93626,46709,2,1,0,1,1),
(93626,90883,1.9,1,0,1,1),
(93626,34425,2,1,0,1,1),
(93626,37710,2,1,0,1,1),
(93626,46725,2,1,0,1,1),
(93626,93625,1.1,1,0,1,1),
(93626,45057,0.16,1,0,1,1),
(93626,44606,0.11,1,0,1,1),
(93626,54343,0.1,1,0,1,1),
(93626,54436,0.08,1,0,1,1),
(104319,104318,100,1,0,1,1),
(21327,17706,3.0,1,1,1,1),
(21327,17709,3.0,1,1,1,1),
(21327,17720,3.0,1,1,1,1),
(21327,17722,3.0,1,1,1,1),
(21327,17724,3.0,1,1,1,1),
(21327,17725,3.0,1,1,1,1),
(21327,21213,100.0,1,0,5,5),
(21327,21325,100.0,1,0,1,1),
(70938,70923,100,1,0,1,1),
(90892,90883,100,1,0,1,1),
(90892,90888,100,1,0,1,1);
UPDATE `creature_template` SET `minlevel`=93,`maxlevel`=93,`exp`=4,`scale`=1,`mindmg`=550,`maxdmg`=950,`attackpower`=55,`dmg_multiplier`=25,`baseattacktime`=2000,`rangeattacktime`=2000,`unit_class`=1,`unit_flags`=32768,`unit_flags2`=2048,`type`=7,`type_flags`=76,`InhabitType`=3,`HoverHeight`=1,`Health_mod`=40,`Mana_mod`=1,`Armor_mod`=1,`RegenHealth`=1,`mechanic_immune_mask`=617299967,`speed_walk`=3.2,`speed_run`=2.28571,`spell1`=101885,`spell2`=40504,`spell3`=101873,`npc_rank`=1,`faction_A`=14,`faction_H`=14,`AIName`='',`VehicleId`=0,`ModLevel`=0,`ScriptName`='npc_winter_veil_greench' WHERE entry=54499;
UPDATE `creature_template` SET `minlevel`=90,`maxlevel`=90,`exp`=3,`scale`=1,`mindmg`=0,`maxdmg`=0,`attackpower`=0,`dmg_multiplier`=1,`baseattacktime`=2000,`rangeattacktime`=2000,`unit_class`=1,`unit_flags`=33554688,`unit_flags2`=2048,`type`=10,`type_flags`=16778240,`InhabitType`=1,`HoverHeight`=1,`Health_mod`=1,`Mana_mod`=1,`Armor_mod`=1,`RegenHealth`=1,`mechanic_immune_mask`=0,`speed_walk`=1,`speed_run`=1,`spell1`=0,`spell2`=0,`spell3`=0,`npc_rank`=0,`faction_A`=35,`faction_H`=35,`AIName`='',`VehicleId`=0,`ModLevel`=0,`ScriptName`='' WHERE entry=54519;
UPDATE `creature_template` SET `minlevel`=90,`maxlevel`=90,`exp`=3,`scale`=1,`mindmg`=0,`maxdmg`=0,`attackpower`=0,`dmg_multiplier`=1,`baseattacktime`=2000,`rangeattacktime`=2000,`unit_class`=1,`unit_flags`=33554688,`unit_flags2`=32768,`type`=10,`type_flags`=1024,`InhabitType`=1,`HoverHeight`=1,`Health_mod`=10,`Mana_mod`=1,`Armor_mod`=1,`RegenHealth`=1,`mechanic_immune_mask`=0,`speed_walk`=1,`speed_run`=1,`spell1`=101907,`spell2`=0,`spell3`=0,`npc_rank`=0,`faction_A`=14,`faction_H`=14,`AIName`='',`VehicleId`=0,`ModLevel`=0,`ScriptName`='npc_winter_veil_snowman' WHERE entry=54523;
UPDATE `creature_template` SET `minlevel`=90,`maxlevel`=90,`exp`=3,`scale`=1.9,`mindmg`=550,`maxdmg`=950,`attackpower`=36,`dmg_multiplier`=7,`baseattacktime`=2000,`rangeattacktime`=2000,`unit_class`=1,`unit_flags`=33536,`unit_flags2`=2048,`type`=7,`type_flags`=0,`InhabitType`=3,`HoverHeight`=1,`Health_mod`=0.5,`Mana_mod`=1,`Armor_mod`=1,`RegenHealth`=1,`mechanic_immune_mask`=0,`speed_walk`=1,`speed_run`=0.857143,`spell1`=0,`spell2`=0,`spell3`=0,`npc_rank`=0,`faction_A`=14,`faction_H`=14,`AIName`='',`VehicleId`=0,`ModLevel`=0,`ScriptName`='' WHERE entry=55003;
UPDATE `creature_template` SET `gossip_menu_id`=6763,`AIName`='',`ScriptName`='npc_winter_veil_metzen',`faction_A`=35,`faction_H`=35,`npcflag`=1,`unit_flags`=768 WHERE entry=15664;
UPDATE `creature_template` SET `gossip_menu_id`=6768 WHERE entry=13436;
UPDATE `gameobject_template` SET `type`=5,`displayId`=10808,`name`='Greench Stash',`size`=1,`data0`=0,`data1`=0,`data2`=0,`data3`=0,`data4`=0,`data5`=0,`data6`=0,`data7`=0,`data8`=0,`data9`=0,`data10`=0,`data11`=0,`data12`=0,`data13`=0,`data14`=0,`data15`=0,`data16`=0,`data17`=0,`data18`=0,`data19`=0,`data20`=0,`data21`=0,`data22`=0,`data23`=0,`data24`=0,`data25`=0,`data26`=0,`data27`=0,`data28`=0,`data29`=0,`data30`=0,`data31`=0,`flags`=0,`AIName`='',`ScriptName`='' WHERE entry=209465;
UPDATE `gameobject_template` SET `type`=5,`displayId`=10813,`name`='Metzen Cage Segment',`size`=1.2,`data0`=0,`data1`=0,`data2`=0,`data3`=1,`data4`=0,`data5`=0,`data6`=0,`data7`=0,`data8`=0,`data9`=0,`data10`=0,`data11`=0,`data12`=0,`data13`=0,`data14`=0,`data15`=0,`data16`=0,`data17`=0,`data18`=0,`data19`=0,`data20`=0,`data21`=0,`data22`=0,`data23`=0,`data24`=0,`data25`=0,`data26`=0,`data27`=0,`data28`=0,`data29`=0,`data30`=0,`data31`=0,`flags`=0,`AIName`='',`ScriptName`='' WHERE entry=209473;
UPDATE `gameobject_template` SET `type`=5,`displayId`=8380,`name`='Metzen Cage Post',`size`=1.2,`data0`=0,`data1`=0,`data2`=0,`data3`=1,`data4`=0,`data5`=0,`data6`=0,`data7`=0,`data8`=0,`data9`=0,`data10`=0,`data11`=0,`data12`=0,`data13`=0,`data14`=0,`data15`=0,`data16`=0,`data17`=0,`data18`=0,`data19`=0,`data20`=0,`data21`=0,`data22`=0,`data23`=0,`data24`=0,`data25`=0,`data26`=0,`data27`=0,`data28`=0,`data29`=0,`data30`=0,`data31`=0,`flags`=0,`AIName`='',`ScriptName`='' WHERE entry=209474;
UPDATE `gameobject_template` SET `type`=10,`displayId`=7678,`name`='Stolen Treats',`size`=2,`data0`=1691,`data1`=7043,`data2`=0,`data3`=3000,`data4`=0,`data5`=0,`data6`=0,`data7`=0,`data8`=0,`data9`=0,`data10`=102781,`data11`=0,`data12`=0,`data13`=0,`data14`=0,`data15`=0,`data16`=0,`data17`=0,`data18`=0,`data19`=0,`data20`=0,`data21`=0,`data22`=12758,`data23`=1,`data24`=0,`data25`=0,`data26`=0,`data27`=0,`data28`=0,`data29`=0,`data30`=0,`data31`=0,`flags`=0,`AIName`='',`ScriptName`='go_winter_veil_stolen_treats' WHERE entry=209497;
UPDATE `gameobject_template` SET `type`=10,`displayId`=7678,`name`='Stolen Treats',`size`=2,`data0`=1691,`data1`=6983,`data2`=0,`data3`=3000,`data4`=0,`data5`=0,`data6`=0,`data7`=0,`data8`=0,`data9`=0,`data10`=102781,`data11`=0,`data12`=0,`data13`=0,`data14`=0,`data15`=0,`data16`=0,`data17`=0,`data18`=0,`data19`=0,`data20`=0,`data21`=0,`data22`=12758,`data23`=1,`data24`=0,`data25`=0,`data26`=0,`data27`=0,`data28`=0,`data29`=0,`data30`=0,`data31`=0,`flags`=0,`AIName`='',`ScriptName`='go_winter_veil_stolen_treats' WHERE entry=209506;
UPDATE `smart_scripts` SET `target_type`=7 WHERE entryorguid=15760 AND source_type=0 AND id=0;
DELETE FROM `smart_scripts` WHERE entryorguid=15664 AND source_type=0;
DELETE FROM `gossip_menu` WHERE MenuID=21251 AND TextID=12845;
DELETE FROM `gossip_menu` WHERE MenuID=6763;
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES
(6763,8076,0);
DELETE FROM `npc_text` WHERE ID=900513;
INSERT INTO `npc_text` (`ID`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`lang0`,`lang1`,`lang2`,`lang3`,`lang4`,`lang5`,`lang6`,`lang7`,`prob0`,`prob1`,`prob2`,`prob3`,`prob4`,`prob5`,`prob6`,`prob7`,`text0_0`,`text0_1`,`text1_0`,`text1_1`,`text2_0`,`text2_1`,`text3_0`,`text3_1`,`text4_0`,`text4_1`,`text5_0`,`text5_1`,`text6_0`,`text6_1`,`text7_0`,`text7_1`,`WDBVerified`) VALUES
(900513,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'The Greench is defeated! Metzen shakes his antlers, ready to return to Smokywood Pastures.','The Greench is defeated! Metzen shakes his antlers, ready to return to Smokywood Pastures.','','','','','','','','','','','','','','',0);
DELETE FROM `npc_vendor` WHERE (entry IN(13418,13420,13429,13430,13431,13432,13433,13434,13435,13436,23009,23010,23011,23012,23064,23065) AND item IN(70923,21215)) OR (entry IN(29478,29716,52358,52809) AND item IN(104323,104324));
INSERT INTO `npc_vendor` (`entry`,`slot`,`item`,`maxcount`,`incrtime`,`ExtendedCost`,`type`) VALUES
(23064,0,70923,0,0,0,1),
(23012,0,70923,0,0,0,1),
(13435,0,70923,0,0,0,1),
(13429,0,70923,0,0,0,1),
(13420,0,70923,0,0,0,1),
(13432,0,70923,0,0,0,1),
(23010,0,70923,0,0,0,1),
(13433,0,70923,0,0,0,1),
(23065,0,21215,0,0,0,1),
(13430,0,21215,0,0,0,1),
(13436,0,21215,0,0,0,1),
(13434,0,21215,0,0,0,1),
(13431,0,21215,0,0,0,1),
(13418,0,21215,0,0,0,1),
(23011,0,21215,0,0,0,1),
(23009,0,21215,0,0,0,1),
(29478,0,104323,0,0,0,1),
(29478,0,104324,0,0,0,1),
(29716,0,104323,0,0,0,1),
(29716,0,104324,0,0,0,1),
(52358,0,104323,0,0,0,1),
(52358,0,104324,0,0,0,1),
(52809,0,104323,0,0,0,1),
(52809,0,104324,0,0,0,1);
UPDATE `item_template` SET `BuyPrice`=999900,`BuyCount`=5,`SellPrice`=99,`bonding`=0 WHERE entry=21215;
UPDATE `item_template` SET `BuyPrice`=22 WHERE entry=70923;
UPDATE `game_event` SET `start_time`='2026-12-13 00:00:00',`end_time`='2037-12-31 23:59:59',`occurence`=525600,`length`=30240 WHERE eventEntry IN(2,52);
