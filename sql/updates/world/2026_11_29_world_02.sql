-- Restore Iain at Firebeard Cemetery and the Firestarters beyond the village boundary.
-- Reserved creature GUIDs 1108557..1108561 continue the Firebeard restoration range.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(1108557,46805,0,1,0,0,35270,0,-4199.5,-5467.22,20.5373,4.72984,300,0,0,619920,0,0,0,0,0),
(1108558,46838,0,1,0,0,0,0,-4097.99,-5536.69,46.6689,6.00815,120,0,0,96744,0,0,0,0,0),
(1108559,46838,0,1,0,0,0,0,-4083.49,-5559.82,51.5795,5.02641,120,0,0,96744,0,0,0,0,0),
(1108560,46838,0,1,0,0,0,0,-4060.2,-5585.76,57.9673,3.79256,120,0,0,96744,0,0,0,0,0),
(1108561,46838,0,1,0,0,0,0,-4083.16,-5633.68,38.4067,3.24119,120,0,0,96744,0,0,0,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`MovementType`=VALUES(`MovementType`);

INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1108557,0,0,8,1,0,NULL),
(1108558,0,0,0,1,0,NULL),
(1108559,0,0,0,1,0,NULL),
(1108560,0,0,0,1,0,NULL),
(1108561,0,0,0,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);

INSERT INTO `creature_questender` (`id`,`quest`) VALUES (46805,27806)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET `OfferRewardText`='Greetings, $r. Sent by Keegan?' WHERE `Id`=27806;
