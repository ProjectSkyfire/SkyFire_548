-- Restore both optional delivery-cart trips using their native summon/boarding
-- spells and captured spline routes. Keep all shared display spawns in place.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_wandering_isle_delivery_transport'
WHERE `entry` IN(57710,57712,57208,57207,59497,59499,59496,59498);
UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216 WHERE `entry` IN(57710,59497);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN(57710,59497) AND `spell_id` IN(107784,114453);
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(57710,107784,1,0),(59497,114453,1,0);
DELETE FROM `spell_script_names` WHERE `spell_id` IN(107784,114453) AND `ScriptName`='spell_wandering_isle_delivery_boarding';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(107784,'spell_wandering_isle_delivery_boarding'),(114453,'spell_wandering_isle_delivery_boarding');
DELETE FROM `spell_target_position` WHERE `id` IN(107783,107784,114453,114454) AND `effIndex`=0;
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(107783,0,860,979.3733,2860.2925,88.29426,4.7822),
(107784,0,860,979.0695,2863.8682,87.95566,4.7822),
(114453,0,860,588.7031,3165.6399,88.93746,4.41568),
(114454,0,860,587.6146,3161.9185,89.39308,4.36332);
