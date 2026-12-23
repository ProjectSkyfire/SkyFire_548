-- Implement Kezan enemy loot from Wowhead MoP Classic data.
-- Ordinary chances are observed sample rates, not verified historical 5.4.8 rates.
-- Humanoids use the listed four-copper worth as a fixed baseline; historical ranges are unverified.
-- Stolen Loot uses native quest-only eligibility and stops when its objective is filled.
-- https://www.wowhead.com/mop-classic/npc=34865
-- https://www.wowhead.com/mop-classic/npc=35200
-- https://www.wowhead.com/mop-classic/npc=35234
-- https://www.wowhead.com/mop-classic/npc=35294
-- https://www.wowhead.com/mop-classic/npc=35609
-- https://www.wowhead.com/mop-classic/npc=35613
START TRANSACTION;
DELETE FROM `creature_loot_template` WHERE entry IN(34865,35200,35234,35294,35609,35613);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(34865,805,0.247,1,0,1,1),
(34865,828,0.065,1,0,1,1),
(34865,5571,0.039,1,0,1,1),
(34865,55973,65.419,1,0,1,1),
(34865,55983,33.229,1,0,1,1),
(35200,117,25.316,1,0,1,1),
(35200,159,20.675,1,0,1,1),
(35200,805,1.266,1,0,1,1),
(35200,4496,2.11,1,0,1,1),
(35200,5571,4.641,1,0,1,1),
(35200,5572,0.844,1,0,1,1),
(35234,117,0.554,1,0,1,1),
(35234,828,0.069,1,0,1,1),
(35234,47530,-100,1,0,1,1),
(35294,117,37.013,1,0,1,1),
(35294,159,31.169,1,0,1,1),
(35294,5571,0.649,1,0,1,1),
(35294,5572,0.649,1,0,1,1),
(35609,117,14.286,1,0,1,1),
(35609,159,28.571,1,0,1,1),
(35613,117,94.774,1,0,1,1),
(35613,771,4.878,1,0,1,1);
UPDATE `creature_template` SET `lootid`=34865,`mingold`=0,`maxgold`=0 WHERE `entry`=34865;
UPDATE `creature_template` SET `lootid`=35200,`mingold`=4,`maxgold`=4 WHERE `entry`=35200;
UPDATE `creature_template` SET `lootid`=35234,`mingold`=4,`maxgold`=4 WHERE `entry`=35234;
UPDATE `creature_template` SET `lootid`=35294,`mingold`=4,`maxgold`=4 WHERE `entry`=35294;
UPDATE `creature_template` SET `lootid`=35609,`mingold`=4,`maxgold`=4 WHERE `entry`=35609;
UPDATE `creature_template` SET `lootid`=35613,`mingold`=0,`maxgold`=0 WHERE `entry`=35613;
COMMIT;
