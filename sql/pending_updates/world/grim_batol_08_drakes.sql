-- The Battered Red Drakes of the entrance: the drakes hang in nets until they are cut loose, then take one player on a ride over the camps below
-- where he drops Engulfing Flames, and put him down at the start again. The instance script summons the five drakes when the first player comes in and
-- does not again once the party has used them, so their static spawns go (the entry has no other spawn row and is summoned by instance_grim_batol):
--   221595 at (-440.726, -335.562), 221596 at (-443.129, -350.766), 221597 at (-436.038, -371.021), 221598 at (-450.401, -387.391) and
--   221599 at (-435.717, -387.115): the five points of the summon group of the 4.3.4 data, to the third decimal
DELETE FROM `creature` WHERE `guid` IN (221595, 221596, 221597, 221598, 221599) AND `map` = 670 AND `id` = 39294;
DELETE FROM `creature_addon` WHERE `guid` IN (221595, 221596, 221597, 221598, 221599);
DELETE FROM `creature_formations` WHERE `leaderGUID` IN (221595, 221596, 221597, 221598, 221599) OR `memberGUID` IN (221595, 221596, 221597, 221598, 221599);

DELETE FROM `creature_summon_groups` WHERE `summonerId` = 670 AND `summonerType` = 2 AND `groupId` = 0;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`) VALUES
(670, 2, 0, 39294, -440.726, -335.562, 268.816, 3.12414, 8, 0),
(670, 2, 0, 39294, -443.129, -350.766, 267.607, 2.58309, 8, 0),
(670, 2, 0, 39294, -436.038, -371.021, 269.048, 2.60054, 8, 0),
(670, 2, 0, 39294, -450.401, -387.391, 268.959, 1.15192, 8, 0),
(670, 2, 0, 39294, -435.717, -387.115, 267.796, 1.93731, 8, 0);

UPDATE `creature_template` SET `ScriptName` = 'npc_grim_batol_battered_red_drake', `spell1` = 74039, `InhabitType` = 7, `npcflag` = 16777216 WHERE `entry` = 39294;
UPDATE `creature_template` SET `ScriptName` = 'npc_grim_batol_shortcut_drake' WHERE `entry` = 42571;
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 39294 AND `auras` = '79377';

-- The drakes of the shortcut carry no vehicle: a click is a dummy spell that the script answers (after Forgemaster Throngus) with the way on
UPDATE `npc_spellclick_spells` SET `spell_id` = 75045 WHERE `npc_entry` = 42571 AND `spell_id` = 46598;

DELETE FROM `spell_script_names` WHERE `spell_id` = 74040 AND `ScriptName` = 'spell_grim_batol_engulfing_flames';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(74040, 'spell_grim_batol_engulfing_flames');

-- The ride: 22 points over the camps (the 4.3.4 data has the points of a spline of 89 seconds at 13 yards a second) and the way out
DELETE FROM `waypoint_data` WHERE `id` IN (392940, 392941);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(392940, 1, -442.339, -345.099, 277.725, 0, 0, 1, 0, 100, 0),
(392940, 2, -470.424, -328.906, 297.902, 0, 0, 1, 0, 100, 0),
(392940, 3, -534.66, -322.582, 301.79, 0, 0, 1, 0, 100, 0),
(392940, 4, -626.283, -381.116, 288.429, 0, 0, 1, 0, 100, 0),
(392940, 5, -674.802, -396.488, 322.509, 0, 0, 1, 0, 100, 0),
(392940, 6, -722.186, -463.837, 306.454, 0, 0, 1, 0, 100, 0),
(392940, 7, -714.264, -588.76, 331.732, 0, 0, 1, 0, 100, 0),
(392940, 8, -684.172, -676.049, 301.216, 0, 0, 1, 0, 100, 0),
(392940, 9, -635.101, -714.715, 302.454, 0, 0, 1, 0, 100, 0),
(392940, 10, -533.925, -731.773, 291.287, 0, 0, 1, 0, 100, 0),
(392940, 11, -462.137, -724.305, 288.454, 0, 0, 1, 0, 100, 0),
(392940, 12, -399.845, -697.885, 292.704, 0, 0, 1, 0, 100, 0),
(392940, 13, -389.738, -662.714, 301.537, 0, 0, 1, 0, 100, 0),
(392940, 14, -441.842, -673.3, 293.87, 0, 0, 1, 0, 100, 0),
(392940, 15, -533.564, -720.955, 297.954, 0, 0, 1, 0, 100, 0),
(392940, 16, -626.361, -689.462, 311.982, 0, 0, 1, 0, 100, 0),
(392940, 17, -678.448, -646.75, 322.648, 0, 0, 1, 0, 100, 0),
(392940, 18, -699.438, -607.642, 314.093, 0, 0, 1, 0, 100, 0),
(392940, 19, -723.594, -524.564, 308.871, 0, 0, 1, 0, 100, 0),
(392940, 20, -687.936, -424.911, 291.343, 0, 0, 1, 0, 100, 0),
(392940, 21, -538.736, -318.398, 292.593, 0, 0, 1, 0, 100, 0),
(392940, 22, -452.227, -357.594, 276.204, 0, 0, 1, 0, 100, 0),
(392941, 1, -443.708, -350.472, 285.946, 0, 0, 1, 0, 100, 0),
(392941, 2, -477.875, -344.184, 318.846, 0, 0, 1, 0, 100, 0),
(392941, 3, -532.654, -296.802, 356.041, 0, 0, 1, 0, 100, 0),
(392941, 4, -534.609, -281.175, 356.041, 0, 0, 1, 0, 100, 0);
DELETE FROM `creature_text` WHERE `entry` IN (39294);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39294, 0, 0, 'Welcome, friend.  Let''s ride through Grim Batol and strike a blow against Deathwing that he won''t soon forget!', 15, 0, 100, 0, 0, 0, 'Battered Red Drake - Group 0'),
(39294, 1, 0, '|TInterface\\Icons\\ability_mage_firestarter.blp:20|tUse |cFFFF0000|Hspell:74040|h[Engulfing Flames]|h|r to destroy the Twilight''s Hammer!', 42, 0, 100, 0, 0, 0, 'Battered Red Drake - Group 1');
