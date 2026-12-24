-- Humane Society (criteria 20983) carries world state expression 12645, which the core does not check;
-- let the instance script answer it.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id`=20983 AND `type`=18;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(20983, 18, 0, 0, '');
