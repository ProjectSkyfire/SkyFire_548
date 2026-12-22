-- Gate Defiant Troll spellclicks to the incomplete attitude-adjustment quest.
-- https://www.wowhead.com/mop-classic/quest=14069/good-help-is-hard-to-find
START TRANSACTION;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=34830 AND `SourceEntry`=66306;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,34830,66306,0,0,47,0,14069,8,0,0,0,0,'','Defiant Troll - allow attitude adjustment only while Good Help is Hard to Find is incomplete');
COMMIT;
