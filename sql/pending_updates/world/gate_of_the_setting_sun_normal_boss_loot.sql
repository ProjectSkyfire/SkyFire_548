-- Saboteur Kip'tilak: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56906 AND `item` IN (80920, 80921, 80934, 81090, 81095, 81104, 81190, 81191);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56906, 80920, 0, 1, 1, 1, 1),
(56906, 80921, 0, 1, 1, 1, 1),
(56906, 80934, 0, 1, 1, 1, 1);

-- Striker Ga'dok: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56589 AND `item` IN (80922, 80923, 80924, 81085, 81098, 81111, 81192, 81229);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56589, 80922, 0, 1, 1, 1, 1),
(56589, 80923, 0, 1, 1, 1, 1),
(56589, 80924, 0, 1, 1, 1, 1);

-- Commander Ri'mok: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56636 AND `item` IN (80925, 80926, 80933, 81088, 81105, 81106, 81230, 81232);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56636, 80925, 0, 1, 1, 1, 1),
(56636, 80926, 0, 1, 1, 1, 1),
(56636, 80933, 0, 1, 1, 1, 1);

-- Raigonn: two of the 6 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56877 AND `item` IN (80927, 80928, 80929, 80930, 80931, 80932, 81091, 81094, 81097, 81100, 81109, 81112, 81233, 81234, 81235, 81236, 87546);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56877, 80927, 100, 1, 0, -56877, 2);
DELETE FROM `reference_loot_template` WHERE `entry`=56877;
INSERT INTO `reference_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56877, 80927, 0, 1, 1, 1, 1),
(56877, 80928, 0, 1, 1, 1, 1),
(56877, 80929, 0, 1, 1, 1, 1),
(56877, 80930, 0, 1, 1, 1, 1),
(56877, 80931, 0, 1, 1, 1, 1),
(56877, 80932, 0, 1, 1, 1, 1);
