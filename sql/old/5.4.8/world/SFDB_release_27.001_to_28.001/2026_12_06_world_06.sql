-- Restore access to quest-only containers and retain their existing loot tables.
UPDATE `gameobject_template` SET `flags`=`flags` & ~4,`ScriptName`='go_redridge_bravo_rescue',`data8`=26573 WHERE `entry`=204388;
UPDATE `gameobject_template` SET `flags`=`flags` & ~4,`ScriptName`='go_redridge_bravo_rescue',`data8`=26587 WHERE `entry`=204389;
UPDATE `gameobject_template` SET `ScriptName`='go_redridge_bravo_rescue' WHERE `entry` IN(204383,204393,204403);

-- Each key drops only while its rescue quest needs it.
UPDATE `creature_template` SET `lootid`=`entry` WHERE `entry` IN(43350,43369);
DELETE FROM `creature_loot_template` WHERE (`entry`=43350 AND `item`=58969) OR (`entry`=43369 AND `item`=59033);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(43350,58969,-100,1,0,1,1),(43369,59033,-100,1,0,1,1);

-- The next rescue is offered by the companion just freed.
UPDATE `quest_template` SET `PrevQuestId`=26587 WHERE `Id`=26560;
UPDATE `quest_template` SET `PrevQuestId`=26560 WHERE `Id`=26561;
UPDATE `quest_template` SET `PrevQuestId`=26561 WHERE `Id`=26562;
UPDATE `quest_template` SET `NextQuestIdChain`=26560 WHERE `Id`=26587;
UPDATE `quest_template` SET `NextQuestIdChain`=26561 WHERE `Id`=26560;
UPDATE `quest_template` SET `NextQuestIdChain`=26562 WHERE `Id`=26561;
UPDATE `quest_template` SET `NextQuestIdChain`=26563 WHERE `Id`=26562;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_bravo_companion' WHERE `entry` IN(43300,43305,43303,43302);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_bravo_prisoner' WHERE `entry` IN(43270,43272,43274,43275);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_rescued_oslow' WHERE `entry`=43194;
