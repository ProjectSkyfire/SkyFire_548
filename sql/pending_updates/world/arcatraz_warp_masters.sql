-- The Arcatraz: Taken from AzerothCore.
-- The two Negaton Warp-Masters had no AI, so they never summoned their Negaton Field (the field that heals void
-- creatures) and never said the warning line. SmartAI rows and the emote text of AzerothCore.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 20873 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 20873;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(20873, 0, 0, 1, 0, 0, 100, 0, 15000, 22000, 15000, 22000, 0, 11, 36813, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Negaton Warp-Master - In Combat - Cast ''Summon Negaton Field'''),
(20873, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Negaton Warp-Master - On Link - Say Line 0');

DELETE FROM `creature_text` WHERE `entry` = 20873;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(20873, 0, 0, 'Void energy gathers at the base of the %s!', 16, 0, 100, 0, 0, 0, 'Negaton Warp-Master - Summon Negaton Field');

-- Spawns that both the AzerothCore and the TrinityCore sniffs have and this map lacked: two Entropic Eyes (none here,
-- 2 in AzerothCore and 3 in TrinityCore; the first stands where a Death Watcher already is, as in the TrinityCore
-- sniff), two Eredar Soul-Eaters (the sniffs have 2 to 3; the one here stands where neither sniff has one) and the
-- second Unbound Devastator.
DELETE FROM `creature` WHERE `guid` BETWEEN 8319556 AND 8319560;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(8319556, 20868, 552, 6, 0, 0, 0, 0, 244.46400, -156.90300, -10.02110, 0.102379, 7200, 7.5, 0, 0, 0, 1, 0, 0, 0),
(8319557, 20868, 552, 6, 0, 0, 0, 0, 257.83000, -125.83700, -10.03990, 0.301955, 7200, 0, 0, 0, 0, 0, 0, 0, 0),
(8319558, 20879, 552, 6, 0, 0, 0, 1, 285.51900, 146.15500, 22.31180, 5.794490, 7200, 0, 0, 0, 0, 0, 0, 0, 0),
(8319559, 20879, 552, 6, 0, 0, 0, 1, 305.73600, 148.05900, 24.86330, 3.979350, 7200, 0, 0, 0, 0, 0, 0, 0, 0),
(8319560, 20881, 552, 6, 0, 0, 0, 1, 148.05000, 146.99400, 20.89820, 6.265730, 7200, 0, 0, 0, 0, 0, 0, 0, 0);
