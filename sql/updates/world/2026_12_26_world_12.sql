-- Select the Singing Pools pavilion/pool actors from each player's quest progress.
-- Retain all spawn records, including the earlier hill placements.
UPDATE `creature_template`
SET `ScriptName` = 'npc_singing_pool_story_actor'
WHERE `entry` IN (54975, 55020) AND `AIName` = '';

-- Keep objective-driven Method 2; use the existing objective instructions for
-- the missing incomplete dialogue instead of showing an empty progress page.
UPDATE `quest_template`
SET `Method` = 2, `RequestItemsText` = `Objectives`
WHERE `Id` = 29678 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');
