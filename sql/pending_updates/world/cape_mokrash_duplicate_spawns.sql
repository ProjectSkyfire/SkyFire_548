-- Remove the two overlapping duplicate Mok'rash spawns; retain GUID 15597.
-- https://www.wowhead.com/mop-classic/npc=1493/mokrash-the-cleaver
-- All three copies share map and phase and are less than four yards apart.
-- Removed GUIDs have no addon, event, pool, formation, linked-respawn or SmartAI references.
DELETE FROM `creature` WHERE `guid` IN (19543,19909) AND `id`=1493 AND `map`=0;
