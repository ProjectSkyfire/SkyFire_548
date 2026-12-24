-- Implement objective POIs for Kindling the Fire and Fanning the Flames.
-- Original build 18019 responses: packets 70481 and 70564.
-- Objective IDs 252086/252231 are not map floors; both locations use floor 0.
-- Retain the captured eight-point root area and one-point Wind Stone marker,
-- as well as the original Ji Firepaw turn-in POIs.
UPDATE `quest_poi` SET `FloorId`=0 WHERE `questId` IN(29418,29523) AND `id`=1 AND `objIndex`=0;
-- Objective index 32 is absent from both quests and from the retail responses.
DELETE FROM `quest_poi_points` WHERE `questId` IN(29418,29523) AND `id`=2;
DELETE FROM `quest_poi` WHERE `questId` IN(29418,29523) AND `id`=2;
