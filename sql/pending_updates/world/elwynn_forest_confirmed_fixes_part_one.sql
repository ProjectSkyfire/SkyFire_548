-- Elwynn Forest confirmed quest, service and ambient fixes (part one).
-- https://www.wowhead.com/mop-classic/quests/eastern-kingdoms/elwynn-forest
-- https://www.wowhead.com/mop-classic/quest=29078/beating-them-back
-- https://www.wowhead.com/mop-classic/quest=26918/the-power-of-the-light
-- https://www.wowhead.com/mop-classic/quest=31143/join-the-battle
-- https://www.wowhead.com/mop-classic/npc=1215/alchemist-mallory
-- https://www.wowhead.com/mop-classic/npc=1651/lee-brown
-- https://www.wowhead.com/mop-classic/npc=63258/bao
-- https://www.wowhead.com/mop-classic/npc=951/brother-paxton
-- https://www.wowhead.com/mop-classic/npc=42937/blackrock-invader
-- https://www.wowhead.com/mop-classic/npc=49874/blackrock-spy
-- https://www.wowhead.com/mop-classic/npc=50039/goblin-assassin
-- https://www.wowhead.com/mop-classic/quest=8649/stormbrow-the-elder
-- https://www.wowhead.com/mop-classic/npc=25898/elwynn-forest-flame-warden
SET NAMES utf8mb4;

-- Ordinary Elwynn quests are available to every Alliance race.
UPDATE `quest_template` SET RequiredRaces=18875469 WHERE Id IN(11,16,35,37,40,45,46,47,52,54,59,60,62,71,76,83,84,85,86,87,88,106,107,111,112,114,123,147,176,239,2158,5545);
-- Human class tutorials and the nonhuman visitor branch must not overlap.
UPDATE `quest_template` SET RequiredRaces=1 WHERE Id IN(3100,3101,3102,3103,3104,3105,26910,26913,26914,26915,26916,26917,26918,26919,28757,28759,28762,28763,28764,28765,28766,28767,28769,28770,28771,28772,28773,28774,28780,28784,28785,28786,28787,28788,28789,28791,28792,28793,28794,28795,28796,28797,28806,28808,28809,28810,28811,28812,28813,28817,28818,28819,28820,28821,28822,28823,31139,31140,31141,31142,31143,31144,31145);
UPDATE `quest_template` SET RequiredRaces=18875468,RequiredClasses=0 WHERE Id IN(29078,29079,29080,29081,29082,29083);
UPDATE `quest_template` SET PrevQuestId=29080 WHERE Id=29082;
UPDATE `quest_template` SET NextQuestId=28789 WHERE Id=26913;
UPDATE `quest_template` SET NextQuestId=28785 WHERE Id=26918;
UPDATE `quest_template` SET NextQuestId=28780 WHERE Id=26917;
UPDATE `quest_template` SET NextQuestId=28787 WHERE Id=26915;
UPDATE `quest_template` SET NextQuestId=28786 WHERE Id=26919;
UPDATE `quest_template` SET NextQuestId=28784 WHERE Id=26916;
UPDATE `quest_template` SET NextQuestId=28788 WHERE Id=26914;
UPDATE `quest_template` SET NextQuestId=31143 WHERE Id=31142;
UPDATE `quest_template` SET PrevQuestId=31142 WHERE Id=31143;
DELETE FROM `creature_queststarter` WHERE id=197 AND quest=31143;
UPDATE `quest_objective` SET description='Practice Corruption' WHERE id=252367 AND questId=26914;
DELETE FROM `creature` WHERE guid BETWEEN 9003198 AND 9003200;
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) VALUES
(1215,0,9003198,0,0,0,0,0,1,0.0,0,-9056.23046875,152.62899780273438,115.11599731445312,0,3.1590499877929688,0,0,0,300,0),
(15565,0,9003199,0,0,0,0,0,1,0.0,0,-9413.26953125,154.28599548339844,57.15480041503906,0,2.146749973297119,0,0,0,300,0),
(25898,0,9003200,0,0,0,0,0,1,0.0,0,-9389.169921875,26.724199295043945,60.13249969482422,0,4.520400047302246,0,0,0,300,0);
DELETE FROM `game_event_creature` WHERE guid IN(9003199,9003200);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) VALUES
(7,9003199),
(1,9003200);
DELETE FROM `npc_trainer` WHERE entry=1651 AND spell=110412;
INSERT INTO `npc_trainer` (`entry`,`spell`,`reqlevel`,`reqskill`,`spellcost`,`reqskillvalue`) VALUES
(1651,110412,1,356,300000,500);
DELETE FROM `gossip_menu` WHERE MenuID=55001;
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES
(55001,68,18414);
DELETE FROM `creature_text` WHERE entry IN(951,42937,49874,50039) AND groupid=0;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42937,0,0,'Beg for life!',12,0,100.0,0,0,0,'Northshire - Combat'),
(42937,0,1,'Blackrock take forest!',12,0,100.0,0,0,0,'Northshire - Combat'),
(42937,0,2,'Eat you!',12,0,100.0,0,0,0,'Northshire - Combat'),
(42937,0,3,'The grapes were VERY TASTY!',12,0,100.0,0,0,0,'Northshire - Combat'),
(49874,0,0,'Beg for life!',12,0,100.0,0,0,0,'Northshire - Combat'),
(49874,0,1,'Blackrock take forest!',12,0,100.0,0,0,0,'Northshire - Combat'),
(49874,0,2,'Eat you!',12,0,100.0,0,0,0,'Northshire - Combat'),
(49874,0,3,'The grapes were VERY TASTY!',12,0,100.0,0,0,0,'Northshire - Combat'),
(50039,0,0,'We''ll kill anybody for the right price!',12,0,100.0,0,0,0,'Northshire - Combat'),
(50039,0,1,'We''re gonna burn this place to the ground!',12,0,100.0,0,0,0,'Northshire - Combat'),
(951,0,0,'Be healed, brother!',12,0,100.0,0,0,0,'Northshire - Healing'),
(951,0,1,'AND I LAY MY HANDS UPON YOU!',12,0,100.0,0,0,0,'Northshire - Healing'),
(951,0,2,'BY THE LIGHT BE RENEWED!',12,0,100.0,0,0,0,'Northshire - Healing'),
(951,0,3,'Let the Holy Light embrace you!',12,0,100.0,0,0,0,'Northshire - Healing');
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=22 AND SourceGroup=2 AND SourceEntry=44548 AND SourceId=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,2,44548,0,0,15,0,2,0,0,0,0,0,'','Paladin training: attacker must be a paladin on quest 26918 with Seal of Command active'),
(22,2,44548,0,0,9,0,26918,0,0,0,0,0,'','Paladin training: attacker must be a paladin on quest 26918 with Seal of Command active'),
(22,2,44548,0,0,1,0,105361,0,0,0,0,0,'','Paladin training: attacker must be a paladin on quest 26918 with Seal of Command active');
UPDATE `creature_template` SET ScriptName='npc_brother_paxton' WHERE entry=951;
UPDATE `smart_scripts` SET event_type=32,event_param1=1,event_param2=2147483647,event_param3=0,event_param4=0,comment='Training Dummy - On Damage with Seal of Command - Paladin Quest Credit' WHERE entryorguid=44548 AND source_type=0 AND id=1;
