-- The Underbog: Taken from AzerothCore.
-- The 55 Underbog Frenzies had no AI and no addon, so they never cast Pierce Armor, never ran, and did not carry the
-- Double Attack aura and the stealth detection aura the creature has in AzerothCore. SmartAI rows and addon of
-- AzerothCore; the heroic template (21943) gets its own addon row because the heroic template is the one the addon is
-- read from in heroic mode.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 20465 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 20465;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(20465, 0, 0, 0, 0, 0, 100, 0, 1200, 9600, 15350, 17000, 0, 11, 12097, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Underbog Frenzy - In Combat - Cast ''Pierce Armor'''),
(20465, 0, 1, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Underbog Frenzy - On Respawn - Set Run On');

DELETE FROM `creature_template_addon` WHERE `entry` IN (20465, 21943);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(20465, 0, 0, 0, 0, 0, '18943 18950'),
(21943, 0, 0, 0, 0, 0, '18943 18950');
