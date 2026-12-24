-- Altairus dropped Reins of the Drake of the North Wind only on normal: the item was missing from his heroic table.
-- Heroic rate from Wowhead: 95 drops in 11256 heroic kills.

DELETE FROM `creature_loot_template` WHERE `entry` = 43874 AND `item` = 63040;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(43874, 63040, 0.844, 1, 0, 1, 1);
