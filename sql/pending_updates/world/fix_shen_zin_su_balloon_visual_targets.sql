-- Retail scene visuals animate the head locally for the current balloon rider.
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(114888,'spell_balloon_shen_visual'),(114898,'spell_balloon_shen_visual'),
(106759,'spell_balloon_shen_visual'),(118571,'spell_balloon_shen_visual'),(118572,'spell_balloon_shen_visual');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN(114898,106759,118571,118572) AND `SourceId`=0 AND `SourceGroup` IN(1,2);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,114898,0,0,31,0,3,56676,0,0,0,0,'','Balloon - Shen voice trigger'),
(13,2,114898,0,0,31,0,3,57769,0,0,0,0,'','Balloon - Shen head talk visual'),
(13,1,106759,0,0,31,0,3,56676,0,0,0,0,'','Balloon - Shen voice trigger'),
(13,1,118571,0,0,31,0,3,56676,0,0,0,0,'','Balloon - Shen voice trigger'),
(13,2,118571,0,0,31,0,3,57769,0,0,0,0,'','Balloon - Shen head talk visual'),
(13,1,118572,0,0,31,0,3,56676,0,0,0,0,'','Balloon - Shen voice trigger'),
(13,2,118572,0,0,31,0,3,57769,0,0,0,0,'','Balloon - Shen head turn visual');
