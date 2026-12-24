-- Mooncloth and Primal Mooncloth (18560, 26751; focus 883) need the moonwell, Alchemist Stone and Release Imp (17632,
-- 23180; focus 663) need an Alchemy Lab. These spawns were missing.

DELETE FROM `gameobject` WHERE `guid` IN (911524, 911639, 911640)
    AND `id` IN (177281, 187115, 194466);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(911524, 177281, 0, 1, 0, 0, -3179.21, -2756.45, 16.3922, 2.16421, 0, 0, 0.882947, 0.469473, 300, 255, 1),
(911639, 187115, 530, 1, 0, 0, 12848.5, -7011.7, 19.5233, 0.174532, 0, 0, 0.087155, 0.996195, 300, 255, 1),
(911640, 194466, 530, 1, 0, 0, -1737.48, 5632.61, 128.97, 0, 0, 0, 0, 1, 300, 255, 1);
