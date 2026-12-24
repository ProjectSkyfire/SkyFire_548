-- Echeyakee (881): the lair the horn needs.
DELETE FROM `gameobject` WHERE `guid` = 910900;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(910900, 164651, 1, 1, 0, 0, 459.8, -3036, 91.3, 0, 0, 0, 0, 1, 90, 0, 1);
