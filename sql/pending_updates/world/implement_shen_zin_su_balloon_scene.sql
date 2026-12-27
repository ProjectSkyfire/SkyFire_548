-- Native 18019: player seat 1, Aysa 0, Ji 2, spirit carriers 3 and 4.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_balloon_scene_vehicle' WHERE `entry`=55649;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_balloon_scene_platform',`npcflag`=`npcflag`|16777216 WHERE `entry`=55918;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_balloon_scene_giver' WHERE `entry`=56662;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_balloon_scene_actor' WHERE `entry` IN(56660,56661,56663,56676,57769,65102,65107,65476,65477);
-- The parked prop summons a personal ride instead of accepting passengers.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=55918 AND `spell_id`=46598;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES (55918,128815,2,0)
ON DUPLICATE KEY UPDATE `cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (128815,'spell_balloon_owner_summon');
-- The emerge spell uses nearby-entry targeting for the turtle model.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=114888 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,114888,0,0,31,0,3,57769,0,0,0,0,'','Balloon scene - target Shen-zin Su head');
