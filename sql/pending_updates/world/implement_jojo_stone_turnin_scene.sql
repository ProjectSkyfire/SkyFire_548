-- Stronger Than Stone: captured personal actors, summon destinations and impact.
UPDATE `creature_template` SET `ScriptName`='npc_jojo_stone_scene'
WHERE `entry` IN (55585,57668,57670);
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (108847,108845) AND `ScriptName`='spell_jojo_stone_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(108847,'spell_jojo_stone_destination'),(108845,'spell_jojo_stone_destination');
DELETE FROM `spell_script_names`
WHERE `spell_id`=108846 AND `ScriptName`='spell_jojo_stone_impact';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`)
VALUES (108846,'spell_jojo_stone_impact');
INSERT IGNORE INTO `quest_reward_hidden_spell` (`spell_id`,`comment`)
VALUES (108847,'Stronger Than Stone: internal personal stone demonstration');

-- Deplete collected blocks and keep their existing respawn timers.
UPDATE `gameobject_template` SET `data3`=1 WHERE `entry`=209665 AND `type`=3;
-- Remove only the audited identical copies at the same position and phase.
DELETE FROM `gameobject` WHERE `map`=860 AND `id`=209665
AND `phaseId`=0 AND `phaseGroup`=0 AND `guid` IN(88651,88741);
