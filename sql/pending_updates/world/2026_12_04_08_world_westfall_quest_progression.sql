-- Require both parallel quests before continuing each Westfall story branch.
UPDATE `quest_template` SET `ExclusiveGroup`=-26215 WHERE `Id` IN(26213,26214);
UPDATE `quest_template` SET `ExclusiveGroup`=-26270 WHERE `Id` IN(26237,26241);
UPDATE `quest_template` SET `ExclusiveGroup`=-26289 WHERE `Id` IN(26271,26286);

-- Item-started side quests belong to the corresponding story stage.
UPDATE `quest_template` SET `PrevQuestId`=26236 WHERE `Id`=26252;
UPDATE `quest_template` SET `PrevQuestId`=26292 WHERE `Id`=26296;

-- Put the Harvest Watcher Heart on Harvest Watchers, not a Darkshore bear.
DELETE FROM `creature_loot_template` WHERE `entry`=33905 AND `item`=57935;
DELETE FROM `creature_loot_template` WHERE (`entry`=114 AND `item`=57935)
OR (`entry`=42677 AND `item` IN(58117,58118));
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(114,57935,8.7495,1,0,1,1),
(42677,58117,100,1,0,1,1),
(42677,58118,-66.3063,1,0,1,1);
UPDATE `creature_template` SET `lootid`=42677 WHERE `entry`=42677 AND `lootid`=0;

-- State masks: 64 = rewarded; 74 = active, complete, or rewarded.
-- Keep the optional heart behind Shakedown; allow the starter bandana during or after Propaganda.
-- The negative chance on the collectible bandana uses the core's quest-item eligibility/count checks.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=4
AND ((`SourceGroup`=114 AND `SourceEntry`=57935) OR (`SourceGroup`=42677 AND `SourceEntry`=58117));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`Comment`) VALUES
(4,114,57935,47,26236,64,'Harvest Watcher Heart - Shakedown at the Saldean\'s rewarded'),
(4,42677,58117,47,26295,74,'Red Bandana quest starter - Propaganda active or rewarded');
