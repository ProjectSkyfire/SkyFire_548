-- Silvermoon City: Gez'li (Shaman Trainer) and Alsudar the Bastion (Warrior Trainer) also start the class quests
-- "The Dreamseeker Calls" (27280), "Meet with Kardris Dreamseeker" (28301), "Grezz Ragefist" (27281) and "Meet with
-- Grezz Ragefist" (28290), but neither was spawned, so these could not be taken in Silvermoon City. Their quest relations already
-- exist.
DELETE FROM `creature` WHERE `guid` IN (9311606, 9311607);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(9311606, 16661, 530, 1, 0, 0, 0, 0, 9703.72, -7269.51, 16.2637, 1.51844, 300, 0, 0, 0, 0, 0, 0, 0, 0),
(9311607, 43009, 530, 1, 0, 0, 0, 1, 9850.12, -7383.95, 18.6935, 4.60767, 300, 0, 0, 0, 0, 0, 0, 0, 0);
