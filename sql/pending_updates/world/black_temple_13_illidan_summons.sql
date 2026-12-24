-- Black Temple: Illidan and Akama summon their helpers, but the summon groups were empty and Akama stood here as a static spawn (removed).
DELETE FROM `creature_summon_groups` WHERE `summonerId` IN (22917, 23089);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`) VALUES
(22917, 0, 1, 23089, 748.521, 236.631, 353.079, 2.37365, 8, 0),
(23089, 0, 1, 23410, 751.456, 311.011, 312.19, 0, 8, 0),
(23089, 0, 1, 23411, 751.644, 297.223, 312.208, 0, 8, 0);
DELETE FROM `creature_addon` WHERE `guid` IN (12776);
DELETE FROM `creature` WHERE `guid` IN (12776);
