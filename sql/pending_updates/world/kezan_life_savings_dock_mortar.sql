-- Implement the retail Life Savings dock boarding mortar.
START TRANSACTION;
UPDATE `gameobject_template` SET `ScriptName`='go_kezan_savings_boarding_mortar',`size`=2 WHERE `entry`=207355;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
VALUES (9004304,207355,648,1,384,0,-7880.947754,1827.925415,4.155282,0.349065,0,0,0.173648,0.984808,120,255,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);
-- The jump ends on the yacht deck, separately from Sassy's road spline.
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`)
VALUES (92633,0,648,-7849.336914,1841.154541,7.607842,1.5)
ON DUPLICATE KEY UPDATE `target_map`=VALUES(`target_map`),`target_position_x`=VALUES(`target_position_x`),`target_position_y`=VALUES(`target_position_y`),`target_position_z`=VALUES(`target_position_z`),`target_orientation`=VALUES(`target_orientation`);
COMMIT;
