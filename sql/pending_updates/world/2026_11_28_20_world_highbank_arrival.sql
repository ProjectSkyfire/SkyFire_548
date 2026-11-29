-- Restore the Stormwind seaplane departure and Highbank arrival.
-- Creature GUIDs 1126000..1126099. Leave locales untouched.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`) VALUES
(1126000,44806,0,1,0,0,-8543.59,1268.99,4.62654,5.32325,120,0),
(1126001,50262,0,1,0,0,-8547.19,1273.76,-0.972512,0.802851,120,0),
(1126002,50300,0,1,256,0,-4934.78,-6730.38,31.708,1.39626,120,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1126000,0,0,65536,1,0,''),
(1126001,0,0,65536,1,0,''),
(1126002,0,0,0,1,0,'93393')
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_harbor_flintlocke' WHERE entry=44806;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_seaplane',npcflag=npcflag | 16777216 WHERE entry=50262;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_seaplane',VehicleId=1415,InhabitType=7,modelid1=26556,unit_flags=768,npcflag=0 WHERE entry=50266;
INSERT INTO `vehicle_template_accessory` (`entry`,`accessory_entry`,`seat_id`,`minion`,`description`,`summontype`,`summontimer`) VALUES
(50266,44806,0,1,'Flintlocke piloting his seaplane',6,0)
ON DUPLICATE KEY UPDATE `accessory_entry`=VALUES(`accessory_entry`),`seat_id`=VALUES(`seat_id`),`minion`=VALUES(`minion`),`description`=VALUES(`description`),`summontype`=VALUES(`summontype`),`summontimer`=VALUES(`summontimer`);
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(50262,93320,3,0)
ON DUPLICATE KEY UPDATE `spell_id`=VALUES(`spell_id`),`cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(93320,'spell_twilight_seaplane')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(93320,0,0,-8546.81,1273.95,-0.13,0.731991),
(93390,0,0,-4947.77,-6707.57,14.637,5.34462)
ON DUPLICATE KEY UPDATE `effIndex`=VALUES(`effIndex`),`target_map`=VALUES(`target_map`),`target_position_x`=VALUES(`target_position_x`),`target_position_y`=VALUES(`target_position_y`),`target_position_z`=VALUES(`target_position_z`),`target_orientation`=VALUES(`target_orientation`);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(44806,28832)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(49022,28832),
(44806,28238)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=28238,NextQuestId=0,OfferRewardText='You two are the last thing I expected to see fall from the sky. Highbank is under attack!' WHERE Id=28832;
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry=28832;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,28832,0,0,6,0,469,0,0,0,0,'','Seaplane departure progression'),
(19,0,28832,0,0,8,0,28238,0,0,0,0,'','Seaplane departure progression'),
(20,0,28832,0,0,6,0,469,0,0,0,0,'','Seaplane departure progression'),
(20,0,28832,0,0,8,0,28238,0,0,0,0,'','Seaplane departure progression')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
