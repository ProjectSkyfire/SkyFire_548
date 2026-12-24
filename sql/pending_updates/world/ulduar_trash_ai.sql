-- Ulduar trash: 29 creature entries that only fought in melee get their abilities. Taken from AzerothCore.
-- 10 player rows use event_flags 0x10, 25 player rows 0x22;
-- rows whose event or action this engine lacks are left out. Each block only runs for an entry that has no C++ script here.

-- Restore combat behavior for Corrupted Servitor.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33354 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33354 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33354 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33354, 0, 0, 0, 0, 0, 100, 16, 3000, 5000, 8000, 10000, 0, 11, 63169, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Petrify Joints 10' FROM `creature_template` WHERE `entry` = 33354 AND `ScriptName` = ''
UNION ALL SELECT 33354, 0, 1, 0, 0, 0, 100, 34, 3000, 5000, 8000, 10000, 0, 11, 63549, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Petrify Joints 25' FROM `creature_template` WHERE `entry` = 33354 AND `ScriptName` = ''
UNION ALL SELECT 33354, 0, 2, 0, 0, 0, 100, 0, 6000, 8000, 8000, 12000, 0, 11, 63149, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Violent Earth' FROM `creature_template` WHERE `entry` = 33354 AND `ScriptName` = '';

-- Restore combat behavior for Misguided Nymph.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33355 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33355 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33355, 0, 0, 0, 0, 0, 100, 16, 3000, 5000, 8000, 12000, 0, 11, 63111, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Frost Spear 10' FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = ''
UNION ALL SELECT 33355, 0, 1, 0, 0, 0, 100, 34, 3000, 5000, 8000, 12000, 0, 11, 63562, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Frost Spear 25' FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = ''
UNION ALL SELECT 33355, 0, 2, 0, 14, 0, 100, 16, 40000, 44, 10000, 10000, 0, 11, 63082, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Bind Life 10' FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = ''
UNION ALL SELECT 33355, 0, 3, 0, 14, 0, 100, 34, 60000, 44, 10000, 10000, 0, 11, 63559, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Bind Life 25' FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = ''
UNION ALL SELECT 33355, 0, 4, 0, 0, 0, 100, 16, 500, 500, 45000, 45000, 0, 11, 63136, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Winter''s Embrace 10' FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = ''
UNION ALL SELECT 33355, 0, 5, 0, 0, 0, 100, 34, 500, 500, 45000, 45000, 0, 11, 63564, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Winter''s Embrace 25' FROM `creature_template` WHERE `entry` = 33355 AND `ScriptName` = '';

-- Restore combat behavior for Guardian Lasher.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33430 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33430 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33430 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33430, 0, 0, 0, 0, 0, 100, 16, 3000, 5000, 8000, 10000, 0, 11, 63047, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Guardian''s Lash 10' FROM `creature_template` WHERE `entry` = 33430 AND `ScriptName` = ''
UNION ALL SELECT 33430, 0, 1, 0, 0, 0, 100, 34, 3000, 5000, 8000, 10000, 0, 11, 63550, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Guardian''s Lash 25' FROM `creature_template` WHERE `entry` = 33430 AND `ScriptName` = '';

-- Restore combat behavior for Forest Swarmer.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33431 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33431 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33431 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33431, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 15000, 20000, 0, 11, 63059, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Pollinate' FROM `creature_template` WHERE `entry` = 33431 AND `ScriptName` = '';

-- Restore combat behavior for Mangrove Ent.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33525 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33525 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33525 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33525, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 25000, 35000, 0, 11, 63272, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Hurricane' FROM `creature_template` WHERE `entry` = 33525 AND `ScriptName` = ''
UNION ALL SELECT 33525, 0, 1, 0, 14, 0, 100, 16, 20000, 39, 4000, 4000, 0, 11, 63242, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Nourish 10' FROM `creature_template` WHERE `entry` = 33525 AND `ScriptName` = ''
UNION ALL SELECT 33525, 0, 2, 0, 14, 0, 100, 34, 40000, 39, 4000, 4000, 0, 11, 63556, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Nourish 25' FROM `creature_template` WHERE `entry` = 33525 AND `ScriptName` = ''
UNION ALL SELECT 33525, 0, 3, 0, 14, 0, 100, 16, 50000, 19, 15000, 20000, 0, 11, 63241, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tranquility 10' FROM `creature_template` WHERE `entry` = 33525 AND `ScriptName` = ''
UNION ALL SELECT 33525, 0, 4, 0, 14, 0, 100, 34, 100000, 19, 15000, 20000, 0, 11, 63554, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tranquility 25' FROM `creature_template` WHERE `entry` = 33525 AND `ScriptName` = '';

-- Restore combat behavior for Ironroot Lasher.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33526 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33526 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33526 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33526, 0, 0, 0, 16, 0, 100, 16, 63240, 39, 3000, 3000, 0, 11, 63240, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Ironroot Thorns 10' FROM `creature_template` WHERE `entry` = 33526 AND `ScriptName` = ''
UNION ALL SELECT 33526, 0, 1, 0, 16, 0, 100, 34, 63553, 39, 3000, 3000, 0, 11, 63553, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Ironroot Thorns 25' FROM `creature_template` WHERE `entry` = 33526 AND `ScriptName` = '';

-- Restore combat behavior for Nature's Blade.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33527 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33527 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33527 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33527, 0, 0, 0, 0, 0, 100, 16, 4000, 6000, 8000, 12000, 0, 11, 63247, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Living Tsunami 10' FROM `creature_template` WHERE `entry` = 33527 AND `ScriptName` = ''
UNION ALL SELECT 33527, 0, 1, 0, 0, 0, 100, 34, 4000, 6000, 8000, 12000, 0, 11, 63568, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Living Tsunami 25' FROM `creature_template` WHERE `entry` = 33527 AND `ScriptName` = '';

-- Restore combat behavior for Guardian of Life.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33528 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33528 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33528 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33528, 0, 0, 0, 0, 0, 100, 16, 4000, 6000, 8000, 12000, 0, 11, 63226, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Poison Breath 10' FROM `creature_template` WHERE `entry` = 33528 AND `ScriptName` = ''
UNION ALL SELECT 33528, 0, 1, 0, 0, 0, 100, 34, 4000, 6000, 8000, 12000, 0, 11, 63551, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Poison Breath 25' FROM `creature_template` WHERE `entry` = 33528 AND `ScriptName` = '';

-- Restore combat behavior for Faceless Horror.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33772 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33772 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33772, 0, 0, 0, 0, 0, 100, 0, 500, 500, 30000, 30000, 0, 11, 49576, 0, 0, 0, 0, 0, 17, 15, 90, 0, 0, 0, 0, 0, 'Faceless Horror - In Combat - Cast ''49576''' FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = ''
UNION ALL SELECT 33772, 0, 1, 0, 0, 0, 100, 0, 3000, 8000, 7000, 12000, 0, 11, 63722, 0, 0, 0, 0, 0, 17, 12, 65, 0, 0, 0, 0, 0, 'Faceless Horror - In Combat - Cast ''63722''' FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = ''
UNION ALL SELECT 33772, 0, 2, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 11, 63703, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Faceless Horror - On Aggro - Cast ''63703''' FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = ''
UNION ALL SELECT 33772, 0, 3, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 28, 63703, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Faceless Horror - On Evade - Remove Aura ''63703''' FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = ''
UNION ALL SELECT 33772, 0, 4, 5, 2, 0, 100, 1, 10, 30, 0, 0, 0, 11, 63710, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Faceless Horror - Between 10-30% Health - Cast ''63710'' (No Repeat)' FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = ''
UNION ALL SELECT 33772, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 33806, 1, 300000, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Faceless Horror - Between 10-30% Health - Summon Creature ''Void Beast'' (No Repeat)' FROM `creature_template` WHERE `entry` = 33772 AND `ScriptName` = '';

-- Restore combat behavior for Twilight Adherent.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33818 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33818 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33818 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33818, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 15000, 25000, 0, 11, 64663, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Arcane Burst' FROM `creature_template` WHERE `entry` = 33818 AND `ScriptName` = ''
UNION ALL SELECT 33818, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 15000, 20000, 0, 11, 13704, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Psychic Scream' FROM `creature_template` WHERE `entry` = 33818 AND `ScriptName` = ''
UNION ALL SELECT 33818, 0, 2, 0, 14, 0, 100, 16, 70000, 39, 10000, 10000, 0, 11, 63760, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Greater Heal 10' FROM `creature_template` WHERE `entry` = 33818 AND `ScriptName` = ''
UNION ALL SELECT 33818, 0, 3, 0, 14, 0, 100, 34, 150000, 39, 10000, 10000, 0, 11, 61965, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Greater Heal 25' FROM `creature_template` WHERE `entry` = 33818 AND `ScriptName` = '';

-- Restore combat behavior for Twilight Frost Mage.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33819 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33819 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33819 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33819, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 15000, 25000, 0, 11, 64663, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Arcane Burst' FROM `creature_template` WHERE `entry` = 33819 AND `ScriptName` = ''
UNION ALL SELECT 33819, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 10000, 15000, 0, 11, 63758, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Frost Bolt Volley' FROM `creature_template` WHERE `entry` = 33819 AND `ScriptName` = ''
UNION ALL SELECT 33819, 0, 3, 0, 0, 0, 100, 0, 1000, 2000, 3000, 3500, 0, 11, 63913, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Frostbolt' FROM `creature_template` WHERE `entry` = 33819 AND `ScriptName` = '';

-- Restore combat behavior for Twilight Pyromancer.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33820 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33820 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33820 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33820, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 15000, 25000, 0, 11, 64663, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Arcane Burst' FROM `creature_template` WHERE `entry` = 33820 AND `ScriptName` = ''
UNION ALL SELECT 33820, 0, 1, 0, 0, 0, 100, 0, 1000, 2000, 3000, 3500, 0, 11, 63789, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Fireball' FROM `creature_template` WHERE `entry` = 33820 AND `ScriptName` = ''
UNION ALL SELECT 33820, 0, 2, 0, 0, 0, 100, 0, 5000, 10000, 15000, 20000, 0, 11, 63775, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Flamestrike' FROM `creature_template` WHERE `entry` = 33820 AND `ScriptName` = '';

-- Restore combat behavior for Twilight Guardian.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33822 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33822 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33822 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33822, 0, 0, 0, 0, 0, 100, 0, 3000, 8000, 10000, 15000, 0, 11, 52719, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Concussion Blow' FROM `creature_template` WHERE `entry` = 33822 AND `ScriptName` = ''
UNION ALL SELECT 33822, 0, 1, 0, 0, 0, 100, 0, 3000, 8000, 10000, 15000, 0, 11, 62317, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Devastate' FROM `creature_template` WHERE `entry` = 33822 AND `ScriptName` = ''
UNION ALL SELECT 33822, 0, 2, 0, 0, 0, 100, 0, 3000, 8000, 10000, 15000, 0, 11, 63757, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Thunderclap' FROM `creature_template` WHERE `entry` = 33822 AND `ScriptName` = '';

-- Restore combat behavior for Twilight Slayer.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33823 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33823 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33823 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33823, 0, 0, 0, 0, 0, 100, 0, 8000, 12000, 20000, 30000, 0, 11, 63784, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Bladestorm' FROM `creature_template` WHERE `entry` = 33823 AND `ScriptName` = ''
UNION ALL SELECT 33823, 0, 1, 0, 0, 0, 100, 0, 6000, 10000, 10000, 16000, 0, 11, 35054, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Mortal Strike' FROM `creature_template` WHERE `entry` = 33823 AND `ScriptName` = '';

-- Restore combat behavior for Twilight Shadowblade.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33824 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33824 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33824 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33824, 0, 1, 0, 0, 0, 100, 0, 6000, 8000, 12000, 16000, 0, 11, 63753, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Fan of Knives' FROM `creature_template` WHERE `entry` = 33824 AND `ScriptName` = '';

-- Restore combat behavior for Enslaved Fire Elemental.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 33838 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 33838 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 33838 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 33838, 0, 0, 0, 0, 0, 100, 0, 500, 500, 30000, 30000, 0, 11, 63778, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Fire Shield' FROM `creature_template` WHERE `entry` = 33838 AND `ScriptName` = '';

-- Restore combat behavior for Molten Colossus.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34069 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34069 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34069 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34069, 0, 0, 0, 0, 0, 100, 0, 3000, 8000, 12000, 20000, 0, 11, 64697, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Earthquake' FROM `creature_template` WHERE `entry` = 34069 AND `ScriptName` = ''
UNION ALL SELECT 34069, 0, 1, 0, 0, 0, 100, 0, 3000, 5000, 6000, 10000, 0, 11, 64698, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Pyroblast' FROM `creature_template` WHERE `entry` = 34069 AND `ScriptName` = '';

-- Restore combat behavior for Forge Construct.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34085 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34085 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34085 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34085, 0, 0, 0, 0, 0, 100, 16, 3000, 5000, 8000, 10000, 0, 11, 64720, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Flame Emission 10' FROM `creature_template` WHERE `entry` = 34085 AND `ScriptName` = ''
UNION ALL SELECT 34085, 0, 1, 0, 0, 0, 100, 34, 3000, 5000, 8000, 10000, 0, 11, 64721, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Flame Emission 25' FROM `creature_template` WHERE `entry` = 34085 AND `ScriptName` = ''
UNION ALL SELECT 34085, 0, 2, 0, 0, 0, 100, 0, 500, 500, 60000, 60000, 0, 11, 64719, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Charge' FROM `creature_template` WHERE `entry` = 34085 AND `ScriptName` = '';

-- Restore combat behavior for Magma Rager.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34086 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34086 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34086 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34086, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 5000, 6000, 0, 11, 64773, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Fire Blast' FROM `creature_template` WHERE `entry` = 34086 AND `ScriptName` = ''
UNION ALL SELECT 34086, 0, 1, 0, 0, 0, 100, 0, 5000, 10000, 15000, 20000, 0, 11, 64746, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Superheated Winds' FROM `creature_template` WHERE `entry` = 34086 AND `ScriptName` = '';

-- Restore combat behavior for Champion of Hodir.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34133 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34133 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34133 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34133, 0, 0, 0, 0, 0, 100, 16, 6000, 10000, 15000, 20000, 0, 11, 64639, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Stomp 10' FROM `creature_template` WHERE `entry` = 34133 AND `ScriptName` = ''
UNION ALL SELECT 34133, 0, 1, 0, 0, 0, 100, 34, 6000, 10000, 15000, 20000, 0, 11, 64652, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Stomp 25' FROM `creature_template` WHERE `entry` = 34133 AND `ScriptName` = ''
UNION ALL SELECT 34133, 0, 2, 0, 0, 0, 100, 0, 10000, 15000, 15000, 25000, 0, 11, 64649, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Freezing Breath' FROM `creature_template` WHERE `entry` = 34133 AND `ScriptName` = '';

-- Restore combat behavior for Winter Revenant.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34134 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34134 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34134 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34134, 0, 0, 0, 0, 0, 100, 16, 4000, 6000, 10000, 15000, 0, 11, 64642, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Blizzard 10' FROM `creature_template` WHERE `entry` = 34134 AND `ScriptName` = ''
UNION ALL SELECT 34134, 0, 1, 0, 0, 0, 100, 34, 4000, 6000, 10000, 15000, 0, 11, 64653, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Blizzard 25' FROM `creature_template` WHERE `entry` = 34134 AND `ScriptName` = ''
UNION ALL SELECT 34134, 0, 2, 0, 0, 0, 100, 0, 10000, 15000, 10000, 15000, 0, 11, 64643, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Whirling Strike' FROM `creature_template` WHERE `entry` = 34134 AND `ScriptName` = '';

-- Restore combat behavior for Winter Rumbler.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34135 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34135 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34135 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34135, 0, 0, 0, 0, 0, 100, 16, 3000, 6000, 8000, 10000, 0, 11, 64645, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Cone of Cold 10' FROM `creature_template` WHERE `entry` = 34135 AND `ScriptName` = ''
UNION ALL SELECT 34135, 0, 1, 0, 0, 0, 100, 34, 3000, 6000, 8000, 10000, 0, 11, 64655, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Cone of Cold 25' FROM `creature_template` WHERE `entry` = 34135 AND `ScriptName` = ''
UNION ALL SELECT 34135, 0, 2, 0, 0, 0, 100, 16, 3000, 8000, 10000, 15000, 0, 11, 64647, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Snow Blindness 10' FROM `creature_template` WHERE `entry` = 34135 AND `ScriptName` = ''
UNION ALL SELECT 34135, 0, 3, 0, 0, 0, 100, 34, 3000, 8000, 10000, 15000, 0, 11, 64654, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Snow Blindness 25' FROM `creature_template` WHERE `entry` = 34135 AND `ScriptName` = '';

-- Restore combat behavior for Mechagnome Battletank.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34164 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34164 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34164 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34164, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 15000, 25000, 0, 11, 64692, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Flame Cannon' FROM `creature_template` WHERE `entry` = 34164 AND `ScriptName` = ''
UNION ALL SELECT 34164, 0, 1, 0, 0, 0, 100, 0, 500, 500, 15000, 25000, 0, 11, 64953, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Jump Attack' FROM `creature_template` WHERE `entry` = 34164 AND `ScriptName` = '';

-- Restore combat behavior for Rune Etched Sentry.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34196 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34196 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34196, 0, 0, 0, 0, 0, 100, 16, 10000, 15000, 15000, 25000, 0, 11, 64847, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Flame Jets 10' FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = ''
UNION ALL SELECT 34196, 0, 1, 0, 0, 0, 100, 34, 10000, 15000, 15000, 25000, 0, 11, 64988, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Flame Jets 25' FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = ''
UNION ALL SELECT 34196, 0, 2, 0, 0, 0, 100, 16, 5000, 10000, 5000, 10000, 0, 11, 64870, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lava Burst 10' FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = ''
UNION ALL SELECT 34196, 0, 3, 0, 0, 0, 100, 34, 5000, 10000, 5000, 10000, 0, 11, 64991, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lava Burst 25' FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = ''
UNION ALL SELECT 34196, 0, 4, 0, 0, 0, 100, 16, 5000, 10000, 5000, 10000, 0, 11, 64852, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Flaming Rune 10' FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = ''
UNION ALL SELECT 34196, 0, 5, 0, 0, 0, 100, 34, 5000, 10000, 5000, 10000, 0, 11, 64990, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Flaming Rune 25' FROM `creature_template` WHERE `entry` = 34196 AND `ScriptName` = '';

-- Restore combat behavior for Iron Mender.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34198 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34198 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34198, 0, 0, 0, 0, 0, 100, 16, 5000, 10000, 10000, 20000, 0, 11, 64918, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Electro Shock 10' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = ''
UNION ALL SELECT 34198, 0, 1, 0, 0, 0, 100, 34, 5000, 10000, 10000, 20000, 0, 11, 64971, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Electro Shock 25' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = ''
UNION ALL SELECT 34198, 0, 2, 0, 0, 0, 100, 16, 8000, 12000, 10000, 15000, 0, 11, 64903, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Fuse Lightning 10' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = ''
UNION ALL SELECT 34198, 0, 3, 0, 0, 0, 100, 34, 8000, 12000, 10000, 15000, 0, 11, 64970, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Fuse Lightning 25' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = ''
UNION ALL SELECT 34198, 0, 4, 0, 14, 0, 100, 16, 100000, 19, 15000, 20000, 0, 11, 64897, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Fuse Metal 10' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = ''
UNION ALL SELECT 34198, 0, 5, 0, 14, 0, 100, 34, 200000, 19, 15000, 20000, 0, 11, 64968, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Fuse Metal 25' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = ''
UNION ALL SELECT 34198, 0, 8, 0, 1, 0, 100, 16, 10000, 20000, 34000, 34000, 0, 11, 64768, 0, 0, 0, 0, 0, 19, 34190, 20, 0, 0, 0, 0, 0, 'Iron Mender - Out of Combat - Cast ''Lightning Channel'' (10 Player)' FROM `creature_template` WHERE `entry` = 34198 AND `ScriptName` = '';

-- Restore combat behavior for Runeforged Sentry.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34234 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34234 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34234, 0, 0, 0, 0, 0, 100, 16, 10000, 15000, 15000, 25000, 0, 11, 64847, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Flame Jets 10' FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = ''
UNION ALL SELECT 34234, 0, 1, 0, 0, 0, 100, 34, 10000, 15000, 15000, 25000, 0, 11, 64988, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Flame Jets 25' FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = ''
UNION ALL SELECT 34234, 0, 2, 0, 0, 0, 100, 16, 5000, 10000, 5000, 10000, 0, 11, 64870, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lava Burst 10' FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = ''
UNION ALL SELECT 34234, 0, 3, 0, 0, 0, 100, 34, 5000, 10000, 5000, 10000, 0, 11, 64991, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Lava Burst 25' FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = ''
UNION ALL SELECT 34234, 0, 4, 0, 0, 0, 100, 16, 5000, 10000, 5000, 10000, 0, 11, 64852, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Flaming Rune 10' FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = ''
UNION ALL SELECT 34234, 0, 5, 0, 0, 0, 100, 34, 5000, 10000, 5000, 10000, 0, 11, 64990, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Flaming Rune 25' FROM `creature_template` WHERE `entry` = 34234 AND `ScriptName` = '';

-- Restore combat behavior for Parts Recovery Technician.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34267 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34267 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34267 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34267, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 8000, 12000, 0, 11, 65071, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Mechano Kick' FROM `creature_template` WHERE `entry` = 34267 AND `ScriptName` = ''
UNION ALL SELECT 34267, 0, 1, 0, 14, 0, 100, 0, 50000, 29, 15000, 15000, 0, 11, 65070, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Defense Matrix' FROM `creature_template` WHERE `entry` = 34267 AND `ScriptName` = '';

-- Restore combat behavior for XR-949 Salvagebot.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34269 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34269 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34269 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34269, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 10000, 20000, 0, 11, 65099, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Deploy Salvage Saws' FROM `creature_template` WHERE `entry` = 34269 AND `ScriptName` = '';

-- Restore combat behavior for XB-488 Disposalbot.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 34273 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 34273 AND `source_type` = 0 AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 34273 AND `ScriptName` = '');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
SELECT 34273, 0, 0, 0, 0, 0, 100, 16, 5000, 10000, 8000, 12000, 0, 11, 65080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Cut Scrap Metal 10' FROM `creature_template` WHERE `entry` = 34273 AND `ScriptName` = ''
UNION ALL SELECT 34273, 0, 1, 0, 0, 0, 100, 34, 5000, 10000, 8000, 12000, 0, 11, 65104, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Cut Scrap Metal 25' FROM `creature_template` WHERE `entry` = 34273 AND `ScriptName` = ''
UNION ALL SELECT 34273, 0, 2, 0, 2, 0, 100, 1, 0, 25, 0, 0, 0, 11, 65084, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Self Destruct' FROM `creature_template` WHERE `entry` = 34273 AND `ScriptName` = '';
