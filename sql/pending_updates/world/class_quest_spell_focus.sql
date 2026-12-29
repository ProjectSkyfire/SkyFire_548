-- Spell focus objects that class quest spells need next to their target. Without them the cast fails with "Requires".
-- Shaman: Sapta Sight (8202, 8898; focus 63), Water Sample (9586, 9583; focus 224, 226).
-- Mage: Fill Deino's Flask (9052; focus 163), Create Witherbark Totem Bundle (9055; 164), Fill Azure Phial (29542; 1410).
-- Druid: Draw Water Sample (19565; focus 1004), Use Bauble and Combine Pendants (19719, 19720; 1043).
-- Paladin: Exorcise Spirits (23208; focus 1284). Warlock: Summon Felhunter (8712; focus 103).

DELETE FROM `gameobject_template` WHERE `entry` IN (103660, 107045, 107046, 184079);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `data0`, `data1`, `data3`) VALUES
(103660, 8, 0, 'Stone of Outer Binding Spell Focus', 2.18, 164, 3, 1),
(107045, 8, 0, 'Spring Well', 1, 226, 5, 1),
(107046, 8, 0, 'Quilboar Watering Hole', 1, 224, 25, 1),
(184079, 8, 0, 'Elrendar Falls Spell Focus', 1, 1410, 15, 1);

-- The Shrine of Remulos focus showed a piece of an unrelated raid model.
UPDATE `gameobject_template` SET `displayId` = 0 WHERE `entry` = 15885;

DELETE FROM `gameobject` WHERE `guid` IN (911566, 911567, 911568, 911637, 911638, 1061257, 1061258, 1061259, 1061260, 1061261, 1061262, 1061263)
    AND `id` IN (15885, 19464, 92388, 100035, 103660, 107045, 107046, 174797, 179747, 184079);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(911566, 107045, 0, 1, 0, 0, -43.4367, -923.198, 55.8714, 5.75401, 0, 0, 0.261511, -0.9652, 300, 0, 1),
(911567, 103660, 0, 1, 0, 0, -1351, -2740, 59.159, 0, 0, 0, 0, 1, 180, 0, 1),
(911568, 179747, 0, 1, 0, 0, 3106.65, -2827.56, 127.939, 2.17979, 0, 0, 0.886578, 0.462578, 180, 0, 1),
(911637, 184079, 530, 1, 0, 0, 9085.21, -7374.07, 56.0256, 3.20547, 0, 0, 0.99949, -0.031933, 600, 0, 1),
(911638, 184079, 530, 1, 0, 0, 9150.13, -7306.08, 29.0402, 4.25869, 0, 0, 0.848026, -0.529954, 600, 0, 1),
(1061257, 15885, 1, 1, 0, 0, 7849.15, -2216.66, 470.833, 3.42433, 0, 0, 0.990024, -0.140898, 300, 0, 1),
(1061258, 19464, 1, 1, 0, 0, 336.563, -2281.51, 239.371, 3.26334, 0, 0, 0.998148, -0.060836, 300, 0, 1),
(1061259, 100035, 1, 1, 0, 0, -5438.07, -3097.36, 96.4584, -2.32129, 0, 0, -0.91706, 0.398748, 180, 100, 1),
(1061260, 100035, 1, 1, 0, 0, -3020, -719, 45.947, 0, 0, 0, 0, 1, 120, 0, 1),
(1061261, 107046, 1, 1, 0, 0, -3573.24, -1864.45, 82.4975, 4.13904, 0, 0, 0.878194, -0.478305, 300, 0, 1),
(1061262, 174797, 1, 1, 0, 0, 3078.17, -2699.43, 208.812, 4.15916, 0, 0, 0.873338, -0.487115, 600, 100, 1),
(1061263, 92388, 1, 1, 0, 0, -769.4, -3721, 42.42, 0, 0, 0, 0, 1, 600, 100, 1);
