-- Remove exact overlapping Darkmoon Faire Mystic Mage copies while retaining
-- the existing city spawns and their Darkmoon Faire event membership.
CREATE TEMPORARY TABLE `darkmoon_duplicate_mages` (`guid` INT UNSIGNED PRIMARY KEY);
INSERT INTO `darkmoon_duplicate_mages` (`guid`)
SELECT duplicate.`guid`
FROM `creature` AS duplicate
JOIN (
    SELECT 8200006 AS duplicate_guid, 143527 AS original_guid UNION ALL
    SELECT 8200007, 30590 UNION ALL
    SELECT 8200008, 31036 UNION ALL
    SELECT 8200009, 139417 UNION ALL
    SELECT 8200013, 535
) AS pairs ON pairs.duplicate_guid = duplicate.`guid`
JOIN `creature` AS original ON original.`guid` = pairs.original_guid
WHERE duplicate.`id` = 54334 AND original.`id` = duplicate.`id`
  AND duplicate.`map` = original.`map`
  AND duplicate.`position_x` = original.`position_x`
  AND duplicate.`position_y` = original.`position_y`
  AND duplicate.`position_z` = original.`position_z`
  AND duplicate.`orientation` = original.`orientation`
  AND duplicate.`spawnMask` = original.`spawnMask`
  AND duplicate.`phaseId` = original.`phaseId`
  AND duplicate.`phaseGroup` = original.`phaseGroup`;

DELETE event_spawn FROM `game_event_creature` AS event_spawn
JOIN `darkmoon_duplicate_mages` AS duplicate ON duplicate.`guid` = event_spawn.`guid`;
DELETE addon FROM `creature_addon` AS addon
JOIN `darkmoon_duplicate_mages` AS duplicate ON duplicate.`guid` = addon.`guid`;
DELETE spawn FROM `creature` AS spawn
JOIN `darkmoon_duplicate_mages` AS duplicate ON duplicate.`guid` = spawn.`guid`;
DROP TEMPORARY TABLE `darkmoon_duplicate_mages`;
