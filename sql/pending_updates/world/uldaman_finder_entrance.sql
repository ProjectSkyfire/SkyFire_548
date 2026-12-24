-- Uldaman (dungeon 22) has no Dungeon Finder entrance row, so the finder takes the first entrance areatrigger of the
-- map in hash order and a group could start at the rear entrance. Use the front entrance.
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` = 22;
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `position_x`, `position_y`, `position_z`, `orientation`, `requiredItemLevel`) VALUES
(22, -228.859, 46.1018, -46.0186, 1.5708, 0);
