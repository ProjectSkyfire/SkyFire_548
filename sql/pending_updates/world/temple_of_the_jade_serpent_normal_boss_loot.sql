-- Wise Mari: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56448 AND `item` IN (80860, 80861, 80862, 81072, 81075, 81083, 81123, 81124);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56448, 80860, 0, 1, 1, 1, 1),
(56448, 80861, 0, 1, 1, 1, 1),
(56448, 80862, 0, 1, 1, 1, 1);

-- Liu Flameheart: one of the 3 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56732 AND `item` IN (80866, 80867, 80872, 81067, 81070, 81084, 81127, 81128);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56732, 80866, 0, 1, 1, 1, 1),
(56732, 80867, 0, 1, 1, 1, 1),
(56732, 80872, 0, 1, 1, 1, 1);

-- Sha of Doubt: two of the 6 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=56439 AND `item` IN (80868, 80869, 80870, 80871, 80873, 80874, 81063, 81069, 81071, 81074, 81079, 81082, 81129, 81130, 81131, 81132, 87544);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56439, 80868, 100, 1, 0, -56439, 2);
DELETE FROM `reference_loot_template` WHERE `entry`=56439;
INSERT INTO `reference_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(56439, 80868, 0, 1, 1, 1, 1),
(56439, 80869, 0, 1, 1, 1, 1),
(56439, 80870, 0, 1, 1, 1, 1),
(56439, 80871, 0, 1, 1, 1, 1),
(56439, 80873, 0, 1, 1, 1, 1),
(56439, 80874, 0, 1, 1, 1, 1);
