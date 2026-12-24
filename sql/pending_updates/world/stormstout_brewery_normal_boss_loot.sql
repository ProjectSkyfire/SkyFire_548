-- Ook-Ook: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56637 AND `item` IN (80892, 80896, 80897, 81061, 81064, 81080, 81133, 81134);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56637, 80892, 0, 1, 1, 1, 1),
(56637, 80896, 0, 1, 1, 1, 1),
(56637, 80897, 0, 1, 1, 1, 1);

-- Hoptallus: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56717 AND `item` IN (80893, 80898, 80899, 81065, 81076, 81077, 81135, 81136);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56717, 80893, 0, 1, 1, 1, 1),
(56717, 80898, 0, 1, 1, 1, 1),
(56717, 80899, 0, 1, 1, 1, 1);
