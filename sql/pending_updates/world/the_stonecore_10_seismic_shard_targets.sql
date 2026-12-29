-- The second effect of Seismic Shard had no target condition, so the impact also hit the shard itself, the other creatures around and the players a
-- second time. It is meant for the Devout Followers of High Priestess Azil only.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 2 AND `SourceEntry` = 79021;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 79021, 0, 0, 31, 0, 3, 42428, 0, 0, 0, 0, '', 'Seismic Shard - Target Devout Follower');
