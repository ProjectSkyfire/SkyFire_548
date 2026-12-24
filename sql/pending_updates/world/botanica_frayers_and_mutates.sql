-- The Botanica: Taken from AzerothCore.
-- Five mob types of the Botanica had no AI, so Frayer Wildlings, Greater Frayers, Mutate Fleshlashers and Mutate
-- Fear-Shrieker never used their abilities and Frayers never shifted form. SmartAI rows of AzerothCore. The Lash of the
-- Greater Frayer and the Frayer Wildling is a normal and a heroic row because their heroic templates carry Lash 39122
-- (AzerothCore uses one row and relies on difficulty spell mapping, which these two spells do not have here).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (18587, 19513, 19557, 19598, 19608) AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (18587, 19513, 19557, 19598, 19608);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18587, 0, 0, 0, 1, 0, 100, 1, 500, 500, 0, 0, 0, 11, 34201, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Frayer - Out of Combat - Cast ''Shift Form'''),
(19513, 0, 0, 0, 0, 0, 100, 0, 8000, 24000, 28000, 36000, 0, 11, 30584, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Mutate Fear-Shrieker - In Combat - Cast ''Fear'''),
(19557, 0, 0, 0, 0, 0, 100, 4, 3950, 12050, 1200, 13600, 0, 11, 34644, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greater Frayer - In Combat - Cast ''Lash'' (Normal Dungeon)'),
(19557, 0, 1, 0, 0, 0, 100, 8, 3950, 12050, 1200, 13600, 0, 11, 39122, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Greater Frayer - In Combat - Cast ''Lash'' (Heroic Dungeon)'),
(19598, 0, 0, 0, 0, 0, 100, 0, 4850, 13350, 1100, 17900, 0, 11, 34351, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Mutate Fleshlasher - In Combat - Cast ''Vicious Bite'''),
(19608, 0, 0, 0, 0, 0, 100, 4, 3850, 11250, 1050, 14350, 0, 11, 34644, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Frayer Wildling - In Combat - Cast ''Lash'' (Normal Dungeon)'),
(19608, 0, 1, 0, 0, 0, 100, 8, 3850, 11250, 1050, 14350, 0, 11, 39122, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Frayer Wildling - In Combat - Cast ''Lash'' (Heroic Dungeon)');

-- Three spawns that both the AzerothCore and the TrinityCore sniffs have at the same spot. They complete #1685: a
-- Sunseeker Botanist, a Sunseeker Chemist and a Sunseeker Gene-Splicer.
DELETE FROM `creature` WHERE `guid` BETWEEN 8319553 AND 8319555;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(8319553, 18422, 553, 6, 0, 0, 0, 1, 158.94900, 369.89100, -5.30307, 0.471239, 7200, 0, 0, 0, 0, 0, 0, 0, 0),
(8319554, 19486, 553, 6, 0, 0, 0, 1, 152.06100, 369.71700, -5.30307, 0.785398, 7200, 0, 0, 0, 0, 0, 0, 0, 0),
(8319555, 19507, 553, 6, 0, 0, 0, 0, -177.09500, 378.24800, -17.60810, 5.183630, 7200, 0, 0, 0, 0, 0, 0, 0, 0);
