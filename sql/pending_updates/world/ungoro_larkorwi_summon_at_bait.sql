-- The pheromone mixture summons Lar'korwi where the quest places the bait.
UPDATE `event_scripts` SET `x` = -6976.77, `y` = -2060.63, `z` = -271.289, `o` = 3.7
WHERE `id` = 3981 AND `command` = 10 AND `datalong` = 9684;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 15119 AND `ConditionTypeOrReference` = 29 AND `ConditionValue1` = 9684;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 15119, 0, 0, 29, 0, 9684, 100, 0, 1, 0, 0, '', 'Preserved Pheromone Mixture: Lar''korwi must not be nearby');
