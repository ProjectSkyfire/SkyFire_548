-- Beauty: her script and the one of her puppies (Lucky, Spot and Buster), and the Magma Spit that rains down when it ends. She has no texts, only sounds.
UPDATE `creature_template` SET `ScriptName` = 'boss_beauty' WHERE `entry` = 39700 AND `AIName` = '' AND `ScriptName` = '';
UPDATE `creature_template` SET `ScriptName` = 'npc_beauty_puppy' WHERE `entry` IN (40008, 40011, 40013) AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `spell_script_names` WHERE `spell_id` IN (76031);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76031, 'spell_beauty_magma_spit');
