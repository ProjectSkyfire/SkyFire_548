-- Restore the faction squads and their confrontation on the Citadel ramp.
-- Keep the escort private and preserve recovery through the upper quest hubs.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1133100,46076,0,1,302,0,0,0,-4405.82,-4489.63,207.718,2.384,300,0,0),
(1133101,46117,0,1,303,0,34896,0,-4405.82,-4488.63,207.718,2.384,60,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1133100,0,0,0,1,0,NULL),
(1133101,0,0,0,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
UPDATE `creature_template` SET npcflag=1,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_dispatcher' WHERE entry=46076;
UPDATE `creature_template` SET npcflag=1,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_dispatcher' WHERE entry=46117;
UPDATE `creature_template` SET npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_squad' WHERE entry=46114;
UPDATE `creature_template` SET npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_squad' WHERE entry=46119;
UPDATE `creature_template` SET npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_squad_actor' WHERE entry=46113;
UPDATE `creature_template` SET npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_squad_actor' WHERE entry=46118;
UPDATE `creature_template` SET npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_citadel_squad_actor' WHERE entry=46163;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(46114,0,0,'We should move out, $n. Up the ramp and then straight to Master Shaw.',12,0,100.0,66,0,0,'Citadel squad confrontation'),
(46114,1,0,'Wait! Do you hear something?',12,0,100.0,6,0,0,'Citadel squad confrontation'),
(46114,2,0,'Cho''gall!',12,0,100.0,397,0,23202,'Citadel squad confrontation'),
(46114,3,0,'Kill him!',14,0,100.0,15,0,0,'Citadel squad confrontation'),
(46119,0,0,'Let''s move out quickly, $n. Up the ramp and straight to Garona.',12,0,100,0,0,0,'Citadel squad confrontation'),
(46119,1,0,'Wait! Do you hear something?',12,0,100,0,0,0,'Citadel squad confrontation'),
(46119,2,0,'Cho''gall!',12,0,100,0,0,0,'Citadel squad confrontation'),
(46119,3,0,'Kill him!',14,0,100,15,0,0,'Citadel squad confrontation')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4922,169,'Normal world'),
(4922,302,'Citadel squad awaiting its escort'),
(4922,303,'Citadel squad awaiting its escort'),
(5472,169,'Normal world'),
(5472,302,'Citadel squad awaiting its escort'),
(5472,303,'Citadel squad awaiting its escort'),
(5473,169,'Normal world'),
(5473,302,'Citadel squad awaiting its escort'),
(5473,303,'Citadel squad awaiting its escort'),
(5563,169,'Normal world'),
(5563,302,'Citadel squad awaiting its escort'),
(5563,303,'Citadel squad awaiting its escort')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=26 AND SourceGroup IN(302,303) AND SourceEntry IN(4922,5472,5473,5563);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,302,4922,0,0,9,0,27502,0,0,0,0,'','Citadel escort stage'),
(26,302,4922,0,0,6,0,469,0,0,0,0,'','Citadel escort stage'),
(26,303,4922,0,0,9,0,27503,0,0,0,0,'','Citadel escort stage'),
(26,303,4922,0,0,6,0,67,0,0,0,0,'','Citadel escort stage'),
(26,302,5472,0,0,9,0,27502,0,0,0,0,'','Citadel escort stage'),
(26,302,5472,0,0,6,0,469,0,0,0,0,'','Citadel escort stage'),
(26,303,5472,0,0,9,0,27503,0,0,0,0,'','Citadel escort stage'),
(26,303,5472,0,0,6,0,67,0,0,0,0,'','Citadel escort stage'),
(26,302,5473,0,0,9,0,27502,0,0,0,0,'','Citadel escort stage'),
(26,302,5473,0,0,6,0,469,0,0,0,0,'','Citadel escort stage'),
(26,303,5473,0,0,9,0,27503,0,0,0,0,'','Citadel escort stage'),
(26,303,5473,0,0,6,0,67,0,0,0,0,'','Citadel escort stage'),
(26,302,5563,0,0,9,0,27502,0,0,0,0,'','Citadel escort stage'),
(26,302,5563,0,0,6,0,469,0,0,0,0,'','Citadel escort stage'),
(26,303,5563,0,0,9,0,27503,0,0,0,0,'','Citadel escort stage'),
(26,303,5563,0,0,6,0,67,0,0,0,0,'','Citadel escort stage')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(45796,27502),
(45675,27503)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(45796,27636),
(45675,27638)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
