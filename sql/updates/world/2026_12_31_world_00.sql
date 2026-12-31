-- Deeprun Tram: keep one Monty and restore Nipsy's captured vendor position.
-- Issue #1482. Retail build 18019, 2014-05-11 Deeprun Tram capture:
-- Monty: packets 24467, 26033, 30787 and 36349 share the settled position
-- (-19.631157, 40.07523, -4.2973638), matching retained spawn 40.
-- Nipsy: packets 24208, 25823, 27410 and 29635 share the position below.
-- His facing varies during interactions; retain the existing spawn orientation.
-- The earlier Nipsy duplicate fix already removed spawn 58; keep spawn 52990.

-- Remove only the overlapping, unphased Monty when the expected keeper exists.
-- Preserve a lone spawn or copies with a different map, phase or spawn mask.
DELETE extra FROM `creature` AS extra
INNER JOIN `creature` AS kept
    ON kept.`guid` = 40 AND kept.`id` = extra.`id`
    AND kept.`map` = extra.`map` AND kept.`spawnMask` = extra.`spawnMask`
    AND kept.`phaseId` = extra.`phaseId` AND kept.`phaseGroup` = extra.`phaseGroup`
WHERE extra.`guid` = 52957 AND extra.`id` = 12997 AND extra.`map` = 369
    AND extra.`spawnMask` = 1 AND extra.`phaseId` = 0 AND extra.`phaseGroup` = 0
    AND POW(extra.`position_x` - kept.`position_x`, 2)
        + POW(extra.`position_y` - kept.`position_y`, 2)
        + POW(extra.`position_z` - kept.`position_z`, 2) < 1;

UPDATE `creature`
SET `position_x` = -17.331713, `position_y` = 2459.992, `position_z` = -4.297684
WHERE `guid` = 52990 AND `id` = 13018 AND `map` = 369
    AND `spawnMask` = 1 AND `phaseId` = 0 AND `phaseGroup` = 0
    AND POW(`position_x` + 17.331713, 2)
        + POW(`position_y` - 2459.992, 2)
        + POW(`position_z` + 4.297684, 2) < 25;
