-- Black Temple: the Illidari Council summons its four members, but they stood here as static spawns and the summon group was empty.
DELETE FROM `creature_summon_groups` WHERE `summonerId` IN (23426);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`) VALUES
(23426, 0, 1, 22949, 700.739, 302.722, 277.526, 3.10669, 6, 3600000),
(23426, 0, 1, 22950, 700.792, 307.192, 277.526, 3.14159, 6, 3600000),
(23426, 0, 1, 22951, 697.409, 299.377, 277.526, 3.07178, 6, 3600000),
(23426, 0, 1, 22952, 697.495, 310.651, 277.527, 3.1765, 6, 3600000);
DELETE FROM `creature` WHERE `guid` IN (52762, 52763, 52764, 52765);

-- The council room trash respawned with a removed static member; link it to the Illidari Council controller
UPDATE `linked_respawn` SET `linkedGuid` = 52479 WHERE `linkedGuid` = 52762;
