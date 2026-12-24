-- Correct the earlier ground-wander rule without changing its applied bytes.
-- Dead actors and decorative corpse poses must stay still.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=3 AND `SourceEntry`=54131 AND `SourceId`=0 AND `ConditionTypeOrReference` IN (36,42);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,3,54131,0,0,36,1,0,0,0,0,0,0,'','Fe-Feng ground wander requires a living actor'),
(22,3,54131,0,0,42,1,0,0,0,0,0,0,'','Fe-Feng ground wander requires a standing actor, not a corpse pose');

-- Build 18019 shows Reckless Leap (107526) on aggro, then ordinary combat.
-- Explicit player proximity aggro can reach roof actors that ground pathfinding cannot.
DELETE FROM `smart_scripts` WHERE `entryorguid`=57164 AND `source_type`=0 AND `id` IN (0,1);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`target_type`,`comment`) VALUES
(57164,0,0,0,10,0,100,0,0,20,1000,1000,1,49,0,0,7,'Fe-Feng Leaper - Hostile player in sight - Start rooftop encounter'),
(57164,0,1,0,4,0,100,1,0,0,0,0,0,11,107526,2,7,'Fe-Feng Leaper - Aggro - Reckless Leap toward attacker');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=1 AND `SourceEntry`=57164 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,1,57164,0,0,31,0,4,0,0,0,0,0,'','Rooftop leaper proximity encounter requires a player'),
(22,1,57164,0,0,36,1,0,0,0,0,0,0,'','Rooftop leaper must be alive'),
(22,1,57164,0,0,42,1,0,0,0,0,0,0,'','Rooftop leaper must be standing'),
(22,1,57164,0,0,34,1,0,7,0,0,0,0,'','Rooftop leaper engages hostile players only');
