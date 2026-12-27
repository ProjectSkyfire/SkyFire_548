-- Stronger Than Wood (29771) and Missing Mallet (29768): consumed quest objects
-- disappear after looting and use their existing 120-second spawn timers.
UPDATE `gameobject_template` SET `data3`=1
WHERE `entry` IN (209646,214406) AND `type`=3;

-- These eleven plank spawns are identical to retained rows in the same phase.
-- Keep all fourteen distinct plank locations and the single mallet spawn.
DELETE FROM `gameobject`
WHERE `guid` IN (88505,88506,88507,88511,88513,88515,88516,88519,88520,88522,88524)
  AND `id`=209646 AND `map`=860 AND `spawnMask`=1 AND `phaseId`=0 AND `phaseGroup`=0;
