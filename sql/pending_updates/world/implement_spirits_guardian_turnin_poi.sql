-- Implement the captured Spirit's Guardian turn-in POI (quest 29420).
-- Retail build 18019 packet 88995 has one turn-in marker at Master Li Fei.
-- Objective index 32 does not exist; its imported point leads back to Shang Xi.
-- Preserve Li Fei's existing turn-in metadata and coordinates unchanged.
DELETE FROM `quest_poi_points` WHERE `questId`=29420 AND `id`=1;
DELETE FROM `quest_poi` WHERE `questId`=29420 AND `id`=1;
