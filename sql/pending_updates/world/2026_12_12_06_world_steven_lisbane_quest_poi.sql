-- Steven Lisbane (31729): remove the duplicate Duskwood objective marker.
-- Keep the objective and turn-in markers at Northern Stranglethorn (46.0, 40.4).
-- Reference: https://www.wowhead.com/mop-classic/quest=31729/steven-lisbane
DELETE FROM `quest_poi_points` WHERE `questId`=31729 AND `id`=2;
DELETE FROM `quest_poi` WHERE `questId`=31729 AND `id`=2;
