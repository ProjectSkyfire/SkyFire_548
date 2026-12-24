-- Black Temple: trash that had no AI. Taken from AzerothCore.
-- Ashtongue Primalist in Black Temple.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 22847;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 22847;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(22847, 0, 0, 0, 0, 0, 100, 0, 0, 6000, 12000, 15000, 0, 11, 41187, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Ashtongue Primalist - In Combat - Cast Multi-Shot'),
(22847, 0, 1, 0, 0, 0, 100, 0, 0, 1000, 2000, 2000, 0, 11, 41188, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Ashtongue Primalist - In Combat - Cast Shoot'),
(22847, 0, 2, 0, 9, 0, 100, 0, 0, 5, 15000, 15000, 0, 11, 39584, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Ashtongue Primalist - Withing Range 0-5yd - Cast Sweeping Wing Clip'),
(22847, 0, 3, 0, 0, 0, 100, 0, 0, 10000, 15000, 20000, 0, 11, 41186, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Ashtongue Primalist - In Combat - Cast Wyvern Sting (random target, no range limit)'),
(22847, 0, 4, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 39535, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Ashtongue Primalist - On Reset - Cast Summon Feral Spirit');

-- Storm Fury in Black Temple.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 22848;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 22848;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(22848, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 30000, 30000, 0, 11, 39582, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Storm Fury - In Combat - Cast Storm Blink (random target, no range limit)'),
(22848, 0, 1, 0, 0, 0, 100, 0, 6000, 6000, 30000, 30000, 0, 11, 39581, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Storm Fury - In Combat - Cast Storm Blink'),
(22848, 0, 2, 0, 0, 0, 100, 0, 17000, 17000, 30000, 30000, 0, 28, 39580, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Storm Fury - In Combat - Remove Aura Lightning Cloud');

-- Enslaved Servant in Black Temple.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 22965;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 22965;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(22965, 0, 0, 0, 0, 0, 100, 0, 6000, 15000, 15000, 20000, 0, 11, 41388, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Servant - In Combat - Cast Uppercut'),
(22965, 0, 1, 0, 0, 0, 100, 0, 0, 15000, 15000, 30000, 0, 11, 41389, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Enslaved Servant - In Combat - Cast Kidney Shot');

-- Bonechewer Taskmaster in Black Temple.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 23028;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 23028;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23028, 0, 0, 1, 0, 0, 100, 0, 5000, 15000, 14000, 14000, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Bonechewer Taskmaster - In Combat - Talk'),
(23028, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 67, 1, 3000, 3000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 'Bonechewer Taskmaster - In Combat - Create Timed Event'),
(23028, 0, 2, 0, 59, 0, 100, 0, 1, 0, 0, 0, 0, 11, 40851, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Bonechewer Taskmaster - On Timed Event - Cast Disgruntled');


DELETE FROM `creature_text` WHERE (`entry` = 23028 AND `groupid` = 0 AND `id` = 0) OR (`entry` = 23028 AND `groupid` = 0 AND `id` = 1) OR (`entry` = 23028 AND `groupid` = 0 AND `id` = 2) OR (`entry` = 23028 AND `groupid` = 0 AND `id` = 3);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(23028, 0, 0, 'I''ve seen female Gnomes hit harder than you!', 14, 0, 100, 0, 0, 0, 'Bonechewer Taskmaster'),
(23028, 0, 1, 'If you don''t start throwing some real punches, you''ll be cleaning the drake stalls for a year!', 14, 0, 100, 0, 0, 0, 'Bonechewer Taskmaster'),
(23028, 0, 2, 'Stop your slacking and fight like a true fel orc!', 14, 0, 100, 0, 0, 0, 'Bonechewer Taskmaster'),
(23028, 0, 3, 'You call that an offense? I''ve seen more offensive tallstriders!', 14, 0, 100, 0, 0, 0, 'Bonechewer Taskmaster');

-- Suffering Soul Fragment in Black Temple.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 23399;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 23399;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23399, 0, 0, 0, 0, 0, 100, 0, 0, 6000, 6000, 9000, 0, 11, 41245, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Suffering Soul Fragment - In Combat - Cast Soul Blast (random target, no range limit)');
