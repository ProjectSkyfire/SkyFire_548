-- Stratholme: Hearthsinger Forresten (10558) is one boss with one dungeon journal pin (JournalEncounter 443, 0.605 x 0.314
-- on dungeon map 155), but three unpooled spawns stood at once. Keep the one at the pin (8447000) and remove the other two.
-- 52150: kept 8447000 at 176 yd; same entry and phase, unpooled; LoA 5.4.8 also has three; not summoned by any script.
-- 8447001: kept 8447000 at 138 yd; same entry and phase, unpooled; LoA 5.4.8 also has three; not summoned by any script.
DELETE FROM `creature_addon` WHERE `guid` IN (52150, 8447001);
DELETE FROM `creature` WHERE `guid` IN (52150, 8447001);
