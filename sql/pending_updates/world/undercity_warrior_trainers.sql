-- Undercity warrior trainers Christoph Walker (4593), Angela Curthas (4594) and Baltus Fowler (4595) did not use their
-- gossip menus 4546 to 4548. Christoph and Baltus also lacked the trainer flags, so they offered no training. They also had no spell list; Angela Curthas uses the warrior list 200001.
UPDATE `creature_template` SET `npcflag` = 51, `gossip_menu_id` = 4548 WHERE `entry` = 4593;
UPDATE `creature_template` SET `npcflag` = 49, `gossip_menu_id` = 4546 WHERE `entry` = 4594;
UPDATE `creature_template` SET `npcflag` = 49, `gossip_menu_id` = 4547 WHERE `entry` = 4595;
DELETE FROM `npc_trainer` WHERE `entry` IN (4593, 4595) AND `spell` = -200001;
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(4593, -200001, 0, 0, 0, 0),
(4595, -200001, 0, 0, 0, 0);
