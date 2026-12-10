-- Quality Construction: add a persistent quest sparkle alongside the oil-leak visual.
-- The valve script limits visibility to players with the active quest and hides repaired valves per player.
UPDATE `creature_addon`
SET `auras` = CONCAT_WS(' ', NULLIF(TRIM(`auras`), ''), '57718')
WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 49451)
  AND FIND_IN_SET('57718', REPLACE(COALESCE(`auras`, ''), ' ', ',')) = 0;
