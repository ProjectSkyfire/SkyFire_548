-- Stronger Than Wood (29771): personal Jojo and plank-stack demonstration.
UPDATE `creature_template` SET `ScriptName`='npc_jojo_wood_scene'
WHERE `entry` IN (55478,57667,57669);
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (108827,108830) AND `ScriptName`='spell_jojo_wood_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(108827,'spell_jojo_wood_destination'),(108830,'spell_jojo_wood_destination');
DELETE FROM `spell_script_names` WHERE `spell_id`=108831 AND `ScriptName`='spell_jojo_wood_impact';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (108831,'spell_jojo_wood_impact');
-- Preserve the native reward cast, but hide its internal summon from rewards.
DELETE FROM `quest_reward_hidden_spell` WHERE `spell_id`=108827;
INSERT INTO `quest_reward_hidden_spell` (`spell_id`,`comment`)
VALUES (108827,'Stronger Than Wood: internal plank-stack scene summon');
