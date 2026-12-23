-- Restore ordinary corpse loot for six early Lost Isles enemies.
-- Rates use observed MoP Classic samples, not confirmed original 5.4.8 probabilities.
-- Ordinary stacks are one item; skinning/pickpocket tables and quest drops are unchanged.
-- Pygmy Witchdoctor uses the listed six-copper worth; its historical coin range is unknown.
-- https://www.wowhead.com/mop-classic/npc=34699
-- https://www.wowhead.com/mop-classic/npc=36740
-- https://www.wowhead.com/mop-classic/npc=36719
-- https://www.wowhead.com/mop-classic/npc=34763
-- https://www.wowhead.com/mop-classic/npc=35812
-- https://www.wowhead.com/mop-classic/npc=35838
START TRANSACTION;
DELETE FROM `creature_loot_template` WHERE entry IN(34699,34763,35812,35838,36719,36740);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(34699,54619,24.81203,1,0,1,1),
(34699,54620,65.413534,1,0,1,1),
(34699,54621,4.511278,1,0,1,1),
(34699,67252,1.754386,1,0,1,1),
(34699,67256,1.002506,1,0,1,1),
(34699,67257,1.253133,1,0,1,1),
(34763,49626,39.175258,1,0,1,1),
(34763,49627,56.701031,1,0,1,1),
(35812,828,0.011901,1,0,1,1),
(35812,4408,0.011901,1,0,1,1),
(35812,5571,0.011901,1,0,1,1),
(35812,5572,0.035702,1,0,1,1),
(35812,54619,29.180055,1,0,1,1),
(35812,54620,59.883375,1,0,1,1),
(35812,54621,9.972629,1,0,1,1),
(35812,67252,0.963941,1,0,1,1),
(35812,67256,1.547067,1,0,1,1),
(35812,67257,3.72486,1,0,1,1),
(35838,118,4.310345,1,0,1,1),
(35838,159,6.896552,1,0,1,1),
(35838,1412,1.724138,1,0,1,1),
(35838,1414,0.862069,1,0,1,1),
(35838,1415,0.862069,1,0,1,1),
(35838,1417,1.724138,1,0,1,1),
(35838,1418,2.586207,1,0,1,1),
(35838,1419,2.586207,1,0,1,1),
(35838,1425,0.862069,1,0,1,1),
(35838,1431,0.862069,1,0,1,1),
(35838,2213,1.724138,1,0,1,1),
(35838,2598,0.862069,1,0,1,1),
(35838,2643,13.793103,1,0,1,1),
(35838,2648,1.724138,1,0,1,1),
(35838,2773,19.827586,1,0,1,1),
(35838,2774,15.517241,1,0,1,1),
(35838,4536,12.068966,1,0,1,1),
(36719,4877,33.846154,1,0,1,1),
(36719,4878,66.153846,1,0,1,1),
(36719,67252,23.076923,1,0,1,1),
(36740,774,1.610284,1,0,1,1),
(36740,805,0.446549,1,0,1,1),
(36740,828,0.027064,1,0,1,1),
(36740,2598,0.027064,1,0,1,1),
(36740,4496,0.257104,1,0,1,1),
(36740,4877,69.079838,1,0,1,1),
(36740,4878,29.296346,1,0,1,1),
(36740,5572,0.040595,1,0,1,1),
(36740,67252,2.083897,1,0,1,1),
(36740,67256,2.733424,1,0,1,1),
(36740,67257,3.220568,1,0,1,1);
UPDATE `creature_template` SET `lootid`=34699,`mingold`=0,`maxgold`=0 WHERE `entry`=34699;
UPDATE `creature_template` SET `lootid`=34763,`mingold`=0,`maxgold`=0 WHERE `entry`=34763;
UPDATE `creature_template` SET `lootid`=35812,`mingold`=0,`maxgold`=0 WHERE `entry`=35812;
UPDATE `creature_template` SET `lootid`=35838,`mingold`=6,`maxgold`=6 WHERE `entry`=35838;
UPDATE `creature_template` SET `lootid`=36719,`mingold`=0,`maxgold`=0 WHERE `entry`=36719;
UPDATE `creature_template` SET `lootid`=36740,`mingold`=0,`maxgold`=0 WHERE `entry`=36740;
COMMIT;
