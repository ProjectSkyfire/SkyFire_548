-- Implement movement reported in Wandering Isle GM notes 10 and 11.
UPDATE `creature` SET `MovementType`=1,`spawndist`=6 WHERE `guid`=224547 AND `id`=56730 AND `map`=860;

-- Some Fe-Feng Hozen begin as rooted passengers in hanging-tree bunnies.
-- Start ground wandering only after that behavior has ended. Random move
-- persists its radius/default movement so combat evasion resumes wandering.
DELETE FROM `smart_scripts` WHERE `entryorguid`=54131 AND `source_type`=0 AND `id`=2;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,
    `event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,
    `action_type`,`action_param1`,`target_type`,`comment`) VALUES
(54131,0,2,0,1,0,100,1,2000,3000,1000,1000,89,6,1,'Fe-Feng Hozen - OOC and not rooted - Begin ground wandering');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=3 AND `SourceEntry`=54131 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,
    `ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,
    `NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,3,54131,0,0,21,1,1024,0,0,1,0,0,'','Fe-Feng Hozen ground wander waits until the hanging passenger/root state ends');
