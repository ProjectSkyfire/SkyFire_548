-- Restore missing combat abilities in Serpentshrine Cavern. Taken from AzerothCore.

-- Coilfang Priestess: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21220 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21220 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21220, 0, 0, 0, 6, 0, 100, 1, 0, 0, 0, 0, 0, 34, 25, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Coilfang Priestess - On Death - Set Instance Data 25 to 1'),
(21220, 0, 1, 0, 0, 0, 100, 0, 4800, 6900, 3650, 14750, 0, 11, 38582, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Coilfang Priestess - In Combat - Cast ''Holy Smite'''),
(21220, 0, 2, 0, 0, 0, 100, 0, 6050, 12850, 6050, 17050, 0, 11, 38585, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Coilfang Priestess - In Combat - Cast ''Holy Fire'' - random target, no range limit'),
(21220, 0, 3, 0, 14, 0, 100, 0, 8000, 35, 8500, 16100, 0, 11, 38580, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Coilfang Priestess - Friendly Missing Health - Cast Greater Heal');

-- Tidewalker Depth-Seer: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21224 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21224 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21224, 0, 0, 0, 0, 0, 75, 0, 13300, 13300, 14500, 17500, 0, 11, 38657, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Depth-Seer - In Combat - Cast Rejuvenation'),
(21224, 0, 1, 0, 0, 0, 75, 0, 17700, 17700, 26500, 29500, 0, 11, 38658, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Depth-Seer - In Combat - Cast Healing Touch'),
(21224, 0, 2, 0, 0, 0, 100, 0, 19300, 19300, 10000, 11000, 0, 11, 38659, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Depth-Seer - In Combat - Cast Tranquility'),
(21224, 0, 3, 0, 14, 0, 100, 0, 8000, 40, 8000, 10000, 0, 11, 38658, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Depth-Seer - Friendly Missing Health - Cast Healing Touch'),
(21224, 0, 4, 0, 16, 1, 100, 0, 38657, 40, 7000, 10000, 0, 11, 38657, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Depth-Seer - Friendly Missing Buff - Cast Rejuvenation'),
(21224, 0, 5, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Depth-Seer - On Aggro - Set Event Phase');

-- Tidewalker Harpooner: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21227 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21227 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21227, 0, 0, 1, 0, 0, 100, 0, 11600, 11600, 16800, 25300, 0, 11, 38661, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Harpooner - In Combat - Cast Net'),
(21227, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 13, 0, 99, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Harpooner - In Combat - Remove 99% Threat'),
(21227, 0, 2, 0, 0, 0, 80, 0, 3100, 3100, 12000, 17000, 0, 11, 39060, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Harpooner - In Combat - Cast Throw'),
(21227, 0, 3, 0, 0, 0, 100, 0, 5000, 10000, 10000, 15000, 0, 11, 39061, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tidewalker Harpooner - In Combat - Cast Impale');

-- Greyheart Nether-Mage: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21230 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21230 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21230, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 30, 1, 2, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Set Random Phase'),
(21230, 0, 1, 0, 0, 0, 100, 0, 0, 0, 1200, 6400, 0, 11, 38645, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Frostbolt'),
(21230, 0, 2, 0, 0, 0, 100, 1, 0, 0, 8000, 8000, 0, 11, 38644, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Cone of Cold'),
(21230, 0, 3, 0, 0, 0, 100, 1, 0, 0, 8100, 8100, 0, 11, 38649, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Frost Destruction'),
(21230, 0, 4, 0, 0, 0, 100, 0, 2100, 2100, 12600, 15600, 0, 11, 38634, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Arcane Lightning'),
(21230, 0, 5, 0, 0, 0, 100, 1, 0, 0, 2700, 2700, 0, 11, 38647, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Arcane Destruction'),
(21230, 0, 6, 0, 0, 0, 50, 0, 500, 500, 20000, 20000, 0, 11, 38642, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Blink'),
(21230, 0, 7, 0, 0, 0, 100, 0, 8800, 8800, 9600, 9600, 0, 11, 38642, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Blink'),
(21230, 0, 8, 0, 0, 0, 100, 0, 4700, 4700, 116600, 116600, 0, 11, 38641, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Fireball'),
(21230, 0, 9, 0, 0, 0, 100, 0, 8400, 8400, 104400, 104400, 0, 11, 38635, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Rain of Fire'),
(21230, 0, 10, 0, 0, 0, 100, 1, 0, 0, 1000, 1000, 0, 11, 38648, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Fire Destruction'),
(21230, 0, 11, 0, 0, 0, 100, 1, 700, 700, 10100, 10100, 0, 11, 38636, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Scorch'),
(21230, 0, 12, 0, 0, 0, 100, 1, 7250, 24250, 0, 0, 0, 11, 38646, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Blizzard'),
(21230, 0, 13, 0, 0, 0, 100, 0, 7250, 12950, 13500, 14900, 0, 11, 38633, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Nether-Mage - In Combat - Cast Arcane Volley');

-- Greyheart Skulker: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21232 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21232 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21232, 0, 0, 0, 0, 0, 100, 0, 1900, 1900, 4800, 5500, 0, 11, 38625, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Skulker - In Combat - Cast Kick'),
(21232, 0, 1, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 29651, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Greyheart Skulker - On Reset - Cast Dual Wield');

-- Underbog Colossus: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21251 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21251 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21251, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 30, 1, 2, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Set Random Phase'),
(21251, 0, 1, 0, 0, 0, 100, 0, 16000, 16000, 22100, 33100, 0, 11, 38976, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Cast Spore Quake'),
(21251, 0, 2, 0, 0, 0, 100, 0, 11400, 11400, 14400, 24900, 0, 11, 39032, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Cast Initial Infection'),
(21251, 0, 3, 0, 0, 0, 100, 0, 2800, 2800, 2400, 6800, 0, 11, 39015, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Cast Atrophic Blow'),
(21251, 0, 4, 0, 0, 0, 60, 0, 10900, 10900, 16100, 16900, 0, 11, 39031, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Cast Enrage'),
(21251, 0, 5, 0, 0, 0, 100, 0, 14500, 14500, 20000, 30000, 0, 11, 39044, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Cast Serpentshrine Parasite'),
(21251, 0, 6, 0, 0, 0, 70, 0, 16800, 16800, 27700, 29700, 0, 11, 38971, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - In Combat - Cast Acid Geyser'),
(21251, 0, 7, 0, 6, 0, 100, 1, 0, 0, 0, 0, 0, 11, 38718, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - On Death - Cast Toxic Pool'),
(21251, 0, 8, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 88, 2125100, 2125102, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - On Reset - Run Random Script');

-- Coilfang Shatterer: preserve existing behavior and add missing abilities.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 21301 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 21301 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21301, 0, 0, 0, 6, 0, 100, 1, 0, 0, 0, 0, 0, 34, 25, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Coilfang Shatterer - On Death - Set Instance Data 25 to 1'),
(21301, 0, 1, 0, 0, 0, 100, 0, 6850, 12350, 19400, 27400, 0, 11, 38591, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Coilfang Shatterer - In Combat - Cast Shatter Armor');

-- Colossus vulnerabilities require three random spell choices.
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (2125100, 2125101, 2125102);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2125100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 38714, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - Actionlist - Cast ''Frost Vulnerability'''),
(2125101, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 38715, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - Actionlist - Cast ''Fire Vulnerability'''),
(2125102, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 38717, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Colossus - Actionlist - Cast ''Nature Vulnerability''');

-- The map is 25 player only, so the older rows with only 10 player difficulty flags never loaded.
UPDATE `smart_scripts` SET `event_flags` = `event_flags` & ~30 WHERE `source_type` = 0 AND `entryorguid` IN (21221, 21225, 21226, 21228, 21229, 21231, 21263, 21298, 21299);
