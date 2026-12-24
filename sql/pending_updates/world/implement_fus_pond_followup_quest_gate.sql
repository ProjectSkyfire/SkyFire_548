-- Implement the Fu Pond follow-up after both Merchant Lorvo turn-ins.
-- Quest 29414 already requires quest 29419; also require supplies quest 29424.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceGroup`=0 AND `SourceEntry`=29414 AND `SourceId`=0 AND `ElseGroup`=0 AND `ConditionTypeOrReference`=8 AND `ConditionValue1`=29424;
INSERT INTO `conditions` (`Comment`,`SourceId`,`ElseGroup`,`ErrorType`,`ScriptName`,`ErrorTextId`,`SourceEntry`,`SourceGroup`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`SourceTypeOrReferenceId`,`ConditionTypeOrReference`) VALUES
('Wandering Isle quest 29414 requires hub reward 29424',0,0,0,'',0,29414,0,0,29424,0,0,0,19,8);
