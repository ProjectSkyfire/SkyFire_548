-- Northshire Stormwind Royal Guards: two independent walking patrols.
-- Restore the existing abbey and entrance-road routes on dedicated spawn paths.
-- Keep the road squad and all other royal-guard spawns unchanged.

-- Remove four surplus Northshire spawns; no quest, event, pool or formation links.
DELETE a FROM `creature_addon` a JOIN `creature` c ON c.`guid`=a.`guid`
WHERE c.`guid` IN (168229,168230,168241,168293) AND c.`id`=42218 AND c.`map`=0;
DELETE FROM `creature` WHERE `guid` IN (168229,168230,168241,168293) AND `id`=42218 AND `map`=0;

UPDATE `creature` SET `position_x`=-9046.59,`position_y`=-44.5084,`position_z`=88.3257,`orientation`=4.21,
`MovementType`=2,`spawndist`=0,`currentwaypoint`=0 WHERE `guid`=168228 AND `id`=42218 AND `map`=0;
UPDATE `creature` SET `position_x`=-8914.44,`position_y`=-134.267,`position_z`=80.5523,`orientation`=2.08,
`MovementType`=2,`spawndist`=0,`currentwaypoint`=0 WHERE `guid`=168290 AND `id`=42218 AND `map`=0;

INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`)
SELECT `guid`,`guid`*10,0,0,257,0,NULL FROM `creature`
WHERE `guid` IN (168228,168290) AND `id`=42218 AND `map`=0
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=0;

DELETE FROM `waypoint_data` WHERE `id` IN (1682280,1682900);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(1682280,1,-9046.59,-44.5084,88.3257,0,5000,0,0,100,0),
(1682280,2,-9045.98,-45.6109,88.3339,0,0,0,0,100,0),
(1682280,3,-9047.29,-64.7357,88.1524,0,0,0,0,100,0),
(1682280,4,-9051.67,-85.2283,87.9945,0,0,0,0,100,0),
(1682280,5,-9047.51,-95.4991,88.0617,0,0,0,0,100,0),
(1682280,6,-9038.42,-101.492,87.8292,0,0,0,0,100,0),
(1682280,7,-9024.62,-99.5087,87.3663,0,0,0,0,100,0),
(1682280,8,-9014.03,-90.8275,86.5583,0,0,0,0,100,0),
(1682280,9,-9007.82,-81.7907,86.5163,0,5000,0,0,100,0),
(1682280,10,-9007.71,-83.3018,86.4547,0,0,0,0,100,0),
(1682280,11,-9020.23,-96.9268,87.0642,0,0,0,0,100,0),
(1682280,12,-9033.46,-101.873,87.6565,0,0,0,0,100,0),
(1682280,13,-9046.43,-97.6303,88.0535,0,0,0,0,100,0),
(1682280,14,-9052.59,-87.2147,87.8695,0,0,0,0,100,0),
(1682280,15,-9048.03,-68.7054,88.1515,0,0,0,0,100,0),
(1682900,1,-8914.44,-134.267,80.5523,0,5000,0,0,100,0),
(1682900,2,-8921.8,-121.057,81.962,0,0,0,0,100,0),
(1682900,3,-8932.9,-114.652,82.4362,0,0,0,0,100,0),
(1682900,4,-8947.06,-113.21,83.0228,0,0,0,0,100,0),
(1682900,5,-8964.19,-114.238,83.7183,0,0,0,0,100,0),
(1682900,6,-8976.26,-109.085,84.6736,0,0,0,0,100,0),
(1682900,7,-8989.31,-96.0243,85.6242,0,0,0,0,100,0),
(1682900,8,-9000.05,-86.4857,85.9138,0,5000,0,0,100,0),
(1682900,9,-9001.55,-85.8043,86.0765,0,0,0,0,100,0),
(1682900,10,-8986.24,-97.898,85.5648,0,0,0,0,100,0),
(1682900,11,-8971.42,-112.1,84.2642,0,0,0,0,100,0),
(1682900,12,-8942.22,-112.959,82.776,0,0,0,0,100,0),
(1682900,13,-8928.58,-115.237,82.5678,0,0,0,0,100,0),
(1682900,14,-8916.61,-129.436,80.9612,0,0,0,0,100,0);
