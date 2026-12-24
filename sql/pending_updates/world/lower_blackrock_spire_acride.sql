-- Lower Blackrock Spire shows two NPCs named Acride: the Scarshield Legion quest giver (10299) and entry 10296.
--
-- guid 42797 (entry 10296) at (111.61, -402.01, 64.53, o 3.92), 55 yards from the quest giver guid 42798 (entry 10299)
-- at (56.85, -413.32, 64.53), which stays. 10296 is the form that the Scarshield Legion NPC changes into from its own
-- SmartAI (actionlist 1029900, change entry), it is not meant to stand in the world as a second NPC. Neither The
-- Cataclysm Preservation Project 4.3.4, TrinityCore 3.3.5 nor Legends of Azeroth 5.4.8 spawn entry 10296, and Wowhead
-- lists no location for it while it places the quest giver in the dungeon. The guid is not pooled, in a game
-- event, or named by a creature_addon, formation, linked respawn, waypoint, condition or SmartAI row.
-- One Acride remains.

DELETE FROM `creature` WHERE `guid` IN (42797) AND `id` = 10296;
