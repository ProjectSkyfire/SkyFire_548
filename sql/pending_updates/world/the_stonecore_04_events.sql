-- The Stonecore events: Millhouse Manastorm's run through the first caves, the two area triggers that start Corborus' charge and Slabhide's
-- flight, and Quake, which does not touch anyone in the air.

-- 6070 starts Slabhide's flight into his cavern, 6076 Corborus' charge through the wall
DELETE FROM `areatrigger_scripts` WHERE `entry` IN (6070, 6076);
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(6070, 'at_sc_slabhide_intro'),
(6076, 'at_sc_corborus_intro');

DELETE FROM `spell_script_names` WHERE `spell_id` = 81008 AND `ScriptName` = 'spell_sc_quake';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(81008, 'spell_sc_quake');

-- Ring Wyrm Charge: Corborus' charge through the broken wall ends here (4.3.4 data)
DELETE FROM `spell_target_position` WHERE `id` = 81237 AND `effIndex` = 0;
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(81237, 0, 725, 1154.55, 878.843, 286, 4.82137);

-- Millhouse Manastorm
UPDATE `creature_template` SET `ScriptName` = 'npc_sc_millhouse_manastorm' WHERE `entry` = 43391;

DELETE FROM `creature_text` WHERE `entry` = 43391;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(43391, 0, 0, 'Follow me if you dare!', 14, 0, 100, 0, 0, 21783, 'Millhouse Manastorm - Flee 1'),
(43391, 0, 1, 'It''s time for a tactical retreat!', 14, 0, 100, 0, 0, 21784, 'Millhouse Manastorm - Flee 2'),
(43391, 0, 2, 'You''re gonna be sorry!', 14, 0, 100, 0, 0, 21785, 'Millhouse Manastorm - Flee 3'),
(43391, 0, 3, 'Don''t say I didn''t warn ya!', 14, 0, 100, 0, 0, 21786, 'Millhouse Manastorm - Flee 4'),
(43391, 1, 0, 'Ah-ha! I''ve got you right where I want you!', 14, 0, 100, 0, 0, 21787, 'Millhouse Manastorm - Last stand 1'),
(43391, 1, 1, 'Now... witness the full power of Millhouse Manastorm!', 14, 0, 100, 0, 0, 21788, 'Millhouse Manastorm - Last stand 2'),
(43391, 1, 2, 'Prison taught me one very important lesson, well, two if you count how to hold your soap, but yes! SURVIVAL!', 14, 0, 100, 0, 0, 21789, 'Millhouse Manastorm - Last stand 3');
