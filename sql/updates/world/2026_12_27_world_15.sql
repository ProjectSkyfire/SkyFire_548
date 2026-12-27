-- Native 18019: player 104855 hits Zhao-Ren; 125969 pings the launcher.
-- Both use TARGET_UNIT_NEARBY_ENTRY. Without entry conditions they can
-- select the caster or another nearby unit instead of the intended actor.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry` IN(104855,125969) AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,104855,0,0,31,0,3,55786,0,0,0,0,'','Firework - target Zhao-Ren only'),
(13,1,125969,0,0,31,0,3,64507,0,0,0,0,'','Successful launcher ping - target a firework launcher only');
