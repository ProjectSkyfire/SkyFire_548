-- Restore Goldmine's mine cart, personal companion, rune progression, and fire-portal return.
-- Creature GUIDs 1127200..1127299; gameobject GUIDs 1126100..1126199.
-- Preserve event ownership, rare pools, and locales.
UPDATE `creature` SET modelid=36783,MovementType=0,spawndist=0 WHERE guid=161023;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_earth_rune',npcflag=3,unit_flags=768 WHERE entry=46671;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_goldmine',npcflag=3 WHERE entry IN(46243,46513);
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_goldmine',npcflag=0,unit_flags=768 WHERE entry=46472;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_goldmine_cart',VehicleId=1193,InhabitType=1,modelid1=24964,npcflag=0,unit_flags=768 WHERE entry=46485;
INSERT INTO `vehicle_template_accessory` (`entry`,`accessory_entry`,`seat_id`,`minion`,`description`,`summontype`,`summontimer`) VALUES
(46485,46472,1,1,'Goldmine riding his mine cart',6,0)
ON DUPLICATE KEY UPDATE `accessory_entry`=VALUES(`accessory_entry`),`seat_id`=VALUES(`seat_id`),`minion`=VALUES(`minion`),`description`=VALUES(`description`),`summontype`=VALUES(`summontype`),`summontimer`=VALUES(`summontimer`);
UPDATE `creature_template` SET AIName='',ScriptName='' WHERE entry=46459;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(46472,0,0,'Ooh, this is gonna be good!',12,0,100.0,1,0,11778,'Initiate Goldmine to Mine Cart'),
(46472,1,0,'Hang on!',12,0,100.0,0,0,11778,'Initiate Goldmine to Mine Cart'),
(46472,2,0,'OH NO!',14,0,100.0,5,0,2929,'Initiate Goldmine to Mine Cart'),
(46472,3,0,'My totems!!!',14,0,100.0,22,0,2929,'Initiate Goldmine to Mine Cart'),
(46472,4,0,'JUMP!!!',14,0,100.0,22,0,11778,'Initiate Goldmine to Mine Cart'),
(46513,0,0,'You destroyed their Earth rune! I bet there are three others. And, I bet they''re all linked to the fire portal in the back.',12,0,100.0,5,0,0,'Initiate Goldmine to Player'),
(46513,1,0,'We better destroy them all. But first, I need to get the shrapnel out of my backside.',12,0,100.0,1,0,0,'Initiate Goldmine to Player'),
(46513,2,0,'Did you get wet? I''m soaked! Okay, what do you want to bet the next rune is attuned to air?',12,0,100.0,5,0,0,'Initiate Goldmine to Player'),
(46513,3,0,'The blast of air totally dried my hair. That gives me a great idea for a spare flying machine engine!',12,0,100.0,0,0,0,'Initiate Goldmine to Player'),
(46513,4,0,'Ahahahaha, that''s the last of their runes! Twilight Suckers, no more elemental power for you!',12,0,100.0,11,0,0,'Initiate Goldmine to Player'),
(46513,5,0,'Wait! What''s that over there?',14,0,100.0,25,0,0,'Initiate Goldmine to Player'),
(46513,6,0,'Magmatooth?! NOOOOOOOO!',14,0,100.0,18,0,11778,'Initiate Goldmine to Player'),
(46513,7,0,'Oh yeah? Um... get him!!!',14,0,100.0,14,0,20702,'Initiate Goldmine to Magmatooth'),
(46513,8,0,'Take this, you ungrateful elemental. After all I''ve done for you!',14,0,100.0,14,0,20702,'Initiate Goldmine to Magmatooth'),
(46513,9,0,'Good riddance, you overblown, halfbaked, bomb ignition wannabe! See if I ever summon YOU again!',14,0,100.0,14,0,20702,'Initiate Goldmine to Magmatooth'),
(46513,10,0,'Okay, let''s get the controller off of him and use the portal to get out of here.',12,0,100.0,273,0,11778,'Initiate Goldmine to Magmatooth')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
UPDATE `gameobject_template` SET type=10,data0=43,data1=27744,data2=0,data3=1,data10=0,data13=1,AIName='',ScriptName='go_twilight_depths_rune' WHERE entry=206312;
UPDATE `gameobject_template` SET type=10,data0=43,data1=27744,data2=0,data3=1,data10=0,data13=1,AIName='',ScriptName='go_twilight_depths_rune' WHERE entry=206313;
UPDATE `gameobject_template` SET type=10,data0=43,data1=27744,data2=0,data3=1,data10=0,data13=1,AIName='',ScriptName='go_twilight_depths_rune' WHERE entry=206314;
UPDATE `gameobject_template` SET type=8,data0=1694,data1=20,AIName='',ScriptName='' WHERE entry=301087;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(1126100,301087,0,1,284,0,-5100.060059,-4356.160156,297.201996,0.0,0.0,0.0,0.0,1.0,120,100,1),
(1126101,301087,0,1,284,0,-5120.339844,-4331.299805,294.257996,0.0,0.0,0.0,0.0,1.0,120,100,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);
UPDATE `creature` SET phaseId=284 WHERE guid=1111098;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(5474,169,'Normal world'),
(5474,284,'Magmatooth after the runes are destroyed')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(86873,'spell_twilight_fire_portal')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(86873,0,0,-5273.22,-4418.14,402.741,2.5748)
ON DUPLICATE KEY UPDATE `effIndex`=VALUES(`effIndex`),`target_map`=VALUES(`target_map`),`target_position_x`=VALUES(`target_position_x`),`target_position_y`=VALUES(`target_position_y`),`target_position_z`=VALUES(`target_position_z`),`target_orientation`=VALUES(`target_orientation`);
DELETE FROM `creature_queststarter` WHERE quest IN(27720,28885,27742,27743,27744,27745,27782,27783);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46243,27720),
(46243,28885),
(46513,27742),
(46513,27743),
(46671,27744),
(46513,27745),
(46243,27782),
(46243,27783)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27720,28885,27742,27743,27744,27745,27782,27783);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46513,27720),
(46513,28885),
(46513,27742),
(46513,27743),
(46513,27744),
(46243,27745),
(45796,27782),
(45675,27783)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46513,27711),
(46513,27712)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=27659,NextQuestId=0,OfferRewardText='Oh no! My weapons and totems! They''re destroyed!!! ',Details='Okay, $n, we need to get to the earth portal at the back of the cave.$B$BI''ve "procured" a ride for us. Why walk when we can ride in style? I hope you don''t mind mine carts.$B$BLet me know when you''re ready.',Objectives='Ride the mine cart with Initiate Goldmine to the end of the line.' WHERE Id=27720;
UPDATE `quest_template` SET PrevQuestId=27659,NextQuestId=0,OfferRewardText='Oh no! My weapons and totems! They''re destroyed!!! ',Details='Okay, $n, we need to get to the earth portal at the back of the cave.$B$BI''ve "procured" a ride for us. Why walk when we can ride in style? I hope you don''t mind mine carts.$B$BLet me know when you''re ready.',Objectives='Ride the mine cart with Initiate Goldmine to the end of the line.' WHERE Id=28885;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText=' Hmm, I don''t think that stuff''s going to sell for much. I better give you your cut right now so you don''t feel ripped off. ',Details='You know, it''s our moral obligation to save all of this Elementium from the shale spiders. Those creepy things eat the stuff!$B$BWhat a waste!$B$BSo, what do you say? 90/10 my way?',Objectives='Collect 6 Elementium Shards.' WHERE Id=27742;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText='They had it coming to them. ',Details='You know, while we''re here, we might as well take care of the Twilight''s Hammer intruders. This place used to be ours, after all!$B$BI''d help, but with my totems and weapons broken, I''m pretty helpless.',Objectives='Slay 12 Twilight''s Hammer cultists, either Depths Overseer or Twilight Miners, within the Elementium Depths.' WHERE Id=27743;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText='That''ll teach ''em to move in on our territory! What''s that over across the way? ',Details='Examining the Twilight Rune of Earth, you can almost feel its power extending further into the Elementium Depths.$B$BIt''s probably connected to other runes. Initiate Goldmine thinks that you should destroy all of them.',Objectives='Destroy the Twilight Rune of Earth, Rune of Water, Rune of Air, and Rune of Fire.' WHERE Id=27744;
UPDATE `quest_template` SET PrevQuestId=27742,NextQuestId=0,OfferRewardText='We survived and all of the portals are now shutdown! You don''t think Magmatooth is going to hold a grudge, do you? ',Details='That''s Magmatooth, my estranged fire elemental. $n, you gotta kill him or he''s gonna kill me!$B$BIt was all just a big misunderstanding. How was I to know he''d be mad about me "borrowing" his heart down in Deepholm? He can''t die... not permanently anyway!$B$BHe''s got the controller to the portal on him for sure. You gotta get the controller and then use it in the Fire portal to take us back to the entrance.',Objectives='Obtain the Fire Portal Controller and use it at the Fire Portal.' WHERE Id=27745;
UPDATE `quest_template` SET PrevQuestId=27745,NextQuestId=0,OfferRewardText='Good, you''re back. We know where Cho''gall''s ultimate weapon is located! ',Details='We''ve had some good times. I''m really sorry to see you go. But, Mathias says he needs you.$B$BHe said it''s urgent!$B$BSo, you want to grab a drink or something after whatever, $g buddy : lady;?',Objectives='Speak with Master Mathias Shaw at the Twilight Citadel in the Twilight Highlands.' WHERE Id=27782;
UPDATE `quest_template` SET PrevQuestId=27745,NextQuestId=0,OfferRewardText='Good, you''re back. It''s about time. We know where Cho''gall''s ultimate weapon is located! ',Details='We''ve had some good times. I''m really sorry to see you go. But, Garona says she needs you.$B$BShe said it''s urgent!$B$BSo, you want to grab a drink or something after whatever, $g buddy : lady;?',Objectives='Speak with Garona Halforcen at the Twilight Citadel in the Twilight Highlands.' WHERE Id=27783;
DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27720,28885,27742,27743,27744,27745,27782,27783)) OR (SourceTypeOrReferenceId=26 AND SourceGroup=284 AND SourceEntry=5474);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27720,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(19,0,27720,0,0,8,0,27659,0,0,0,0,'','Elementium Depths progression'),
(19,0,27720,0,0,8,0,27662,0,0,0,0,'','Elementium Depths progression'),
(20,0,27720,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(20,0,27720,0,0,8,0,27659,0,0,0,0,'','Elementium Depths progression'),
(20,0,27720,0,0,8,0,27662,0,0,0,0,'','Elementium Depths progression'),
(19,0,28885,0,0,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(19,0,28885,0,0,8,0,27659,0,0,0,0,'','Elementium Depths progression'),
(19,0,28885,0,0,8,0,27662,0,0,0,0,'','Elementium Depths progression'),
(20,0,28885,0,0,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(20,0,28885,0,0,8,0,27659,0,0,0,0,'','Elementium Depths progression'),
(20,0,28885,0,0,8,0,27662,0,0,0,0,'','Elementium Depths progression'),
(19,0,27742,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(19,0,27742,0,0,8,0,27720,0,0,0,0,'','Elementium Depths progression'),
(19,0,27742,0,1,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(19,0,27742,0,1,8,0,28885,0,0,0,0,'','Elementium Depths progression'),
(20,0,27742,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(20,0,27742,0,0,8,0,27720,0,0,0,0,'','Elementium Depths progression'),
(20,0,27742,0,1,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(20,0,27742,0,1,8,0,28885,0,0,0,0,'','Elementium Depths progression'),
(19,0,27743,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(19,0,27743,0,0,8,0,27720,0,0,0,0,'','Elementium Depths progression'),
(19,0,27743,0,1,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(19,0,27743,0,1,8,0,28885,0,0,0,0,'','Elementium Depths progression'),
(20,0,27743,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(20,0,27743,0,0,8,0,27720,0,0,0,0,'','Elementium Depths progression'),
(20,0,27743,0,1,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(20,0,27743,0,1,8,0,28885,0,0,0,0,'','Elementium Depths progression'),
(19,0,27744,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(19,0,27744,0,0,8,0,27720,0,0,0,0,'','Elementium Depths progression'),
(19,0,27744,0,1,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(19,0,27744,0,1,8,0,28885,0,0,0,0,'','Elementium Depths progression'),
(20,0,27744,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(20,0,27744,0,0,8,0,27720,0,0,0,0,'','Elementium Depths progression'),
(20,0,27744,0,1,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(20,0,27744,0,1,8,0,28885,0,0,0,0,'','Elementium Depths progression'),
(19,0,27745,0,0,8,0,27742,0,0,0,0,'','Elementium Depths progression'),
(19,0,27745,0,0,8,0,27743,0,0,0,0,'','Elementium Depths progression'),
(19,0,27745,0,0,8,0,27744,0,0,0,0,'','Elementium Depths progression'),
(20,0,27745,0,0,8,0,27742,0,0,0,0,'','Elementium Depths progression'),
(20,0,27745,0,0,8,0,27743,0,0,0,0,'','Elementium Depths progression'),
(20,0,27745,0,0,8,0,27744,0,0,0,0,'','Elementium Depths progression'),
(19,0,27782,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(19,0,27782,0,0,8,0,27745,0,0,0,0,'','Elementium Depths progression'),
(20,0,27782,0,0,6,0,469,0,0,0,0,'','Elementium Depths progression'),
(20,0,27782,0,0,8,0,27745,0,0,0,0,'','Elementium Depths progression'),
(19,0,27783,0,0,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(19,0,27783,0,0,8,0,27745,0,0,0,0,'','Elementium Depths progression'),
(20,0,27783,0,0,6,0,67,0,0,0,0,'','Elementium Depths progression'),
(20,0,27783,0,0,8,0,27745,0,0,0,0,'','Elementium Depths progression'),
(26,284,5474,0,0,28,0,27744,0,0,0,0,'','Runes broken'),
(26,284,5474,0,0,8,0,27745,0,0,1,0,'','Disappear after the return is rewarded'),
(26,284,5474,0,1,8,0,27744,0,0,0,0,'','Runes broken'),
(26,284,5474,0,1,8,0,27745,0,0,1,0,'','Disappear after the return is rewarded'),
(26,284,5474,0,2,9,0,27745,0,0,0,0,'','Runes broken'),
(26,284,5474,0,2,8,0,27745,0,0,1,0,'','Disappear after the return is rewarded'),
(26,284,5474,0,3,28,0,27745,0,0,0,0,'','Runes broken'),
(26,284,5474,0,3,8,0,27745,0,0,1,0,'','Disappear after the return is rewarded')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
