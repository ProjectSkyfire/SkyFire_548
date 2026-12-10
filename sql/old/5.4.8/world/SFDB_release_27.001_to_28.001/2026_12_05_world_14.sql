-- Lakeshire: stable service, the inn questgiver, quest-only weapons and story gates.
UPDATE `creature_template` SET `npcflag`=(`npcflag` & ~128) | 4194305,`gossip_menu_id`=9821 WHERE `entry`=9982;

-- Keep Keeshan available in the inn basement for his Lakeshire hand-ins.
UPDATE `creature_template` SET `npcflag`=`npcflag` | 2 WHERE `entry`=43184;
DELETE FROM `creature` WHERE `id`=43184 AND `map`=0 AND `position_x` BETWEEN -9203 AND -9200 AND `position_y` BETWEEN -2156 AND -2153;
SET @LAKESHIRE_KEESHAN_GUID := (SELECT MAX(`guid`)+1 FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`)
VALUES (@LAKESHIRE_KEESHAN_GUID,43184,0,1,0,0,-9201.976,-2154.779,57.18657,4.623748,120,0,0);

-- Only characters collecting the corresponding quest item can loot these weapons.
UPDATE `creature_template` SET `lootid`=`entry` WHERE `entry` IN(43327,43329) AND `lootid`=0;
DELETE FROM `creature_loot_template` WHERE (`entry`=43327 AND `item`=58953) OR (`entry`=43329 AND `item`=58954);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43327,58953,-100,1,0,1,1),
(43329,58954,-100,1,0,1,1);

-- Keep optional introductory breadcrumbs optional; gate the later story itself.
UPDATE `quest_template` SET `PrevQuestId`=26545 WHERE `Id`=26567; -- John J. Keeshan
UPDATE `quest_template` SET `PrevQuestId`=26568 WHERE `Id`=26571; -- Weapons of War
UPDATE `quest_template` SET `PrevQuestId`=-26571 WHERE `Id` IN(26569,26570,26586); -- Available once Weapons of War is accepted
UPDATE `quest_template` SET `PrevQuestId`=26510 WHERE `Id`=26513; -- Like a Fart in the Wind
UPDATE `quest_template` SET `PrevQuestId`=26562 WHERE `Id`=26563; -- Return of the Bravo Company
-- Both parallel branches must be rewarded before the final return to Keeshan.
UPDATE `quest_template` SET `ExclusiveGroup`=-26607,`NextQuestId`=26607 WHERE `Id` IN(26563,26573);
UPDATE `quest_template` SET `PrevQuestId`=26607 WHERE `Id`=26616; -- It's Never Over
