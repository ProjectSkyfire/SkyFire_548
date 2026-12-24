-- The Skullcracker has no target condition on its second effect, so it hit every creature around Rom'ogg, himself included (a third of his health
-- per cast). The effect is meant for the Angered Earth only.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 2 AND `SourceEntry` = 75428;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 75428, 0, 0, 31, 0, 3, 50376, 0, 0, 0, 0, '', 'The Skullcracker targets Angered Earth');
