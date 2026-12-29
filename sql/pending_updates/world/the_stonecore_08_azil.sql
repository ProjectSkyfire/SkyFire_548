-- High Priestess Azil: her script, the Devout Followers and Gravity Wells of the fight, her texts, the Gravity Well spell scripts and the
-- heroic loot (the heroic copy had no loot table).
UPDATE `creature_template` SET `ScriptName` = 'boss_high_priestess_azil' WHERE `entry` = 42333;
UPDATE `creature_template` SET `ScriptName` = 'npc_azil_devout_follower' WHERE `entry` = 42428;
UPDATE `creature_template` SET `ScriptName` = 'npc_azil_gravity_well' WHERE `entry` = 42499;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (79249, 79251, 79332) AND `ScriptName` IN
('spell_azil_gravity_well_damage', 'spell_azil_gravity_well_damage_nearby', 'spell_azil_gravity_well_pull');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(79249, 'spell_azil_gravity_well_damage'),
(79251, 'spell_azil_gravity_well_damage_nearby'),
(79332, 'spell_azil_gravity_well_pull');

DELETE FROM `creature_text` WHERE `entry` = 42333;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(42333, 0, 0, 'The world will be reborn in flames!', 14, 0, 100, 0, 0, 21634, 'High Priestess Azil - Aggro'),
(42333, 1, 0, 'Witness the power bestowed upon me by Deathwing! Feel the fury of earth!', 14, 0, 100, 0, 0, 21628, 'High Priestess Azil - Phase two'),
(42333, 2, 0, 'For my death, countless more will fall. The burden is now yours to bear.', 14, 0, 100, 0, 0, 21633, 'High Priestess Azil - Death');

-- Heroic loot: two of the nine items of the Dungeon Journal (plus the poor Book of Dark Prophecies of the 4.3.4 data) and the Chaos Orb
DELETE FROM `creature_loot_template` WHERE `entry` = 49624;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(49624, 52078, 100, 1, 0, 1, 1),
(49624, 496240, 100, 1, 0, -496240, 2);

DELETE FROM `reference_loot_template` WHERE `entry` = 496240;
INSERT INTO `reference_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(496240, 56343, 0, 1, 1, 1, 1),
(496240, 56344, 0, 1, 1, 1, 1),
(496240, 56345, 0, 1, 1, 1, 1),
(496240, 56346, 0, 1, 1, 1, 1),
(496240, 56347, 0, 1, 1, 1, 1),
(496240, 56348, 0, 1, 1, 1, 1),
(496240, 56349, 0, 1, 1, 1, 1),
(496240, 56350, 0, 1, 1, 1, 1),
(496240, 56351, 0, 1, 1, 1, 1),
(496240, 56352, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 49624;
