-- Ithis Moonwarden's gossip option had no action.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 38263;
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcflag` = 1 WHERE `MenuID` = 11044 AND `OptionID` = 0;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 38263;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(38263, 0, 0, 1, 62, 0, 100, 0, 11044, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Ithis Moonwarden - On Gossip Option 0 Selected - Close Gossip'),
(38263, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 62, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, -7194, -2317.5, -226.5, 4.0, 'Ithis Moonwarden - Linked - Teleport the player to the Eastern Crystal Pylon');
