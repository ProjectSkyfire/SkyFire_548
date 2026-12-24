-- Auchenai Crypts: Taken from AzerothCore.
-- The six Angered Skeletons had no AI, so they never cast Infuriate (the enrage when hit by a critical strike).
-- One SmartAI row of AzerothCore. Pool of Souls
-- is not spawned on purpose: it casts Grasp of Death (instant kill) at players in line of sight, which needs a look in
-- game first.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 18524 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 18524;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18524, 0, 0, 0, 1, 0, 100, 1, 500, 500, 0, 0, 0, 11, 32885, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Angered Skeleton - Out of Combat - Cast ''Infuriate''');
