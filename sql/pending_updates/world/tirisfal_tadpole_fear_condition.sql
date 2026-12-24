-- Tadpole Fear (73133), the periodic spell of Tadpole Frightening Aura (73134), hits units by entry but had no
-- condition, so it frightened every unit around the aura's holder.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 73133;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 73133, 0, 0, 31, 0, 3, 38937, 0, 0, 0, 0, '', 'Tadpole Fear hits only Vile Fin Tadpoles');
