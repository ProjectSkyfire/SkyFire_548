-- Require the active Scaring Shaky quest for Mistvale Giblets.
-- https://www.wowhead.com/mop-classic/quest=26593/scaring-shaky
-- The separate rate migration retains the negative quest-only 80% loot chance.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=1557
 AND `SourceEntry`=3919 AND `SourceId`=0 AND `ConditionTypeOrReference`=9 AND `ConditionValue1`=26593;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,
 `ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,
 `NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
 (1,1557,3919,0,0,9,0,26593,0,0,0,0,0,'','Mistvale Giblets require active Scaring Shaky');
