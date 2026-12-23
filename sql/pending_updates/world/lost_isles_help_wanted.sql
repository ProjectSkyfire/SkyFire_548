-- Implement Help Wanted turn-in visibility and Sassy's acceptance directions.
-- Original retail capture keeps quest 14248 and Dampwick in phase 170.
-- https://www.wowhead.com/mop-classic/quest=14248/help-wanted
-- https://www.youtube.com/watch?v=j0zuwiPt83o
START TRANSACTION;
UPDATE `creature` SET `phaseId`=170 WHERE `guid`=8186106 AND `id`=35769 AND `map`=648;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=35650;
DELETE FROM `smart_scripts` WHERE `entryorguid`=35650 AND `source_type`=0 AND `id`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35650,0,0,0,19,0,100,0,14248,0,0,0,0,1,0,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,CONVERT(X'536173737920486172647772656e6368202d2048656c702057616e746564206163636570746564202d2044697265637420706c6179657220746f2044616d707769636b' USING utf8mb4));
DELETE FROM `creature_text` WHERE `entry`=35650 AND `groupid`=0 AND `id`=0;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(35650,0,0,CONVERT(X'44616d707769636b277320617420746865206361766520656e7472616e6365206a75737420746f2074686520736f757468656173742e' USING utf8mb4),12,0,100.0,0,0,0,CONVERT(X'536173737920486172647772656e6368202d2048656c702057616e74656420646972656374696f6e733b206f726967696e616c2072657461696c2063617074757265' USING utf8mb4));
COMMIT;
