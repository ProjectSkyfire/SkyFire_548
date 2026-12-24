-- A Hunter trainer and two Mage portal trainers had no class set, so every class could use their training option.
UPDATE `creature_template` SET `trainer_class` = 3 WHERE `entry` = 4892 AND `trainer_class` = 0;
UPDATE `creature_template` SET `trainer_class` = 8 WHERE `entry` IN (45139, 47253) AND `trainer_class` = 0;

-- Trainers without their gossip menu.
UPDATE `creature_template` SET `gossip_menu_id` = 7513, `npcflag` = `npcflag` | 1 WHERE `entry` IN (17637) AND `gossip_menu_id` = 0;
UPDATE `creature_template` SET `gossip_menu_id` = 10569, `npcflag` = `npcflag` | 1 WHERE `entry` IN (34786) AND `gossip_menu_id` = 0;
UPDATE `creature_template` SET `gossip_menu_id` = 11829, `npcflag` = `npcflag` | 1 WHERE `entry` IN (44396) AND `gossip_menu_id` = 0;
UPDATE `creature_template` SET `gossip_menu_id` = 12180, `npcflag` = `npcflag` | 1 WHERE `entry` IN (47431, 48619) AND `gossip_menu_id` = 0;
