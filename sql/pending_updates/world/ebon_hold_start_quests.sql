-- Prerequisites, the Mograine spawn and faction of the friendly Acherus NPCs.
UPDATE `quest_template` SET `PrevQuestId` = 12670 WHERE `Id` = 12680;
UPDATE `quest_template` SET `PrevQuestId` = 12678 WHERE `Id` = 12697;
UPDATE `quest_template` SET `PrevQuestId` = 12720 WHERE `Id` = 12723;
UPDATE `quest_template` SET `PrevQuestId` = 12723 WHERE `Id` = 12725;
UPDATE `quest_template` SET `PrevQuestId` = 12738 WHERE `Id` IN (12739, 12742, 12743, 12744, 12745, 12746, 12747, 12748, 12749, 12750);
UPDATE `quest_template` SET `PrevQuestId` = 12751 WHERE `Id` = 12754;
UPDATE `quest_template` SET `PrevQuestId` = 12757 WHERE `Id` = 12778;
UPDATE `quest_template` SET `PrevQuestId` = 12800 WHERE `Id` = 12801;
DELETE FROM `creature` WHERE `guid` = 8402239;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(8402239, 31084, 0, 1, 0, 0, 0, 1, 2375.38, -5650.72, 382.523, 0.575959, 300, 0, 0, 0, 0, 0, 0, 0, 0); -- Highlord Darion Mograine
UPDATE `creature_template` SET `faction_A` = 35, `faction_H` = 35 WHERE `entry` IN (27928, 28486);
UPDATE `creature_template` SET `faction_A` = 2082, `faction_H` = 2082 WHERE `entry` IN (28488, 28500);
UPDATE `creature_template` SET `faction_A` = 2083, `faction_H` = 2083 WHERE `entry` IN (29203, 29205, 29207, 29208);
DELETE FROM `creature_questender` WHERE `id` = 27928 AND `quest` = 12781;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(27928, 12781);
