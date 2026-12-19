-- Kezan opening quest progression, class practice and Hot Rod pickups.
-- https://www.wowhead.com/mop-classic/quest=14071/rolling-with-my-homies
-- https://www.wowhead.com/mop-classic/quest=14069/good-help-is-hard-to-find
-- https://www.wowhead.com/mop-classic/quest=14075/trouble-in-the-mines
-- https://www.wowhead.com/mop-classic/quest=14008/frost-nova
-- https://www.wowhead.com/mop-classic/quest=14012/corruption
-- https://www.wowhead.com/mop-classic/quest=14007/steady-shot
SET NAMES utf8mb4;
START TRANSACTION;
UPDATE `creature_template` SET `VehicleId`=448,`ScriptName`='npc_kezan_hot_rod',`InhabitType`=1 WHERE `entry`=34840;
UPDATE `creature_template` SET `ScriptName`='npc_kezan_homie' WHERE `entry`=34890;
UPDATE `creature_template` SET `ScriptName`='npc_kezan_homie' WHERE `entry`=34892;
UPDATE `creature_template` SET `ScriptName`='npc_kezan_homie' WHERE `entry`=34954;
UPDATE `creature_template` SET `npcflag`=0,`ScriptName`='npc_kezan_homie' WHERE `entry`=34957;
UPDATE `creature_template` SET `npcflag`=0,`ScriptName`='npc_kezan_homie' WHERE `entry`=34958;
UPDATE `creature_template` SET `npcflag`=0,`ScriptName`='npc_kezan_homie' WHERE `entry`=34959;
UPDATE `creature_template` SET `ScriptName`='npc_kezan_training_dummy' WHERE `entry`=48304;
UPDATE `quest_template` SET `Details`='Experience will teach you new tricks, $N. Reach level 3, learn Steady Shot, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Steady Shot, then use it on a Training Dummy 3 times.' WHERE `Id`=14007;
UPDATE `quest_template` SET `Title`='Frost Nova',`Details`='Experience will teach you new tricks, $N. Reach level 3, learn Frost Nova, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Frost Nova, then use it on a Training Dummy 2 times.' WHERE `Id`=14008;
UPDATE `quest_template` SET `Title`='Shadow Word: Pain',`Details`='Experience will teach you new tricks, $N. Reach level 3, learn Shadow Word: Pain, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Shadow Word: Pain, then use it on a Training Dummy 3 times.' WHERE `Id`=14009;
UPDATE `quest_template` SET `Details`='Experience will teach you new tricks, $N. Reach level 3, learn Eviscerate, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Eviscerate, then use it on a Training Dummy 3 times.' WHERE `Id`=14010;
UPDATE `quest_template` SET `Details`='Experience will teach you new tricks, $N. Reach level 3, learn Primal Strike, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Primal Strike, then use it on a Training Dummy 2 times.' WHERE `Id`=14011;
UPDATE `quest_template` SET `Title`='Corruption',`Details`='Experience will teach you new tricks, $N. Reach level 3, learn Corruption, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Corruption, then use it on a Training Dummy 3 times.' WHERE `Id`=14012;
UPDATE `quest_template` SET `Details`='Experience will teach you new tricks, $N. Reach level 3, learn Charge, and practice it on the training dummies outside KTC Headquarters.',`MinLevel`=2,`Objectives`='Reach level 3 to learn Charge, then use it on a Training Dummy 1 time.',`RequiredRaces`=256 WHERE `Id`=14013;
UPDATE `quest_template` SET `PrevQuestId`=14138,`ExclusiveGroup`=-25473 WHERE `Id`=14069;
UPDATE `quest_template` SET `PrevQuestId`=14138,`ExclusiveGroup`=-25473 WHERE `Id`=14075;
UPDATE `quest_template` SET `PrevQuestId`=14109 WHERE `Id`=14113;
UPDATE `quest_template` SET `PrevQuestId`=14110 WHERE `Id`=14153;
UPDATE `quest_template` SET `PrevQuestId`=28414 WHERE `Id`=24520;
UPDATE `quest_template` SET `PrevQuestId`=14069 WHERE `Id`=25473;
UPDATE `quest_template` SET `PrevQuestId`=14071 WHERE `Id`=26711;
UPDATE `quest_template` SET `PrevQuestId`=14071 WHERE `Id`=26712;
UPDATE `quest_template` SET `PrevQuestId`=14071,`RequiredRaces`=256 WHERE `Id`=28607;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Charge' WHERE `id`=264653;
UPDATE `quest_objective` SET `description`='Practice Charge' WHERE `id`=264654;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Eviscerate' WHERE `id`=264733;
UPDATE `quest_objective` SET `description`='Practice Eviscerate' WHERE `id`=264734;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Primal Strike' WHERE `id`=265028;
UPDATE `quest_objective` SET `description`='Practice Primal Strike' WHERE `id`=265029;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Frost Nova' WHERE `id`=265035;
UPDATE `quest_objective` SET `description`='Practice Frost Nova' WHERE `id`=265036;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Steady Shot' WHERE `id`=265551;
UPDATE `quest_objective` SET `description`='Practice Steady Shot' WHERE `id`=265552;
UPDATE `quest_objective` SET `description`='Practice Shadow Word: Pain' WHERE `id`=265974;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Shadow Word: Pain' WHERE `id`=265975;
UPDATE `quest_objective` SET `description`='Reach level 3 and learn Corruption' WHERE `id`=266481;
UPDATE `quest_objective` SET `description`='Practice Corruption' WHERE `id`=266482;
DELETE FROM `creature` WHERE guid=9003701;
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) VALUES
(34892,648,9003701,0,0,0,0,0,1,0.0,0,-8037.25,1492.3299560546875,10.100000381469727,0,3.140000104904175,0,0,0,120,0);
DELETE FROM `spell_script_names` WHERE spell_id=66393 AND ScriptName='spell_kezan_hot_rod_key';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(66393,'spell_kezan_hot_rod_key');
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=19 AND SourceGroup=0 AND SourceId=0 AND SourceEntry IN(26711,26712,28607);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,26711,0,0,20,0,1,0,0,0,0,0,'','Off to the Bank - female goblin branch'),
(19,0,26712,0,0,20,0,0,0,0,0,0,0,'','Off to the Bank - male goblin branch'),
(19,0,28607,0,0,2,0,46856,1,1,1,0,0,'','Replacement keys - only while missing the keys'),
(19,0,28607,0,0,8,0,14126,0,0,1,0,0,'','Replacement keys - unavailable after leaving Kezan');
COMMIT;
