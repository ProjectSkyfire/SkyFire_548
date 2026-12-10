-- Three Corners: Poachers count toward the shared Redridge Gnoll objective.
UPDATE `creature_template` SET `KillCredit1`=423 WHERE `entry`=424 AND `KillCredit1`=0;
-- Remove only the exact overlapping poster copies; retain both distinct locations.
DROP TEMPORARY TABLE IF EXISTS `redridge_original_posters`;
CREATE TEMPORARY TABLE `redridge_original_posters` LIKE `gameobject`;
INSERT INTO `redridge_original_posters` SELECT * FROM `gameobject` WHERE `guid` IN(7222,7224) AND `id`=204344;
DELETE dupe FROM `gameobject` dupe JOIN `redridge_original_posters` original
ON original.`guid`=CASE dupe.`guid` WHEN 40780 THEN 7222 WHEN 40781 THEN 7224 END
AND original.`id`=dupe.`id` AND original.`map`=dupe.`map`
AND original.`phaseId`=dupe.`phaseId` AND original.`phaseGroup`=dupe.`phaseGroup`
AND original.`spawnMask`=dupe.`spawnMask`
AND original.`position_x`=dupe.`position_x` AND original.`position_y`=dupe.`position_y`
AND original.`position_z`=dupe.`position_z` AND original.`orientation`=dupe.`orientation`
WHERE dupe.`guid` IN(40780,40781) AND dupe.`id`=204344;
DROP TEMPORARY TABLE `redridge_original_posters`;
