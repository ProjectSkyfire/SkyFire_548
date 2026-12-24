-- Four Alliance portal trainers did not reference the trainer list that holds Teleport: Dalaran (53140) and Portal: Dalaran
-- (53142), so Alliance mages could not learn them. Horde and neutral trainers already reference it.
DELETE FROM `npc_trainer` WHERE `spell` = -200202 AND `entry` IN (2485,4165,16755,27703);
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(2485, -200202, 0, 0, 0, 0),
(4165, -200202, 0, 0, 0, 0),
(16755, -200202, 0, 0, 0, 0),
(27703, -200202, 0, 0, 0, 0);
