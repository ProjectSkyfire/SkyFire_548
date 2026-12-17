-- Remove the overlapping duplicate Maury spawn; retain the existing nearby copy.
-- https://www.wowhead.com/mop-classic/npc=2535/maury-club-foot-wilkins
-- The two normal-phase spawns are only about three yards apart.
-- GUID 15565 has no addon, event, pool, formation, linked-respawn, or SmartAI references.
DELETE FROM `creature` WHERE `guid`=15565 AND `id`=2535 AND `map`=0;
