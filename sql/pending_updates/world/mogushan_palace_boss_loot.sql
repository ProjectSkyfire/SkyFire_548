-- Gekkan: the loot is in the Ancient Mogu Treasure chest, the creature drops nothing
DELETE FROM `creature_loot_template` WHERE `entry`=61243;
UPDATE `creature_template` SET `lootid`=0 WHERE `entry`=61243;

-- Ancient Mogu Treasure, heroic: it held the normal mode items
DELETE FROM `gameobject_loot_template` WHERE `entry`=214795;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(214795, 81242, 0, 1, 1, 1, 1),
(214795, 81243, 0, 1, 1, 1, 1),
(214795, 81244, 0, 1, 1, 1, 1),
(214795, 81245, 0, 1, 1, 1, 1),
(214795, 81246, 0, 1, 1, 1, 1);

-- Legacy of the Clan Leaders, normal: one normal mode item
DELETE FROM `gameobject_loot_template` WHERE `entry`=214520;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(214520, 85175, 0, 1, 1, 1, 1),
(214520, 85176, 0, 1, 1, 1, 1),
(214520, 85177, 0, 1, 1, 1, 1),
(214520, 85178, 0, 1, 1, 1, 1),
(214520, 85179, 0, 1, 1, 1, 1);

-- Legacy of the Clan Leaders, heroic: one heroic item
DELETE FROM `gameobject_loot_template` WHERE `entry`=214521;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(214521, 81237, 0, 1, 1, 1, 1),
(214521, 81238, 0, 1, 1, 1, 1),
(214521, 81239, 0, 1, 1, 1, 1),
(214521, 81240, 0, 1, 1, 1, 1),
(214521, 81241, 0, 1, 1, 1, 1);

-- Xin the Weaponmaster: two of the 10 normal mode items
DELETE FROM `creature_loot_template` WHERE `entry`=61398 AND `item` IN (81247, 81248, 81249, 81251, 81252, 81253, 81254, 81255, 81256, 81257, 85185, 85186, 85187, 85188, 85189, 85190, 85191, 85192, 85193, 85194, 87542);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(61398, 85185, 100, 1, 0, -61398, 2);
DELETE FROM `reference_loot_template` WHERE `entry`=61398;
INSERT INTO `reference_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(61398, 85185, 0, 1, 1, 1, 1),
(61398, 85186, 0, 1, 1, 1, 1),
(61398, 85187, 0, 1, 1, 1, 1),
(61398, 85188, 0, 1, 1, 1, 1),
(61398, 85189, 0, 1, 1, 1, 1),
(61398, 85190, 0, 1, 1, 1, 1),
(61398, 85191, 0, 1, 1, 1, 1),
(61398, 85192, 0, 1, 1, 1, 1),
(61398, 85193, 0, 1, 1, 1, 1),
(61398, 85194, 0, 1, 1, 1, 1);
