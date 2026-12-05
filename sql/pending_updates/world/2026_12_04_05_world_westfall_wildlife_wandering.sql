-- Implement local random wandering for Goretusks and Young Fleshrippers in Westfall.
-- Three yards matches the reference random movers; preserve any assigned waypoint route.
UPDATE `creature` c SET c.`MovementType`=1, c.`spawndist`=3, c.`currentwaypoint`=0
WHERE c.`id` IN (157,199) AND c.`map`=0 AND c.`MovementType`=0 AND c.`spawndist`=0
AND c.`position_x` BETWEEN -11000 AND -9600 AND c.`position_y` BETWEEN 800 AND 2000
AND NOT EXISTS (SELECT 1 FROM `creature_addon` a WHERE a.`guid`=c.`guid` AND a.`path_id`<>0);
