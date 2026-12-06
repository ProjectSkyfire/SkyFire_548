-- Show the existing objective while Horatio's dungeon quests are in progress.
-- Preserve any progress dialogue already supplied by the database.
UPDATE `quest_template`
SET `RequestItemsText`=`Objectives`
WHERE `Id` IN (27756,27758,27781,27785,27790)
  AND (`RequestItemsText` IS NULL OR TRIM(`RequestItemsText`)='')
  AND `Objectives` IS NOT NULL AND TRIM(`Objectives`)<>'';
