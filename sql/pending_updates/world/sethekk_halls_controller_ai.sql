-- Sethekk Halls: trash that had no AI. Taken from AzerothCore.
-- Time-Lost Controller in Sethekk Halls.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 18327;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 18327;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18327, 0, 0, 0, 4, 0, 15, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Time-Lost Controller - On Aggro - Say Line 0'),
(18327, 0, 1, 0, 0, 0, 100, 0, 8400, 23200, 9700, 32600, 0, 11, 35013, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Time-Lost Controller - In Combat - Cast ''Shrink''');
DELETE FROM `creature_text` WHERE (`entry` = 18327 AND `groupid` = 0 AND `id` = 0) OR (`entry` = 18327 AND `groupid` = 0 AND `id` = 1) OR (`entry` = 18327 AND `groupid` = 0 AND `id` = 2) OR (`entry` = 18327 AND `groupid` = 0 AND `id` = 3) OR (`entry` = 18327 AND `groupid` = 0 AND `id` = 4);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(18327, 0, 0, 'In Terokk''s name!', 12, 0, 100, 0, 0, 0, 'Sethekk Halls Trash'),
(18327, 0, 1, 'Protect the Veil!', 12, 0, 100, 0, 0, 0, 'Sethekk Halls Trash'),
(18327, 0, 2, 'Darkfire -- avenge us!', 12, 0, 100, 0, 0, 0, 'Sethekk Halls Trash'),
(18327, 0, 3, 'Ssssekk-sara Rith-nealaak!', 12, 0, 100, 0, 0, 0, 'Sethekk Halls Trash'),
(18327, 0, 4, 'Arak-ha!', 12, 0, 100, 0, 0, 0, 'Sethekk Halls Trash');
