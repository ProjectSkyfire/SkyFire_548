-- Marsh Fire Bunny (41628).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 41628;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 41628;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(41628, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 11, 77789, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Marsh Fire Bunny - On Respawn - Cast Marsh Fire'),
(41628, 0, 1, 2, 8, 0, 100, 0, 77571, 0, 2000, 2000, 0, 33, 41628, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Marsh Fire Bunny - On Spell Hit - Give Kill Credit'),
(41628, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 28, 77789, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Marsh Fire Bunny - Linked - Remove Marsh Fire'),
(41628, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Marsh Fire Bunny - Linked - Despawn');
