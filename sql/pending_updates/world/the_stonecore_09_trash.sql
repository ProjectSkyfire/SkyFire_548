-- The Stonecore trash: the Bruiser, the Unbound Earth Rager and the Imp had no script.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (42692, 43662, 43014) AND `AIName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (42692, 43662, 43014);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42692, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 11, 80180, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Stonecore Bruiser - On Aggro - Cast Body Slam on Aggro'),
(42692, 0, 1, 0, 0, 0, 100, 0, 4000, 4500, 12500, 15500, 0, 11, 80221, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Stonecore Bruiser - In Combat - Cast Beat Down'),
(42692, 0, 2, 0, 0, 0, 100, 0, 8000, 8500, 19000, 22000, 0, 11, 80195, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Stonecore Bruiser - In Combat - Cast Shockwave'),
(43662, 0, 0, 0, 0, 0, 100, 0, 100, 400, 1500, 2500, 0, 11, 81711, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Unbound Earth Rager - In Combat - Cast Fracture'),
(43014, 0, 0, 0, 0, 0, 100, 0, 0, 0, 1000, 2000, 0, 11, 80344, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Imp - In Combat - Cast Fel Firebolt');
