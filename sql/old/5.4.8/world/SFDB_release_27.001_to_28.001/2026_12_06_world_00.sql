-- Dire Condors already have air-only movement. Give stationary spawns a local flight radius.
-- Keep authored paths and formations intact.
UPDATE `creature` c SET c.`MovementType`=1,c.`spawndist`=10,c.`currentwaypoint`=0
WHERE c.`id`=428 AND c.`map`=0 AND c.`MovementType`=0 AND c.`spawndist`=0
AND NOT EXISTS (SELECT 1 FROM `creature_addon` a WHERE a.`guid`=c.`guid` AND a.`path_id`<>0)
AND NOT EXISTS (SELECT 1 FROM `creature_formations` f WHERE f.`leaderGUID`=c.`guid` OR f.`memberGUID`=c.`guid`);
