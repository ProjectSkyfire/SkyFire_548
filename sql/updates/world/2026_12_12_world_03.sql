-- Restore Duskwood quest actors, item targeting, and quest-specific visibility.
-- https://www.wowhead.com/mop-classic/npc=43861/sven-yorgen
-- https://www.wowhead.com/mop-classic/quest=26727/the-embalmers-revenge
-- https://www.wowhead.com/mop-classic/quest=26754/morbents-bane
-- https://www.wowhead.com/mop-classic/quest=26777/soothing-spirits

-- Keep the current Darkshire service spawns and remove their legacy duplicates.
DELETE FROM `creature` WHERE (`guid`=5761 AND `id`=228) OR (`guid`=5767 AND `id`=272);

-- Sven becomes visible through Raven Hill's existing quest-invisibility detection.
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`)
VALUES (43861,0,0,0,257,0,'49415')
ON DUPLICATE KEY UPDATE `auras`=IF(FIND_IN_SET('49415',REPLACE(COALESCE(`auras`,''),' ',',')),`auras`,TRIM(CONCAT(COALESCE(`auras`,''),' 49415')));
DELETE FROM `creature` WHERE `guid`=9003100 AND `id`=43861;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`)
VALUES (9003100,43861,0,1,0,0,0,0,-10763.8,339.096,37.9671,6,120,0,0,0,0,0,0,0,0);
UPDATE `quest_template` SET `PrevQuestId`=26760 WHERE `Id`=26723 AND `PrevQuestId`=0;
UPDATE `quest_template` SET `NextQuestIdChain`=26723 WHERE `Id`=26760 AND `NextQuestIdChain`=0;

-- The quest version of Stitches belongs to the attack on Darkshire.
UPDATE `creature_template` SET `minlevel`=23,`maxlevel`=23,`faction_A`=14,`faction_H`=14,`mindmg`=30,`maxdmg`=45,`baseattacktime`=2000,`Health_mod`=5,`dmg_multiplier`=1,`AIName`='SmartAI' WHERE `entry`=43862;
DELETE FROM `creature` WHERE `guid`=9003101 AND `id`=43862;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`)
VALUES (9003101,43862,0,1,26727,0,0,0,-10555.466,-1159.266,28.0969,0,40,0,0,0,0,0,0,0,0);
INSERT IGNORE INTO `phase_area` (`AreaId`,`PhaseId`) VALUES (42,169),(42,26727);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=26727 AND `SourceEntry`=42;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
VALUES (26,26727,42,0,0,47,0,26727,10,0,0,0,0,'','Darkshire attack - The Embalmer''s Revenge active or ready to turn in');
DELETE FROM `spell_area` WHERE `spell`=82071 AND `area`=42;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`)
VALUES (82071,42,26727,0,0,0,2,1,8,0);
DELETE FROM `smart_scripts` WHERE `entryorguid`=43862 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES (43862,0,0,0,0,0,100,0,3000,3000,3000,3000,0,11,3106,2,0,0,0,0,1,0,0,0,0,0,0,0,'Stitches - In combat - Aura of Rot');

-- The native dummy effects require their MoP quest scripts.
DELETE FROM `spell_script_names` WHERE (`spell_id`=82130 AND `ScriptName`='spell_q26754_morbents_bane') OR (`spell_id`=82198 AND `ScriptName`='spell_q26777_soothing_incense');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (82130,'spell_q26754_morbents_bane'),(82198,'spell_q26777_soothing_incense');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN(82130,82198);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`)
VALUES (13,1,82130,0,0,31,0,3,43761,0,0,0,0,'','Morbent''s Bane targets Morbent Fel'),
(13,1,82198,0,0,31,0,3,43923,0,0,0,0,'','Soothing incense targets Forlorn Spirits');

-- Credit comes from soothing a living spirit, rather than summoning an empty cloud.
DELETE FROM `smart_scripts` WHERE (`entryorguid`=43923 AND `source_type`=0 AND `id`=1 AND `event_type`=8 AND `event_param1`=82198) OR (`entryorguid`=4392500 AND `source_type`=9);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES (4392500,9,0,0,0,0,100,0,2000,2000,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Soothing Incense Cloud - After two seconds - Despawn');
