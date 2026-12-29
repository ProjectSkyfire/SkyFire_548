-- Corborus: his script, the Rock Borers and Crystal Shards of the fight, and the heroic loot (the heroic copy had no loot table).
UPDATE `creature_template` SET `ScriptName` = 'boss_corborus' WHERE `entry` = 43438;
UPDATE `creature_template` SET `ScriptName` = 'npc_corborus_rock_borer' WHERE `entry` = 43917;
UPDATE `creature_template` SET `ScriptName` = 'npc_corborus_crystal_shard' WHERE `entry` = 49267;

DELETE FROM `spell_script_names` WHERE `spell_id` = 81638 AND `ScriptName` = 'spell_corborus_crystal_barrage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(81638, 'spell_corborus_crystal_barrage');

DELETE FROM `creature_loot_template` WHERE `entry` = 49642;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(49642, 56328, 0, 1, 1, 1, 1),
(49642, 56329, 0, 1, 1, 1, 1),
(49642, 56330, 0, 1, 1, 1, 1),
(49642, 56331, 0, 1, 1, 1, 1),
(49642, 56332, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 49642;
