-- Gilneas and Bilgewater Cartel, Tushui and Huojin Pandaren were missing from the faction change pairs.
DELETE FROM `player_factionchange_reputations` WHERE `alliance_id` IN (1134, 1353) OR `horde_id` IN (1133, 1352);
INSERT INTO `player_factionchange_reputations` (`alliance_id`, `horde_id`) VALUES
(1134, 1133),
(1353, 1352);

-- A Pandaren learns Common or Orcish as a saved spell when choosing a faction, so it has to follow a faction change.
DELETE FROM `player_factionchange_spells` WHERE `alliance_id` = 668 OR `horde_id` = 669;
INSERT INTO `player_factionchange_spells` (`alliance_id`, `horde_id`) VALUES
(668, 669);
