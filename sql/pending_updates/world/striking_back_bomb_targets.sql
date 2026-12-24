-- Targets of the Iron Hammer Bomb.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 78499;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 78499, 0, 0, 31, 0, 3, 42003, 0, 0, 0, 0, '', 'Iron Hammer Bomb - Target is Dark Iron Golem'),
(13, 1, 78499, 0, 1, 31, 0, 3, 41924, 0, 0, 0, 0, '', 'Iron Hammer Bomb - Target is Dark Iron Invader'),
(13, 1, 78499, 0, 2, 31, 0, 3, 42012, 0, 0, 0, 0, '', 'Iron Hammer Bomb - Target is Dark Iron Invader'),
(13, 1, 78499, 0, 3, 31, 0, 3, 41902, 0, 0, 0, 0, '', 'Iron Hammer Bomb - Target is Dark Iron Pyromancer');
