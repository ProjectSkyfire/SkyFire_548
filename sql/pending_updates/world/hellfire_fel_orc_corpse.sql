-- Fel Orc Corpse: use the unit flags and Permanent Feign Death of the other corpses.
UPDATE `creature_template` SET `unit_flags` = 768, `unit_flags2` = 2048, `dynamicflags` = 0 WHERE `entry` = 17062;
DELETE FROM `creature_template_addon` WHERE `entry` = 17062;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(17062, 0, 0, 0, 1, 0, '29266');
