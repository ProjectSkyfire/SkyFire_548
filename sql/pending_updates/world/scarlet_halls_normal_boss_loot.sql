-- Houndmaster Braun: one of the 5 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=59303 AND `item` IN (81563, 81693, 81694, 81695, 81696, 88264, 88265, 88266, 88267, 88268);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(59303, 88264, 0, 1, 1, 1, 1),
(59303, 88265, 0, 1, 1, 1, 1),
(59303, 88266, 0, 1, 1, 1, 1),
(59303, 88267, 0, 1, 1, 1, 1),
(59303, 88268, 0, 1, 1, 1, 1);

-- Armsmaster Harlan: one of the 5 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=58632 AND `item` IN (81568, 81697, 81698, 81699, 81700, 88269, 88270, 88271, 88272, 88273);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(58632, 88269, 0, 1, 1, 1, 1),
(58632, 88270, 0, 1, 1, 1, 1),
(58632, 88271, 0, 1, 1, 1, 1),
(58632, 88272, 0, 1, 1, 1, 1),
(58632, 88273, 0, 1, 1, 1, 1);

-- Flameweaver Koegler: two of the 10 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=59150 AND `item` IN (81564, 81565, 82812, 82813, 82814, 82815, 82816, 82817, 82818, 82819, 87550, 88274, 88275, 88276, 88277, 88278, 88279, 88280, 88281, 88282, 88283);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(59150, 88274, 100, 1, 0, -59150, 2);
DELETE FROM `reference_loot_template` WHERE `entry`=59150;
INSERT INTO `reference_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(59150, 88274, 0, 1, 1, 1, 1),
(59150, 88275, 0, 1, 1, 1, 1),
(59150, 88276, 0, 1, 1, 1, 1),
(59150, 88277, 0, 1, 1, 1, 1),
(59150, 88278, 0, 1, 1, 1, 1),
(59150, 88279, 0, 1, 1, 1, 1),
(59150, 88280, 0, 1, 1, 1, 1),
(59150, 88281, 0, 1, 1, 1, 1),
(59150, 88282, 0, 1, 1, 1, 1),
(59150, 88283, 0, 1, 1, 1, 1);
