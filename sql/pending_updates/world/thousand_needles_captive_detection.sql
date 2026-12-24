-- Detection auras in Freewind Post while the quest is in the log.
DELETE FROM `spell_area` WHERE `area` = 484 AND `spell` IN (65051, 65053);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(65051, 484, 25871, 25871, 0, 0, 2, 1, 74, 11),
(65053, 484, 25872, 25872, 0, 0, 2, 1, 74, 11);
