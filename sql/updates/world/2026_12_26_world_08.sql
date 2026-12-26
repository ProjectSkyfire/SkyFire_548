-- The native summons use the captured destinations and personal scene actors.
UPDATE `creature_template` SET `ScriptName` = 'npc_jojo_reed_scene'
WHERE `entry` IN (55021,57636,57638);
DELETE FROM `spell_script_names` WHERE `spell_id` = 108798 AND `ScriptName` = 'spell_jojo_reed_impact';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (108798,'spell_jojo_reed_impact');
DELETE FROM `spell_script_names` WHERE `spell_id` IN (108786,108808) AND `ScriptName` = 'spell_jojo_reed_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(108786,'spell_jojo_reed_destination'),(108808,'spell_jojo_reed_destination');
