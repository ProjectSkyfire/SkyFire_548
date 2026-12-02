-- Northshire class abilities are learned automatically on level-up in 5.4.8.
-- Ashley Blank and Bao retain their gossip/questgiver services, without training.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~48 WHERE `entry` IN (43278, 63258);
UPDATE `creature` SET `npcflag` = `npcflag` & ~48 WHERE `id` IN (43278, 63258) AND `npcflag` <> 0;

-- Remove only the obsolete paid-training choices. Drusilla's talent reset,
-- specialization reset and dual-specialization gossip remain unchanged.
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (11860, 1503) AND `OptionType` = 5;

-- Also prevent direct trainer requests from accessing the old class spell lists.
-- Do not change shared trainer references or the shared monk gossip menu.
DELETE FROM `npc_trainer` WHERE `entry` IN (43278, 459, 63258);
