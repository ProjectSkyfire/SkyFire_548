-- Spell focus objects that zone quest spells need next to their target. Without them the cast fails with "Requires".
-- Tabetha's Torch / Burn Direhorn Post (42356; focus 1460), Know Thine Enemy and The Second Sample (1379, 1381),
-- Kadrak's Flag (12684; 143), Summon Ishamuhale (12199; 383),
-- Placing Message to the Wildhammer (23514; 1303), Release Bait and Fastening Chain (76694, 76795; 1660), Scrying (86382; 1668), Throw Frog
-- and Simulate Alliance Presence (99508, 99511; 1725).

DELETE FROM `gameobject_template` WHERE `entry` IN (186310, 301053, 301061, 301110);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `data0`, `data1`, `data3`) VALUES
(186310, 8, 0, 'Grimtotem Tent', 1, 1460, 15, 1);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `data0`, `data1`) VALUES
(301053, 8, 0, 'Rusty Harpoon Gun', 1, 1660, 20),
(301061, 8, 0, 'Shallow''s End', 1, 1668, 20),
(301110, 8, 0, 'Ruins of Lordaeron Moat', 1, 1725, 60);

-- Display 1287 of 152093, 179912 and 181769 is not in the client data, so their spawns would not load, and 299 would
-- show a rock at the Dead Tree (164644). Focus objects need no model.
UPDATE `gameobject_template` SET `displayId` = 0 WHERE `entry` IN (152093, 164644, 179912, 181769);

DELETE FROM `gameobject` WHERE `guid` IN (910992, 910993, 910994, 910995, 910996, 910997, 910998, 911560, 911561, 911562, 911564, 911570, 911600, 911601, 911602)
    AND `id` IN (152093, 164644, 179912, 181769, 181780, 186310, 301053, 301061, 301110);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(910992, 186310, 1, 1, 0, 0, -3701.78, -3470.65, 35.2821, 1.02844, 0, 0, 0.491856, 0.870677, 600, 0, 1),
(910993, 186310, 1, 1, 0, 0, -3661.26, -3454.79, 35.2112, 2.47924, 0, 0, 0.94566, 0.325156, 600, 0, 1),
(910994, 186310, 1, 1, 0, 0, -3637.4, -3421.54, 33.1967, 3.11279, 0, 0, 0.999896, 0.0144008, 600, 0, 1),
(910995, 152093, 1, 1, 0, 0, 2368.5, 1710.8, 340.883, 0.105, 0, 0, 0.052476, 0.998622, 600, 100, 1),
(910996, 152093, 1, 1, 0, 0, 2407.17, 1724.53, 343.86, 1.134, 0, 0, 0.537104, 0.843516, 600, 100, 1),
(910997, 152093, 1, 1, 0, 0, 1247.46, -2240, 92.106, 4.919, 0, 0, 0.630419, -0.776255, 600, 100, 1),
(910998, 164644, 1, 1, 0, 0, -428.121, -3452.82, 92.5445, 5.80645, 0, 0, 0.236117, -0.971725, 600, 0, 1),
(911560, 301053, 0, 1, 0, 0, -4930.58, 3436.1, -116.457, 2.73295, 0, 0, 0.979199, 0.202903, 120, 255, 1),
(911561, 301061, 0, 1, 0, 0, -4890.42, 3777.86, -147.35, 1.5708, 0, 0, 0, 0, 300, 100, 1),
(911562, 301061, 0, 1, 0, 0, -5248.43, 3482.02, -130.108, 3.18349, 0, 0, 0, 0, 300, 100, 1),
(911564, 179912, 0, 1, 0, 0, 244.98, -2128.18, 118.22, 0, 0, 0, 0, 1, 180, 0, 1),
(911570, 301110, 0, 1, 0, 0, 1766.2, 263.599, 50.4388, 5.2709, 0, 0, 0, 0, 300, 100, 1),
(911600, 181769, 530, 1, 0, 0, -2300.46, -11264.7, 36.107, 2.58309, 0, 0, 0.961262, 0.275637, 180, 100, 1),
(911601, 181780, 530, 1, 0, 0, -1801.42, -11664.1, 35.8193, 4.86876, 0, 0, 0.649718, -0.760176, 300, 0, 1),
(911602, 181780, 530, 1, 0, 0, -1698.31, -11630.5, 35.6074, 5.04155, 0, 0, 0.581701, -0.813403, 300, 0, 1);
