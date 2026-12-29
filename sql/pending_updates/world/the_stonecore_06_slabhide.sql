-- Slabhide: his script, Lava Fissure and the stalactite triggers, and the heroic loot (the heroic copy had no loot table).
UPDATE `creature_template` SET `ScriptName` = 'boss_slabhide' WHERE `entry` = 43214;
UPDATE `creature_template` SET `ScriptName` = 'npc_slabhide_lava_fissure' WHERE `entry` = 43242;
UPDATE `creature_template` SET `ScriptName` = 'npc_slabhide_stalactite_trigger' WHERE `entry` = 43159;

DELETE FROM `creature_loot_template` WHERE `entry` = 49538;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(49538, 56333, 0, 1, 1, 1, 1),
(49538, 56334, 0, 1, 1, 1, 1),
(49538, 56335, 0, 1, 1, 1, 1),
(49538, 56336, 0, 1, 1, 1, 1),
(49538, 56337, 0, 1, 1, 1, 1),
(49538, 63043, 0.1, 1, 2, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 49538;
