-- Throne of the Tides trash: the SmartAI of the 5.4.8 data, and the drops of the 4.3.4 data.
-- Heroic copies use the loot of their normal entry.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (39616, 40577, 40634, 40925, 40935, 40936, 41096) AND `AIName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (39616, 40577, 40634, 40925, 40935, 40936, 41096);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(39616, 0, 0, 0, 9, 0, 100, 12, 0, 5, 8000, 11000, 0, 11, 76807, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Invader - On Close - Cast Lacerate on Close'),
(39616, 0, 1, 0, 0, 0, 100, 12, 2000, 3000, 13000, 14000, 0, 11, 76790, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Invader - In Combat - Cast Bubble Shield'),
(40577, 0, 0, 0, 0, 0, 100, 12, 2000, 3000, 14000, 16000, 0, 11, 76721, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Sentinel - In Combat - Cast Waterlogged'),
(40634, 0, 0, 0, 0, 0, 100, 12, 4000, 4500, 12000, 14000, 0, 11, 75813, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Tempest Witch - In Combat - Cast Chain Lightning'),
(40634, 0, 1, 0, 0, 0, 100, 12, 6000, 8000, 10000, 19000, 0, 11, 75992, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Tempest Witch - In Combat - Cast Lightning Surge'),
(40925, 0, 0, 0, 0, 0, 100, 12, 5000, 9000, 19000, 25000, 0, 11, 76634, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tainted Sentry - In Combat - Cast Swell'),
(40935, 0, 0, 0, 0, 0, 100, 12, 0, 0, 2300, 3900, 0, 11, 76516, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Gilgoblin Hunter - In Combat - Cast Poisoned Spear'),
(40935, 0, 1, 0, 67, 0, 100, 12, 9000, 12000, 0, 0, 0, 11, 76520, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Gilgoblin Hunter - Is Behind Target - Cast Backstab'),
(40936, 0, 0, 0, 0, 0, 100, 12, 8000, 9000, 22000, 25000, 0, 11, 76604, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Faceless Watcher - In Combat - Cast Void Rip'),
(40936, 0, 1, 0, 9, 0, 100, 12, 0, 5, 15000, 16000, 0, 11, 76590, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Faceless Watcher - On Close - Cast Ground Pound on Close'),
(41096, 0, 0, 0, 0, 0, 100, 12, 0, 0, 3400, 4700, 0, 11, 76815, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Spiritmender - In Combat - Cast Wrath'),
(41096, 0, 1, 0, 0, 0, 100, 12, 5000, 6000, 18000, 20000, 0, 11, 76820, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Spiritmender - In Combat - Cast Hex'),
(41096, 0, 2, 0, 2, 0, 100, 12, 0, 40, 14000, 21000, 0, 11, 76813, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Spiritmender - At 40% HP - Cast Healing Wave'),
(41096, 0, 3, 0, 14, 0, 100, 4, 60000, 40, 15000, 18000, 0, 11, 76813, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Spiritmender - On Friendlies - Cast Healing Wave'),
(41096, 0, 4, 0, 14, 0, 100, 8, 100000, 40, 15000, 18000, 0, 11, 76813, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Naz''jar Spiritmender - On Friendlies - Cast Healing Wave'),
(40925, 0, 1, 0, 6, 0, 100, 12, 0, 0, 0, 0, 0, 34, 41, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Tainted Sentry - On Death - Count for the door of Neptulon');

DELETE FROM `creature_loot_template` WHERE `entry` IN (39616, 39960, 40577, 40579, 40584, 40634, 40925, 40935, 40936, 40943, 41096, 41139);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(39616, 17058, 28.7344, 1, 0, 1, 1),
(39616, 17057, 27.8534, 1, 0, 1, 1),
(39616, 53010, 24.3956, 1, 0, 1, 10),
(39616, 52340, 17.4291, 1, 0, 1, 1),
(39616, 68198, 7.8052, 1, 0, 1, 2),
(39960, 63312, 100, 1, 0, 1, 1),
(40577, 17058, 27.8676, 1, 0, 1, 1),
(40577, 17057, 27.7157, 1, 0, 1, 1),
(40577, 53010, 23.932, 1, 0, 1, 6),
(40577, 52340, 17.122, 1, 0, 1, 1),
(40577, 68198, 7.7682, 1, 0, 1, 2),
(40579, 63293, 27.2727, 1, 0, 1, 1),
(40579, 58263, 18.1818, 1, 0, 1, 1),
(40579, 63300, 13.6364, 1, 0, 1, 1),
(40579, 63327, 9.0909, 1, 0, 1, 1),
(40584, 17058, 28.7366, 1, 0, 1, 1),
(40584, 17057, 28.3285, 1, 0, 1, 1),
(40584, 53010, 22.3191, 1, 0, 1, 6),
(40584, 52340, 17.9403, 1, 0, 1, 1),
(40584, 68198, 7.8511, 1, 0, 1, 2),
(40634, 17058, 28.753, 1, 0, 1, 1),
(40634, 17057, 28.1202, 1, 0, 1, 1),
(40634, 53010, 24.1595, 1, 0, 1, 6),
(40634, 52340, 17.1723, 1, 0, 1, 1),
(40634, 68198, 7.923, 1, 0, 1, 2),
(40925, 52506, -100, 1, 0, 1, 1),
(40925, 17058, 29.3782, 1, 0, 1, 1),
(40925, 17057, 27.853, 1, 0, 1, 1),
(40925, 52340, 17.278, 1, 0, 1, 1),
(40925, 52326, 12.8001, 1, 0, 2, 6),
(40935, 17058, 27.4326, 1, 0, 1, 1),
(40935, 17057, 27.2823, 1, 0, 1, 1),
(40935, 53010, 21.5653, 1, 0, 1, 6),
(40935, 52340, 16.9078, 1, 0, 1, 1),
(40935, 68198, 7.3545, 1, 0, 1, 2),
(40936, 52326, 19.5691, 1, 0, 2, 4),
(40936, 55260, 3.3287, 1, 0, 1, 1),
(40936, 55262, 3.1793, 1, 0, 1, 1),
(40943, 17058, 27.9854, 1, 0, 1, 1),
(40943, 17057, 27.0308, 1, 0, 1, 1),
(40943, 53010, 21.6261, 1, 0, 1, 6),
(40943, 52340, 16.9294, 1, 0, 1, 1),
(40943, 68198, 7.2187, 1, 0, 1, 2),
(41096, 17058, 28.6053, 1, 0, 1, 1),
(41096, 17057, 27.7032, 1, 0, 1, 1),
(41096, 53010, 24.0416, 1, 0, 1, 6),
(41096, 52340, 17.5215, 1, 0, 1, 1),
(41096, 68198, 7.9207, 1, 0, 1, 2),
(41139, 17058, 28.6865, 1, 0, 1, 1),
(41139, 17057, 28.1533, 1, 0, 1, 1),
(41139, 53010, 22.3096, 1, 0, 1, 6),
(41139, 52340, 17.1955, 1, 0, 1, 1),
(41139, 68198, 7.8235, 1, 0, 1, 2);

UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (39616, 39960, 40577, 40579, 40584, 40634, 40925, 40935, 40936, 40943, 41096, 41139);
UPDATE `creature_template` SET `lootid` = 39616 WHERE `entry` = 49085;
UPDATE `creature_template` SET `lootid` = 39960 WHERE `entry` = 49066;
UPDATE `creature_template` SET `lootid` = 40577 WHERE `entry` = 49087;
UPDATE `creature_template` SET `lootid` = 40579 WHERE `entry` = 49067;
UPDATE `creature_template` SET `lootid` = 40584 WHERE `entry` = 49086;
UPDATE `creature_template` SET `lootid` = 40634 WHERE `entry` = 49092;
UPDATE `creature_template` SET `lootid` = 40925 WHERE `entry` = 49102;
UPDATE `creature_template` SET `lootid` = 40935 WHERE `entry` = 49078;
UPDATE `creature_template` SET `lootid` = 40936 WHERE `entry` = 49074;
UPDATE `creature_template` SET `lootid` = 40943 WHERE `entry` = 49077;
UPDATE `creature_template` SET `lootid` = 41096 WHERE `entry` = 49090;
UPDATE `creature_template` SET `lootid` = 41139 WHERE `entry` = 49091;
