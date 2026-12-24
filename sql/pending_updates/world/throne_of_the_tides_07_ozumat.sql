-- Ozumat and Neptulon: the scripts, the invaders, the texts and the loot, which lies in Neptulon's cache.
UPDATE `creature_template` SET `ScriptName` = 'npc_neptulon' WHERE `entry` = 40792;
UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` IN (40792, 49094);
UPDATE `creature_template` SET `ScriptName` = 'npc_ozumat' WHERE `entry` = 44566;
UPDATE `creature_template` SET `ScriptName` = 'npc_vicious_mindlasher' WHERE `entry` = 44715;
UPDATE `creature_template` SET `ScriptName` = 'npc_unyielding_behemoth' WHERE `entry` = 44648;
UPDATE `creature_template` SET `ScriptName` = 'npc_faceless_sapper' WHERE `entry` = 44752;
UPDATE `creature_template` SET `ScriptName` = 'npc_blight_of_ozumat' WHERE `entry` IN (44801, 44834);

DELETE FROM `creature_text` WHERE `entry` IN (40792);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40792, 0, 0, 'Ahh - my fearless assistants, I assume.', 14, 0, 100, 0, 0, 19469, 'Neptulon - Intro 1'),
(40792, 1, 0, 'You may yet regret your presence here.', 14, 0, 100, 0, 0, 19470, 'Neptulon - Intro 2'),
(40792, 2, 0, 'As I purify these waters, the servants of filth will surely be stirred. Beware!', 14, 0, 100, 0, 0, 19471, 'Neptulon - Purify Waters 1'),
(40792, 3, 0, 'Patience, guests. The waters are nearly cleansed.', 14, 0, 100, 0, 0, 19475, 'Neptulon - Purify Waters 2'),
(40792, 4, 0, 'The beast has returned! It must not pollute my waters!', 14, 0, 100, 0, 0, 19476, 'Neptulon to Player'),
(40792, 5, 0, 'Augh... Their filthiness stains me!', 14, 0, 100, 0, 0, 19472, 'Neptulon to Player'),
(40792, 6, 0, 'My waters are cleansed! Drink in their power!', 14, 0, 100, 0, 0, 19478, 'Neptulon to Player'),
(40792, 7, 0, 'Behold the power of pure water!', 14, 0, 100, 0, 0, 19477, 'Neptulon to Player'),
(40792, 8, 0, 'Ozumat is vulnerable, strike now!', 41, 0, 100, 0, 0, 19477, 'Neptulon to Player'),
(40792, 9, 0, 'My waters are cleansed! Drink in their power!', 14, 0, 100, 0, 0, 19478, 'VO_TT_Neptulon_Fight07'),
(40792, 10, 0, 'Your kind... cannot be... trusted.', 14, 0, 100, 0, 0, 19479, 'VO_TT_Neptulon_Fight08'),
(40792, 11, 0, 'You are unworthy of my domain...', 14, 0, 100, 0, 0, 19480, 'VO_TT_Neptulon_Fight09'),
(40792, 11, 1, 'My attention... was wasted on you...', 14, 0, 100, 0, 0, 19481, 'VO_TT_Neptulon_Fight10'),
(40792, 12, 0, 'My realm has at last been cleansed of the vile filth.', 14, 0, 100, 0, 0, 19482, 'VO_TT_Neptulon_Fight11'),
(40792, 13, 0, 'You are free to take your leave.', 14, 0, 100, 0, 0, 19483, 'VO_TT_Neptulon_Fight12');

-- The caches had no loot id and the normal one was not selectable.
UPDATE `gameobject_template` SET `data1` = `entry`, `flags` = 0, `faction` = 0 WHERE `entry` IN (205216, 207973);

DELETE FROM `gameobject_loot_template` WHERE `entry` IN (205216, 207973);
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(205216, 55250, 0, 1, 1, 1, 1),
(205216, 55251, 0, 1, 1, 1, 1),
(205216, 55252, 0, 1, 1, 1, 1),
(205216, 55256, 0, 1, 1, 1, 1),
(205216, 55258, 0, 1, 1, 1, 1),
(205216, 55259, 0, 1, 1, 1, 1),
(205216, 55249, 0, 1, 2, 1, 1),
(205216, 55253, 0, 1, 2, 1, 1),
(205216, 55254, 0, 1, 2, 1, 1),
(205216, 55255, 0, 1, 2, 1, 1),
(207973, 52078, 100, 1, 0, 1, 1),
(207973, 56282, 0, 1, 1, 1, 1),
(207973, 56284, 0, 1, 1, 1, 1),
(207973, 56285, 0, 1, 1, 1, 1),
(207973, 56288, 0, 1, 1, 1, 1),
(207973, 56289, 0, 1, 1, 1, 1),
(207973, 56290, 0, 1, 1, 1, 1),
(207973, 56281, 0, 1, 2, 1, 1),
(207973, 56283, 0, 1, 2, 1, 1),
(207973, 56286, 0, 1, 2, 1, 1),
(207973, 56291, 0, 1, 2, 1, 1);
