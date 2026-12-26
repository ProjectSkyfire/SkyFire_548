-- A New Friend: warning at creation, Shu cast at 4s, burst at 4.8s,
-- jump at 6s, and next spout after the captured landing pause.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_shu_water_game' WHERE `entry`=65493;
DELETE FROM `spell_script_names` WHERE (`spell_id`=116696 AND `ScriptName`='spell_shu_spout_burst') OR (`spell_id`=128576 AND `ScriptName`='spell_shu_laugh_target');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(116696,'spell_shu_spout_burst'),
(128576,'spell_shu_laugh_target');
