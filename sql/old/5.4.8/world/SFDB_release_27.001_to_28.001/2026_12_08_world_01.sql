-- Later Redridge quest-giver stages (issue #1555).
UPDATE `quest_template` SET `PrevQuestId`=26694 WHERE `Id`=26708;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_everstill_questgiver',`npcflag`=`npcflag` | 2 WHERE `entry` IN (43607,43733);

-- Danforth stands beside Keeshan in Shalewind Canyon. Troteman arrives
-- after Doane and then receives the tank mission at Keeshan's Post.
SET @RedridgeStageGuid := (SELECT COALESCE(MAX(`guid`),0) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@RedridgeStageGuid := @RedridgeStageGuid + 1),43607,0,1,0,0,-9634,-3473,122.04,2,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=43607 AND `map`=0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@RedridgeStageGuid := @RedridgeStageGuid + 1),43733,0,1,0,0,-9639,-3470,122.04,2,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=43733 AND `map`=0 AND `position_x` < -9400);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@RedridgeStageGuid := @RedridgeStageGuid + 1),43733,0,1,0,0,-9145,-2980,122.04,2,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=43733 AND `map`=0 AND `position_x` > -9400);
