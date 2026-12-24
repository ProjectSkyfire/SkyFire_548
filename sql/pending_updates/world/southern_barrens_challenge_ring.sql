-- The spell focus of the Horn of Challenge was never spawned, and Sabersnout was immune to players.
DELETE FROM `gameobject_template` WHERE `entry` = 201732;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `data0`, `data1`, `data3`, `data6`, `AIName`, `ScriptName`, `WDBVerified`) VALUES
(201732, 8, 0, 'Bristleback Challenge Ring', '', '', '', 0, 0, 0.5, 1637, 20, 1, -1, '', '', 15595);
DELETE FROM `gameobject` WHERE `guid` = 1062000;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(1062000, 201732, 1, 1, 0, 0, -1859.55, -1834.33, 90.6126, 0, 0, 0, 0, 1, 120, 100, 1);
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 37513 AND `unit_flags` = 256;
