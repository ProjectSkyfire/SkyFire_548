-- Restore verified Darkshire and Duskwood NPC loot.
-- Drop weights and stack sizes follow the cached MoP Classic listings.
-- Missing coin payouts use the listed average; original min/max ranges remain unverified.
-- Existing quest drops, encounter scripts, skinning and rare equipment pools are preserved.

-- Morbent Fel
-- https://www.wowhead.com/mop-classic/npc=43761
UPDATE `creature_template` SET `lootid`=43761 WHERE `entry`=43761 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=43761;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43761,1205,10.114943,1,0,1,1),
(43761,1210,0.229885,1,0,1,1),
(43761,1747,4.827586,1,0,1,1),
(43761,1748,0.229885,1,0,1,1),
(43761,1749,0.229885,1,0,1,1),
(43761,1750,0.229885,1,0,1,1),
(43761,1753,1.839080,1,0,1,1),
(43761,1774,0.689655,1,0,1,1),
(43761,1798,0.229885,1,0,1,1),
(43761,1801,4.597701,1,0,1,1),
(43761,1818,6.666667,1,0,1,1),
(43761,1821,0.689655,1,0,1,1),
(43761,2219,0.689655,1,0,1,1),
(43761,2220,1.609195,1,0,1,1),
(43761,2256,0.229885,1,0,1,1),
(43761,2589,22.758621,1,0,2,5),
(43761,2592,35.172414,1,0,2,4),
(43761,2794,0.229885,1,0,1,1),
(43761,3385,0.229885,1,0,1,1),
(43761,4036,0.229885,1,0,1,1),
(43761,4306,0.229885,1,0,1,1),
(43761,4606,25.517241,1,0,1,1),
(43761,6584,0.229885,1,0,1,1),
(43761,9805,0.459770,1,0,1,1),
(43761,11995,4.367816,1,0,1,1),
(43761,15224,5.517241,1,0,1,1),
(43761,15269,0.229885,1,0,1,1);

-- Buried Corpse
-- https://www.wowhead.com/mop-classic/npc=43851
UPDATE `creature_template` SET `lootid`=43851 WHERE `entry`=43851 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=43851;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43851,1205,0.344828,1,0,1,1),
(43851,1749,0.172414,1,0,1,1),
(43851,1819,1.896552,1,0,1,1),
(43851,1822,3.965517,1,0,1,1),
(43851,1824,3.275862,1,0,1,1),
(43851,2589,26.206897,1,0,1,3),
(43851,2592,39.655172,1,0,1,2),
(43851,2782,3.448276,1,0,1,1),
(43851,2879,1.724138,1,0,1,1),
(43851,3039,0.172414,1,0,1,1),
(43851,3379,0.344828,1,0,1,1),
(43851,4306,15.862069,1,0,1,1),
(43851,4606,6.896552,1,0,1,1),
(43851,6569,3.275862,1,0,1,1),
(43851,9782,2.413793,1,0,1,1);

-- Stitches
-- https://www.wowhead.com/mop-classic/npc=43862
UPDATE `creature_template` SET `lootid`=43862 WHERE `entry`=43862 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=43862;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43862,929,0.968992,1,0,1,1),
(43862,1205,6.395349,1,0,1,1),
(43862,1746,0.387597,1,0,1,1),
(43862,1747,0.193798,1,0,1,1),
(43862,1750,0.387597,1,0,1,1),
(43862,1752,0.193798,1,0,1,1),
(43862,1774,3.875969,1,0,1,1),
(43862,1776,0.581395,1,0,1,1),
(43862,1795,3.294574,1,0,1,1),
(43862,1797,4.069767,1,0,1,1),
(43862,1800,0.193798,1,0,1,1),
(43862,1818,5.620155,1,0,1,1),
(43862,1819,0.387597,1,0,1,1),
(43862,1821,6.007752,1,0,1,1),
(43862,1822,0.193798,1,0,1,1),
(43862,2220,3.682171,1,0,1,1),
(43862,2589,9.496124,1,0,2,5),
(43862,2592,50.193798,1,0,2,4),
(43862,2765,1.162791,1,0,1,1),
(43862,2782,4.069767,1,0,1,1),
(43862,2783,0.193798,1,0,1,1),
(43862,2794,4.457364,1,0,1,1),
(43862,3385,3.682171,1,0,1,1),
(43862,4306,5.620155,1,0,1,3),
(43862,4606,18.604651,1,0,1,1),
(43862,4706,0.193798,1,0,1,1),
(43862,6568,0.193798,1,0,1,1),
(43862,6574,0.193798,1,0,1,1),
(43862,6578,0.193798,1,0,1,1),
(43862,6604,3.875969,1,0,1,1),
(43862,11994,0.193798,1,0,1,1),
(43862,15211,0.193798,1,0,1,1),
(43862,15224,3.294574,1,0,1,1),
(43862,15269,3.682171,1,0,1,1);

-- Forlorn Spirit
-- https://www.wowhead.com/mop-classic/npc=43923
UPDATE `creature_template` SET `lootid`=43923 WHERE `entry`=43923 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=43923;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43923,1752,3.490760,1,0,1,1),
(43923,1772,0.410678,1,0,1,1),
(43923,1774,0.410678,1,0,1,1),
(43923,1795,0.410678,1,0,1,1),
(43923,1799,1.437372,1,0,1,1),
(43923,1801,0.410678,1,0,1,1),
(43923,1821,5.544148,1,0,1,1),
(43923,1822,0.205339,1,0,1,1),
(43923,2589,46.406571,1,0,1,3),
(43923,2592,38.193018,1,0,1,2),
(43923,2765,0.410678,1,0,1,1),
(43923,2783,0.410678,1,0,1,1),
(43923,4306,7.802875,1,0,1,1),
(43923,6587,0.205339,1,0,1,1),
(43923,6588,0.205339,1,0,1,1);

-- Barn Owl
-- https://www.wowhead.com/mop-classic/npc=44020
UPDATE `creature_template` SET `lootid`=44020 WHERE `entry`=44020 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=44020;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(44020,1797,2.281369,1,0,1,1),
(44020,1819,0.126743,1,0,1,1),
(44020,1822,0.126743,1,0,1,1),
(44020,1823,0.126743,1,0,1,1),
(44020,2783,0.126743,1,0,1,1),
(44020,4706,0.126743,1,0,1,1),
(44020,6568,0.126743,1,0,1,1),
(44020,6889,65.525982,1,0,1,1),
(44020,7096,79.087452,1,0,1,1),
(44020,9802,5.323194,1,0,1,1),
(44020,11416,7.604563,1,0,1,1),
(44020,17056,8.871990,1,0,1,1);

-- Silent Shade
-- https://www.wowhead.com/mop-classic/npc=44028
UPDATE `creature_template` SET `lootid`=44028 WHERE `entry`=44028 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=44028;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(44028,1751,0.085034,1,0,1,1),
(44028,1795,0.170068,1,0,1,1),
(44028,1800,0.085034,1,0,1,1),
(44028,1820,1.615646,1,0,1,1),
(44028,1821,0.085034,1,0,1,1),
(44028,1822,1.190476,1,0,1,1),
(44028,1823,0.085034,1,0,1,1),
(44028,2219,1.275510,1,0,1,1),
(44028,2220,0.085034,1,0,1,1),
(44028,2589,34.523810,1,0,1,3),
(44028,2592,48.724490,1,0,1,2),
(44028,2765,0.085034,1,0,1,1),
(44028,2782,3.061224,1,0,1,1),
(44028,3379,0.170068,1,0,1,1),
(44028,4306,10.374150,1,0,1,1),
(44028,6573,0.085034,1,0,1,1),
(44028,6578,0.085034,1,0,1,1),
(44028,9810,0.085034,1,0,1,1),
(44028,11982,0.085034,1,0,1,1);

-- Clattering Coldwraith
-- https://www.wowhead.com/mop-classic/npc=44029
UPDATE `creature_template` SET `lootid`=44029 WHERE `entry`=44029 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=44029;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(44029,929,2.812202,1,0,1,1),
(44029,1205,4.623451,1,0,1,1),
(44029,1747,0.047664,1,0,1,1),
(44029,1772,0.047664,1,0,1,1),
(44029,1774,0.047664,1,0,1,1),
(44029,1775,0.810296,1,0,1,1),
(44029,1795,0.095329,1,0,1,1),
(44029,1797,1.143947,1,0,1,1),
(44029,1800,0.667302,1,0,1,1),
(44029,1818,1.239276,1,0,1,1),
(44029,1819,0.953289,1,0,1,1),
(44029,1820,0.095329,1,0,1,1),
(44029,1821,1.096282,1,0,1,1),
(44029,1822,1.525262,1,0,1,1),
(44029,1823,2.383222,1,0,1,1),
(44029,1824,0.047664,1,0,1,1),
(44029,2219,0.476644,1,0,1,1),
(44029,2220,0.095329,1,0,1,1),
(44029,2589,23.260248,1,0,1,3),
(44029,2592,47.950429,1,0,1,2),
(44029,2783,0.142993,1,0,1,1),
(44029,3379,0.857960,1,0,1,1),
(44029,3385,1.572927,1,0,1,1),
(44029,4306,10.438513,1,0,1,1),
(44029,4606,9.914204,1,0,1,1),
(44029,4694,0.905624,1,0,1,1),
(44029,6382,0.953289,1,0,1,1),
(44029,6580,0.047664,1,0,1,1),
(44029,6582,0.047664,1,0,1,1),
(44029,14175,0.905624,1,0,1,1),
(44029,15269,0.095329,1,0,1,1);

-- Writhing Terror
-- https://www.wowhead.com/mop-classic/npc=44098
UPDATE `creature_template` SET `lootid`=44098 WHERE `entry`=44098 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=44098;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(44098,1747,0.537634,1,0,1,1),
(44098,1750,9.677419,1,0,1,1),
(44098,1752,1.075269,1,0,1,1),
(44098,1753,10.215054,1,0,1,1),
(44098,1775,1.075269,1,0,1,1),
(44098,1777,1.075269,1,0,1,1),
(44098,1778,0.537634,1,0,1,1),
(44098,1795,0.537634,1,0,1,1),
(44098,1796,10.215054,1,0,1,1),
(44098,1798,0.537634,1,0,1,1),
(44098,1801,1.075269,1,0,1,1),
(44098,1818,1.612903,1,0,1,1),
(44098,1819,0.537634,1,0,1,1),
(44098,1820,10.215054,1,0,1,1),
(44098,1822,5.913978,1,0,1,1),
(44098,2782,1.075269,1,0,1,1),
(44098,3378,1.075269,1,0,1,1),
(44098,4661,0.537634,1,0,1,1),
(44098,4708,0.537634,1,0,1,1),
(44098,6566,10.752688,1,0,1,1),
(44098,6567,10.215054,1,0,1,1),
(44098,9810,10.215054,1,0,1,1),
(44098,9816,0.537634,1,0,1,1);

-- Anguished Spirit
-- https://www.wowhead.com/mop-classic/npc=45614
UPDATE `creature_template` SET `lootid`=45614 WHERE `entry`=45614 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=45614;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45614,1747,0.103359,1,0,1,1),
(45614,1748,2.325581,1,0,1,1),
(45614,1749,1.912145,1,0,1,1),
(45614,1750,0.568475,1,0,1,1),
(45614,1752,0.103359,1,0,1,1),
(45614,1774,0.155039,1,0,1,1),
(45614,1775,1.912145,1,0,1,1),
(45614,1778,0.775194,1,0,1,1),
(45614,1796,1.085271,1,0,1,1),
(45614,1798,1.291990,1,0,1,1),
(45614,1800,0.723514,1,0,1,1),
(45614,1818,0.051680,1,0,1,1),
(45614,1819,0.103359,1,0,1,1),
(45614,1820,0.103359,1,0,1,1),
(45614,1822,0.051680,1,0,1,1),
(45614,1823,0.051680,1,0,1,1),
(45614,1824,0.103359,1,0,1,1),
(45614,2589,27.545220,1,0,1,3),
(45614,2592,51.317829,1,0,1,2),
(45614,2765,0.155039,1,0,1,1),
(45614,2782,1.963824,1,0,1,1),
(45614,2783,0.155039,1,0,1,1),
(45614,3198,0.981912,1,0,1,1),
(45614,3379,0.103359,1,0,1,1),
(45614,4292,0.051680,1,0,1,1),
(45614,4306,7.648579,1,0,1,1),
(45614,6383,1.291990,1,0,1,1),
(45614,6576,0.103359,1,0,1,1),
(45614,9805,0.051680,1,0,1,1),
(45614,9810,0.051680,1,0,1,1),
(45614,12994,0.051680,1,0,1,1),
(45614,14172,0.051680,1,0,1,1),
(45614,15912,0.051680,1,0,1,1);

-- Morbidius
-- https://www.wowhead.com/mop-classic/npc=45619
UPDATE `creature_template` SET `lootid`=45619 WHERE `entry`=45619 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=45619;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45619,929,0.370370,1,0,1,1),
(45619,1799,0.370370,1,0,1,1),
(45619,2589,13.703704,1,0,1,3),
(45619,2592,53.333333,1,0,1,2),
(45619,2783,8.518519,1,0,1,1),
(45619,3379,0.370370,1,0,1,1),
(45619,3656,7.777778,1,0,1,1),
(45619,4306,14.444444,1,0,1,1),
(45619,4606,18.518519,1,0,1,1);

-- The Unknown Soldier
-- https://www.wowhead.com/mop-classic/npc=45739
UPDATE `creature_template` SET `lootid`=45739 WHERE `entry`=45739 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=45739;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45739,1792,0.634921,1,0,1,1),
(45739,1811,0.317460,1,0,1,1),
(45739,2455,0.634921,1,0,1,1),
(45739,2589,9.523810,1,0,1,3),
(45739,2592,22.857143,1,0,1,2),
(45739,4605,23.809524,1,0,1,1),
(45739,24064,100,1,0,-24064,1);

-- Marina DeSirrus
-- https://www.wowhead.com/mop-classic/npc=45811
UPDATE `creature_template` SET `lootid`=45811 WHERE `entry`=45811 AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE `entry`=45811;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45811,422,0.199601,1,0,1,1),
(45811,1205,2.395210,1,0,1,1),
(45811,1750,0.199601,1,0,1,1),
(45811,1801,3.792415,1,0,1,1),
(45811,2589,16.966068,1,0,1,3),
(45811,2592,25.548902,1,0,1,2),
(45811,3385,2.195609,1,0,1,1),
(45811,4306,13.572854,1,0,1,1),
(45811,7997,0.199601,1,0,1,1),
(45811,12997,0.199601,1,0,1,1),
(45811,24064,100,1,0,-24064,1);

-- Skeletal Warrior - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=48
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(48,2589,12.373093,1,0,1,3)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Splinter Fist Warrior - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=212
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(212,2589,5.250079,1,0,1,3)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Venom Web Spider - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=217
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(217,5465,12.764101,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Naraxis - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=574
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(574,5465,12.907801,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Splinter Fist Firemonger - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=1251
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(1251,2589,12.313516,1,0,1,3)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Black Widow - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=45582
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45582,1288,10.786395,1,0,1,1),
(45582,2251,27.929728,1,0,1,1),
(45582,5465,31.905416,1,0,1,1),
(45582,22644,26.880646,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Watcher Eva - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=45740
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45740,929,10.091743,1,0,1,1),
(45740,1205,1.965924,1,0,1,1),
(45740,1751,0.262123,1,0,1,1),
(45740,1778,0.131062,1,0,1,1),
(45740,1797,2.490170,1,0,1,1),
(45740,1820,0.262123,1,0,1,1),
(45740,1822,2.359109,1,0,1,1),
(45740,2589,21.363041,1,0,1,3),
(45740,2592,17.431193,1,0,1,2),
(45740,2782,0.131062,1,0,1,1),
(45740,2911,0.131062,1,0,1,1),
(45740,4306,1.834862,1,0,1,1),
(45740,4606,4.587156,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Marus - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=45771
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45771,929,0.204499,1,0,1,1),
(45771,1205,8.997955,1,0,1,1),
(45771,1796,2.044990,1,0,1,1),
(45771,1822,3.885481,1,0,1,1),
(45771,2589,2.862986,1,0,1,3),
(45771,2592,32.515337,1,0,1,2),
(45771,3770,1.022495,1,0,1,1),
(45771,4306,2.249489,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Carved One - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=45785
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45785,1821,0.335570,1,0,1,1),
(45785,2765,0.167785,1,0,1,1),
(45785,5972,2.852349,1,0,1,1),
(45785,55974,29.362416,1,0,1,1),
(45785,55982,58.389262,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Eliza - missing common and named drops.
-- https://www.wowhead.com/mop-classic/npc=45801
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45801,929,2.416107,1,0,1,1),
(45801,1205,0.134228,1,0,1,1),
(45801,1775,0.134228,1,0,1,1),
(45801,1819,0.134228,1,0,1,1),
(45801,1820,0.939597,1,0,1,1),
(45801,1823,2.550336,1,0,1,1),
(45801,2011,2.013423,1,0,1,1),
(45801,2589,13.557047,1,0,1,3),
(45801,2592,23.758389,1,0,1,2),
(45801,4306,5.369128,1,0,1,1),
(45801,4606,5.771812,1,0,1,1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);

-- Stitches - pickpocket loot.
-- https://www.wowhead.com/mop-classic/npc=43862
UPDATE `creature_template` SET `pickpocketloot`=43862 WHERE `entry`=43862 AND `pickpocketloot`=0;
DELETE FROM `pickpocketing_loot_template` WHERE `entry`=43862;
INSERT INTO `pickpocketing_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43862,16882,100.000000,1,0,1,1);

-- Clattering Coldwraith - pickpocket loot.
-- https://www.wowhead.com/mop-classic/npc=44029
UPDATE `creature_template` SET `pickpocketloot`=44029 WHERE `entry`=44029 AND `pickpocketloot`=0;
DELETE FROM `pickpocketing_loot_template` WHERE `entry`=44029;
INSERT INTO `pickpocketing_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(44029,929,42.857143,1,0,1,1),
(44029,5376,8.571429,1,0,1,1),
(44029,16882,91.428571,1,0,1,1);

-- Marus - pickpocket loot.
-- https://www.wowhead.com/mop-classic/npc=45771
UPDATE `creature_template` SET `pickpocketloot`=45771 WHERE `entry`=45771 AND `pickpocketloot`=0;
DELETE FROM `pickpocketing_loot_template` WHERE `entry`=45771;
INSERT INTO `pickpocketing_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(45771,5374,100.000000,1,0,1,1),
(45771,16882,100.000000,1,0,1,1);

UPDATE `creature_template` SET `mingold`=221,`maxgold`=221 WHERE `entry`=43761 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=64,`maxgold`=64 WHERE `entry`=43851 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=182,`maxgold`=182 WHERE `entry`=43862 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=74,`maxgold`=74 WHERE `entry`=43923 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=63,`maxgold`=63 WHERE `entry`=44028 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=60,`maxgold`=60 WHERE `entry`=44029 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=70,`maxgold`=70 WHERE `entry`=44098 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=63,`maxgold`=63 WHERE `entry`=45614 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=59,`maxgold`=59 WHERE `entry`=45619 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=127,`maxgold`=127 WHERE `entry`=45739 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=166,`maxgold`=166 WHERE `entry`=45740 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=176,`maxgold`=176 WHERE `entry`=45771 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=201,`maxgold`=201 WHERE `entry`=45801 AND `mingold`=0 AND `maxgold`=0;
UPDATE `creature_template` SET `mingold`=217,`maxgold`=217 WHERE `entry`=45811 AND `mingold`=0 AND `maxgold`=0;
