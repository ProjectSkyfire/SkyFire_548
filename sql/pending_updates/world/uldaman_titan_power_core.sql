-- Titan Power Core (62055), the objective of "It's What's Inside That Counts" (27673) and "We Require More Minerals"
-- (27682), had no drop: the Ancient Stone Keeper in Uldaman drops it for players on the quest.
DELETE FROM `creature_loot_template` WHERE `entry` = 7206 AND `item` = 62055;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(7206, 62055, -100, 1, 0, 1, 1);
