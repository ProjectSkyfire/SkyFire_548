-- Blackrock Drake Riders patrol above Render's Valley.
-- https://www.wowhead.com/mop-classic/npc=43533/blackrock-drake-rider
UPDATE `creature_template` SET `InhabitType` = 4 WHERE `entry` = 43533;

-- Give stationary riders a local flight patrol. Preserve authored paths and formations.
UPDATE `creature` c
SET c.`MovementType` = 1, c.`spawndist` = 15, c.`currentwaypoint` = 0
WHERE c.`id` = 43533 AND c.`map` = 0 AND c.`MovementType` = 0 AND c.`spawndist` = 0
    AND NOT EXISTS (SELECT 1 FROM `creature_addon` a WHERE a.`guid` = c.`guid` AND a.`path_id` <> 0)
    AND NOT EXISTS (SELECT 1 FROM `creature_template_addon` a WHERE a.`entry` = c.`id` AND a.`path_id` <> 0)
    AND NOT EXISTS (SELECT 1 FROM `creature_formations` f WHERE f.`leaderGUID` = c.`guid` OR f.`memberGUID` = c.`guid`);

-- Lift low spawns above the surrounding terrain; do not lower higher placements.
UPDATE `creature` SET `position_z` = GREATEST(`position_z`, 78.087)
WHERE `id` = 43533 AND `map` = 0 AND ABS(`position_x` + 9620.25) < 0.05 AND ABS(`position_y` + 3068.42) < 0.05;
UPDATE `creature` SET `position_z` = GREATEST(`position_z`, 108.279)
WHERE `id` = 43533 AND `map` = 0 AND ABS(`position_x` + 9821.04) < 0.05 AND ABS(`position_y` + 3157.68) < 0.05;
UPDATE `creature` SET `position_z` = GREATEST(`position_z`, 74.998)
WHERE `id` = 43533 AND `map` = 0 AND ABS(`position_x` + 9773.71) < 0.05 AND ABS(`position_y` + 3222.75) < 0.05;
UPDATE `creature` SET `position_z` = GREATEST(`position_z`, 106.063)
WHERE `id` = 43533 AND `map` = 0 AND ABS(`position_x` + 9804.96) < 0.05 AND ABS(`position_y` + 3242.40) < 0.05;
UPDATE `creature` SET `position_z` = GREATEST(`position_z`, 127.848)
WHERE `id` = 43533 AND `map` = 0 AND ABS(`position_x` + 9743.25) < 0.05 AND ABS(`position_y` + 3271.98) < 0.05;

-- Prisoners of War tracks prisoner rescue, not key collection. Mark the holding pens.
-- https://www.wowhead.com/mop-classic/quest=26646/prisoners-of-war
UPDATE `quest_poi_points` SET `x` = -9528, `y` = -3271
WHERE `questId` = 26646 AND `id` = 0 AND `idx` = 0;
-- The second marker was tied to the same objective; retain one rescue marker and the turn-in marker.
DELETE FROM `quest_poi_points` WHERE `questId` = 26646 AND `id` = 2;
DELETE FROM `quest_poi` WHERE `questId` = 26646 AND `id` = 2;
