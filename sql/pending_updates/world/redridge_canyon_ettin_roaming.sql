-- Let idle wild Canyon Ettins roam without changing authored paths or formations.
UPDATE `creature` c SET c.`MovementType`=1,c.`spawndist`=15,c.`currentwaypoint`=0
WHERE c.`id`=43094 AND c.`map`=0 AND c.`MovementType`=0 AND c.`spawndist`=0
AND NOT EXISTS (SELECT 1 FROM `creature_addon` a WHERE a.`guid`=c.`guid` AND a.`path_id`<>0)
AND NOT EXISTS (SELECT 1 FROM `creature_template_addon` a WHERE a.`entry`=c.`id` AND a.`path_id`<>0)
AND NOT EXISTS (SELECT 1 FROM `creature_formations` f WHERE f.`leaderGUID`=c.`guid` OR f.`memberGUID`=c.`guid`);
