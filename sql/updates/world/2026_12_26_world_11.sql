-- Keep Shu's objectives and return marker on the correct pool level.
UPDATE `quest_poi` SET `FloorId` = 0 WHERE `questId` = 29678;
UPDATE `quest_poi` SET `objIndex` = -1 WHERE `questId` = 29678 AND `id` = 2;
UPDATE `quest_poi_points` SET `x` = 1090, `y` = 2844
WHERE `questId` = 29678 AND `id` = 2 AND `idx` = 0;
UPDATE `quest_poi_points` SET `x` = 1117, `y` = 2861
WHERE `questId` = 29678 AND `id` = 1 AND `idx` = 0;
