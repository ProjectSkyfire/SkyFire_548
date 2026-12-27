-- Still Good! (29770): retain one Stolen Carrot at each of the six locations.
-- These extra spawns have identical positions, rotations, spawn masks and phases
-- to the retained spawns (88423,88425,88446,88447,88449,88456).
-- A second carrot underneath the depleted one otherwise looks immediately reusable.
DELETE FROM `gameobject`
WHERE `guid` IN (88429,88430,88453,88454,88459,88460,88462,88468,88470)
  AND `id`=209641 AND `map`=860 AND `spawnMask`=1 AND `phaseId`=0 AND `phaseGroup`=0;
