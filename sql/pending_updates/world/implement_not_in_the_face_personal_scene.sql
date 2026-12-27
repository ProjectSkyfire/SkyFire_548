-- Not in the Face! (29774): personal Shu/Wugou scene and owner-only splash.
UPDATE `creature_template` SET `ScriptName`='npc_shu_dailo' WHERE `entry`=55556;
UPDATE `creature_template` SET `ScriptName`='npc_shu_wugou_scene' WHERE `entry`=55558;
UPDATE `creature_template` SET `ScriptName`='npc_wugou_wake_actor' WHERE `entry` IN (55539,60916);
DELETE FROM `spell_script_names` WHERE `spell_id` IN (104017,118036) AND `ScriptName`='spell_wugou_personal_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(104017,'spell_wugou_personal_destination'),(118036,'spell_wugou_personal_destination');
DELETE FROM `spell_script_names` WHERE `spell_id`=118027 AND `ScriptName`='spell_wugou_personal_splash';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (118027,'spell_wugou_personal_splash');
