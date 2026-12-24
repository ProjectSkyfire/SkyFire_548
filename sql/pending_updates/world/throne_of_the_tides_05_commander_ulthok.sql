-- Commander Ulthok: his script, the Dark Fissure, his texts and his loot (normal and heroic).
UPDATE `creature_template` SET `ScriptName` = 'boss_commander_ulthok' WHERE `entry` = 40765;
UPDATE `creature_template` SET `ScriptName` = 'npc_ulthok_dark_fissure' WHERE `entry` = 40784;

DELETE FROM `creature_text` WHERE `entry` IN (40765);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40765, 0, 0, 'Iilth vwah, uhn''agth fhssh za.', 14, 0, 100, 0, 0, 18543, 'Commander Ulthok - Aggro'),
(40765, 1, 0, 'Where one falls, many shall take its place...', 15, 0, 100, 0, 0, 0, 'Commander Ulthok - Aggro Whisper'),
(40765, 2, 0, 'Gul''kafh an''shel.', 14, 0, 100, 0, 0, 18544, 'Commander Ulthok - Slay'),
(40765, 3, 0, 'Gaze into the void.', 15, 0, 100, 0, 0, 0, 'Commander Ulthok - Slay Whisper'),
(40765, 4, 0, 'Ywaq maq oou.', 14, 0, 100, 0, 0, 18542, 'Commander Ulthok - Death'),
(40765, 5, 0, 'They do not die.', 15, 0, 100, 0, 0, 0, 'Commander Ulthok to Player');

DELETE FROM `creature_loot_template` WHERE `entry` IN (40765, 49064);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(40765, 55204, 0, 1, 1, 1, 1),
(40765, 55205, 0, 1, 1, 1, 1),
(40765, 55206, 0, 1, 1, 1, 1),
(40765, 55207, 0, 1, 1, 1, 1),
(40765, 55228, 0, 1, 1, 1, 1),
(40765, 71715, 0.2845, 1, 0, 1, 1),
(49064, 56271, 0, 1, 1, 1, 1),
(49064, 56272, 0, 1, 1, 1, 1),
(49064, 56273, 0, 1, 1, 1, 1),
(49064, 56274, 0, 1, 1, 1, 1),
(49064, 56275, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (40765, 49064);
