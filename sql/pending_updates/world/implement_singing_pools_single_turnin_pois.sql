-- The supplied capture turns both quests in at Liang's pool pavilion.
-- Retain the NPC's other placements; remove only the alternate return POIs
-- and invalid objective-index 32 giver markers from the aggregated quest data.
DELETE FROM `quest_poi_points` WHERE (`questId` = 29666 AND `id` IN (1,3))
 OR (`questId` = 29677 AND `id` IN (0,3));
DELETE FROM `quest_poi` WHERE (`questId` = 29666 AND `id` IN (1,3))
 OR (`questId` = 29677 AND `id` IN (0,3));
-- These values were objective IDs rather than client floor indices.
UPDATE `quest_poi` SET `FloorId` = 0
WHERE `questId` IN (29666,29677) AND `id` = 2 AND `objIndex` = 0;
