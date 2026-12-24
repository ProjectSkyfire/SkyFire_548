-- Lady Naz'jar: her script, her adds, her texts and her loot (normal and heroic).
UPDATE `creature_template` SET `ScriptName` = 'boss_lady_nazjar' WHERE `entry` = 40586;
UPDATE `creature_template` SET `ScriptName` = 'npc_nazjar_honor_guard' WHERE `entry` = 40633;
UPDATE `creature_template` SET `ScriptName` = 'npc_nazjar_tempest_witch' WHERE `entry` = 44404;
UPDATE `creature_template` SET `ScriptName` = 'npc_nazjar_waterspout' WHERE `entry` = 48571;
UPDATE `creature_template` SET `ScriptName` = 'npc_nazjar_geyser' WHERE `entry` = 40597;

DELETE FROM `creature_text` WHERE `entry` IN (40586);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40586, 0, 0, 'You have interfered with our plans for the last time, mortals!', 14, 0, 100, 0, 0, 18886, 'Lady Naz''jar - Aggro'),
(40586, 1, 0, 'Depths take you!', 14, 0, 100, 0, 0, 18887, 'Lady Naz''jar - Slay'),
(40586, 2, 0, 'Take arms, minions! Rise from the icy depths!', 14, 0, 100, 0, 0, 18892, 'Lady Naz''jar - Summon Adds 1'),
(40586, 2, 1, 'Destroy these intruders! Leave them for the great dark beyond!', 14, 0, 100, 0, 0, 18893, 'Lady Naz''jar - Summon Adds 2'),
(40586, 3, 0, 'Ulthok, stop them...', 14, 0, 100, 0, 0, 18889, 'Lady Naz''jar - Death'),
(40586, 4, 0, 'Destroy these intruders! Leave them for the great dark beyond!', 14, 0, 100, 0, 0, 18893, 'VO_TT_Nazjar_Event08');

DELETE FROM `creature_loot_template` WHERE `entry` IN (40586, 49080);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(40586, 55195, 0, 1, 1, 1, 1),
(40586, 55198, 0, 1, 1, 1, 1),
(40586, 55201, 0, 1, 1, 1, 1),
(40586, 55202, 0, 1, 1, 1, 1),
(40586, 55203, 0, 1, 1, 1, 1),
(40586, 71636, 3, 1, 0, 1, 1),
(49080, 56266, 0, 1, 1, 1, 1),
(49080, 56267, 0, 1, 1, 1, 1),
(49080, 56268, 0, 1, 1, 1, 1),
(49080, 56269, 0, 1, 1, 1, 1),
(49080, 56270, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (40586, 49080);
