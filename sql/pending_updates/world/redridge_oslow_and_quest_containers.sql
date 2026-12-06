-- Quest containers must allow interaction; their quest-only loot entries already exist.
UPDATE `gameobject_template` SET `flags`=`flags` & ~4
WHERE `entry` IN (204350,204352) AND `type`=3;

-- Saving Foreman Oslow: owned ettin companion and the shared bridge rescue scene.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_foreman_oslow' WHERE `entry`=341;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_redridge_subdued_ettin' WHERE `entry`=43197;
UPDATE `creature_template` SET `unit_flags`=`unit_flags` | 768,`MovementType`=0 WHERE `entry`=43196;
DELETE FROM `spell_script_names` WHERE `spell_id`=80704 AND `ScriptName`='spell_redridge_ettin_control_orb';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (80704,'spell_redridge_ettin_control_orb');
