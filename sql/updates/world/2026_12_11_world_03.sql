-- Restore the spell focus required by Plant Seaforium at both sabotage targets.
-- https://www.wowhead.com/mop-classic/quest=26651/to-win-a-war-you-gotta-become-war
-- Focus distances are stored as diameters: 20 gives the ability its 10-yard range.
INSERT IGNORE INTO `gameobject_template`
    (`entry`, `type`, `displayId`, `name`, `data0`, `data1`, `data3`, `data4`)
VALUES (9001676, 8, 0, 'Blackrock Seaforium Planting Focus', 1676, 20, 1, 26651);

SET @RedridgeFocusGuid := (SELECT COALESCE(MAX(`guid`), 0) FROM `gameobject`);
INSERT INTO `gameobject`
    (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`,
     `position_x`, `position_y`, `position_z`, `orientation`,
     `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`)
SELECT @RedridgeFocusGuid + ROW_NUMBER() OVER (ORDER BY c.`guid`), 9001676,
    c.`map`, c.`spawnMask`, c.`phaseId`, c.`phaseGroup`,
    c.`position_x`, c.`position_y`, c.`position_z`, 0,
    0, 0, 0, 1, 120, 255, 1
FROM `creature` c
WHERE c.`id` IN (43589, 43590) AND c.`map` = 0
    AND NOT EXISTS (SELECT 1 FROM `gameobject` g
        WHERE g.`id` = 9001676 AND g.`map` = c.`map`
        AND g.`phaseId` = c.`phaseId` AND g.`phaseGroup` = c.`phaseGroup`
        AND ABS(g.`position_x` - c.`position_x`) < 0.1
        AND ABS(g.`position_y` - c.`position_y`) < 0.1
        AND ABS(g.`position_z` - c.`position_z`) < 0.1);

-- Keep the tower map marker tied to the tower objective, independently of the hut.
UPDATE `quest_poi` SET `objIndex` = 1 WHERE `questId` = 26651 AND `id` = 2;
