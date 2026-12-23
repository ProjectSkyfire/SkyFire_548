-- Implement Sassy's Crate from MoP retail data during the 447 quest stage.
-- Captured entry 207759 at (-8424.816406,1322.345459,102.787109); phase 384.
-- Keep earlier quest phases and Sassy's native quest interactions unchanged.
START TRANSACTION;
DELETE FROM `gameobject` WHERE `guid`=9004303 AND `id`=207759 AND `map`=648;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(9004303,207759,648,1,384,0,-8424.816406250,1322.345458984,102.787109375,3.141615629,0,0,1.000000000,-0.000011488,120,255,1);
COMMIT;
