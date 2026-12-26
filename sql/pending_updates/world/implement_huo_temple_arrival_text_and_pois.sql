-- Keep the Temple destination and remove the invalid objective marker at Huo's shrine.
UPDATE `quest_poi` SET `FloorId` = 0
WHERE `questId` = 29423 AND `id` = 1 AND `objIndex` = 0 AND `FloorId` = 252009;
DELETE FROM `quest_poi_points` WHERE `questId` = 29423 AND `id` = 2;
DELETE FROM `quest_poi` WHERE `questId` = 29423 AND `id` = 2 AND `objIndex` = 32;

-- Display the existing objective instruction while delivery is incomplete.
UPDATE `quest_template` SET `RequestItemsText` = `Objectives`
WHERE `Id` = 29423 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');
