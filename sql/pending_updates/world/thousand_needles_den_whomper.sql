-- Two-Tusk Takedown: spell 76488 on a Den Whomper.
DELETE FROM `creature_text` WHERE `entry` = 40959;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40959, 1, 0, 'No want trouble. Want gold.', 12, 0, 25, 0, 0, 0, 'Den Whomper - On Fake Treasure'),
(40959, 1, 1, 'This lots of gold! Me look other way.', 12, 0, 25, 0, 0, 0, 'Den Whomper - On Fake Treasure'),
(40959, 1, 2, 'Two-Tusk never give me treasure!', 12, 0, 25, 0, 0, 0, 'Den Whomper - On Fake Treasure'),
(40959, 1, 3, 'Want fight admiral? Lots of treasure. Me outa here!', 12, 0, 25, 0, 0, 0, 'Den Whomper - On Fake Treasure');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 40959;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 40959 AND `id` IN (4, 5, 6, 7);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(40959, 0, 4, 5, 8, 0, 100, 0, 76488, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Den Whomper - On SpellHit Fake Treasure - Set Faction 35'),
(40959, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Den Whomper - Linked To Id 4 - Combat Stop'),
(40959, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Den Whomper - Linked To Id 5 - Say Line 1'),
(40959, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Den Whomper - Linked To Id 6 - Despawn after 5 seconds');
