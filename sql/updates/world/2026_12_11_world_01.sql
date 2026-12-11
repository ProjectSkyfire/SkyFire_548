-- Remove overlapping Blackrock Holding Pens used by Prisoners of War.
-- https://www.wowhead.com/mop-classic/quest=26646/prisoners-of-war
-- Preserve separate phases and any spawns assigned to events or pools.
DELETE duplicate
FROM `gameobject` duplicate
INNER JOIN `gameobject` original
    ON original.`guid` < duplicate.`guid`
    AND original.`id` = duplicate.`id`
    AND original.`map` = duplicate.`map`
    AND original.`spawnMask` = duplicate.`spawnMask`
    AND original.`phaseId` = duplicate.`phaseId`
    AND original.`phaseGroup` = duplicate.`phaseGroup`
    AND original.`position_x` = duplicate.`position_x`
    AND original.`position_y` = duplicate.`position_y`
    AND original.`position_z` = duplicate.`position_z`
    AND original.`orientation` = duplicate.`orientation`
    AND original.`rotation0` = duplicate.`rotation0`
    AND original.`rotation1` = duplicate.`rotation1`
    AND original.`rotation2` = duplicate.`rotation2`
    AND original.`rotation3` = duplicate.`rotation3`
    AND original.`spawntimesecs` = duplicate.`spawntimesecs`
    AND original.`animprogress` = duplicate.`animprogress`
    AND original.`state` = duplicate.`state`
LEFT JOIN `game_event_gameobject` duplicate_event ON duplicate_event.`guid` = duplicate.`guid`
LEFT JOIN `game_event_gameobject` original_event ON original_event.`guid` = original.`guid`
LEFT JOIN `pool_gameobject` duplicate_pool ON duplicate_pool.`guid` = duplicate.`guid`
LEFT JOIN `pool_gameobject` original_pool ON original_pool.`guid` = original.`guid`
WHERE duplicate.`id` IN (204435, 204441, 204442)
    AND duplicate.`map` = 0
    AND duplicate_event.`guid` IS NULL AND original_event.`guid` IS NULL
    AND duplicate_pool.`guid` IS NULL AND original_pool.`guid` IS NULL;
