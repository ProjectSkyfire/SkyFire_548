-- Black Temple trash: bind the Angered Soul Fragment's script and the Angered Soul Fragment and Illidari Nightlord
-- spell scripts.
UPDATE `creature_template` SET `ScriptName` = 'npc_angered_soul_fragment' WHERE `entry` = 23398;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_soul_fragment_anger', 'spell_illidari_nightlord_shadow_inferno');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(41986, 'spell_soul_fragment_anger'),
(39645, 'spell_illidari_nightlord_shadow_inferno');
