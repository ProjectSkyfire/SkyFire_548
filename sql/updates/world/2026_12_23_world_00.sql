-- Implement the two Villa Mook / Keensnout patrol pairs from retail actor data.
-- Observed walkway segments are traversed in both directions; full retail route parity is unverified.
-- Sniff detection uses five yards and native line of sight, restricted to the active quest.
-- https://www.wowhead.com/mop-classic/quest=14123/waltz-right-in
START TRANSACTION;
DELETE FROM `creature` WHERE guid IN(9003712,9003713,9003714,9003715);
INSERT INTO `creature` (`id`,`map`,`guid`,`curmana`,`modelid`,`npcflag`,`phaseId`,`curhealth`,`spawnMask`,`spawndist`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`unit_flags`,`orientation`,`MovementType`,`dynamicflags`,`equipment_id`,`spawntimesecs`,`currentwaypoint`) VALUES
(35609,648,9003712,0,0,0,0,0,1,0.0,0,-8045.5517578125,1879.1065673828125,52.603912353515625,0,3.0350000858306885,2,0,0,120,0),
(35613,648,9003713,0,0,0,0,0,1,0.0,0,-8065.888671875,1889.700927734375,53.968223571777344,0,2.6610000133514404,0,0,0,120,0),
(35609,648,9003714,0,0,0,0,0,1,0.0,0,-8016.451171875,1930.80224609375,52.487701416015625,0,2.8550000190734863,2,0,0,120,0),
(35613,648,9003715,0,0,0,0,0,1,0.0,0,-8021.34814453125,1930.8787841796875,52.51781463623047,0,3.131999969482422,0,0,0,120,0);
DELETE FROM `creature_addon` WHERE guid IN(9003712,9003713,9003714,9003715);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(9003712,90037120,0,0,1,0,''),
(9003714,90037140,0,0,1,0,'');
DELETE FROM `creature_formations` WHERE leaderGUID IN(9003712,9003714) OR memberGUID IN(9003712,9003713,9003714,9003715);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(9003712,9003712,0.0,0.0,3,0,0),
(9003712,9003713,3.0,90.0,3,0,0),
(9003714,9003714,0.0,0.0,3,0,0),
(9003714,9003715,3.0,90.0,3,0,0);
DELETE FROM `waypoint_data` WHERE id IN(90037120,90037140);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(90037120,1,-8044.556640625,1878.5885009765625,52.603912353515625,0.0,0,0,0,100,0),
(90037120,2,-8058.744140625,1885.9794921875,53.228912353515625,0.0,0,0,0,100,0),
(90037120,3,-8064.951171875,1889.212890625,53.853912353515625,0.0,0,0,0,100,0),
(90037120,4,-8068.939453125,1891.2899169921875,54.34016036987305,0.0,0,0,0,100,0),
(90037120,5,-8064.951171875,1889.212890625,53.853912353515625,0.0,0,0,0,100,0),
(90037120,6,-8058.744140625,1885.9794921875,53.228912353515625,0.0,0,0,0,100,0),
(90037140,1,-8013.19140625,1930.10888671875,52.504302978515625,0.0,0,0,0,100,0),
(90037140,2,-8015.32666015625,1930.78466796875,52.486053466796875,0.0,0,0,0,100,0),
(90037140,3,-8037.38720703125,1931.12939453125,52.603912353515625,0.0,0,0,0,100,0),
(90037140,4,-8015.32666015625,1930.78466796875,52.486053466796875,0.0,0,0,0,100,0);
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN(35609,35613);
DELETE FROM `smart_scripts` WHERE source_type=0 AND entryorguid IN(35609,35613);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35609,0,0,0,25,0,100,0,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,'Villa patrol Mook - Reset - Passive until an uncovered quest player is seen'),
(35609,0,1,0,10,0,100,0,0,15,1000,1000,1,49,0,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,'Villa patrol Mook - Uncovered quest player in line of sight - Attack'),
(35613,0,0,0,25,0,100,0,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,'Keensnout Potbelly - Reset - Passive until a quest player enters sniff range'),
(35613,0,1,2,10,0,100,0,0,5,1000,1000,1,28,67435,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,'Keensnout Potbelly - Quest player within five yards and line of sight - Expose disguise'),
(35613,0,2,0,61,0,100,0,0,0,0,0,0,49,0,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,'Keensnout Potbelly - After exposing player - Attack and alert formation partner'),
(35613,0,3,0,4,0,100,0,0,0,0,0,0,11,3385,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,'Keensnout Potbelly - Aggro - Boar Charge');
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=22 AND SourceEntry IN(35609,35613) AND SourceId=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,2,35609,0,0,47,0,14123,10,0,0,0,0,'','Villa patrol - Invoker must have Waltz Right In incomplete or complete'),
(22,2,35609,0,0,23,0,4768,0,0,0,0,0,'','Villa patrol - Invoker must remain in Gallywix villa'),
(22,2,35613,0,0,47,0,14123,10,0,0,0,0,'','Villa patrol - Invoker must have Waltz Right In incomplete or complete'),
(22,2,35613,0,0,23,0,4768,0,0,0,0,0,'','Villa patrol - Invoker must remain in Gallywix villa'),
(22,2,35609,0,0,1,0,67435,0,0,1,0,0,'','Villa patrol Mook - Ignore players protected by the Mook cap');
COMMIT;
