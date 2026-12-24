-- Spawn of the Deathly Usher and the destination of Teleport to Razelikh.
DELETE FROM `creature` WHERE `guid` = 8316698;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(8316698, 8816, 0, 1, 0, 0, 0, 0, -11116.7, -2897.25, 10.724, 5.61996, 300, 0, 0, 0, 0, 0, 0, 0, 0);
DELETE FROM `spell_target_position` WHERE `id` = 12885 AND `effIndex` = 0;
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(12885, 0, 0, -11235.3, -2832.14, 157.925, 4.71);
