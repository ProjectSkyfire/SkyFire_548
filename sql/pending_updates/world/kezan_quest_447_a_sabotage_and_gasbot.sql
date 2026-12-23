-- Implement Kezan quest 447 (14125), using MoP retail placements and visual spells.
-- https://www.wowhead.com/mop-classic/quest=14125/447
-- Keep sabotage and post-explosion visuals personal; phase 384 gates the quest objects.
START TRANSACTION;
UPDATE `gameobject_template` SET `ScriptName`='go_kezan_447_sabotage' WHERE `entry` IN(201733,201734,201735,201736);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_447_actor' WHERE `entry` IN(37561,37590,37594,37599,37602);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_447_gasbot',`npcflag`=0,`InhabitType`=1 WHERE `entry`=37598;
UPDATE `gameobject` SET `phaseId`=384,`phaseGroup`=0 WHERE `map`=648 AND `id` IN(201733,201734,201735);
DELETE FROM `gameobject` WHERE `guid`=9004223;
INSERT INTO `gameobject` (`id`,`map`,`guid`,`state`,`phaseId`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawnMask`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`animprogress`,`spawntimesecs`) VALUES
(201736,648,9004223,1,384,0,0,-0.713249,0.70091,1,0,-8422.513671875,1325.6754150390625,101.91619110107422,4.677483558654785,255,120);

DELETE FROM `phase_area` WHERE AreaId IN(4737,4765,4766,4767,4768,4770,4771,4772,4773,4822,4823,4838,4840) AND PhaseId IN(169,384);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4737,169,'Kezan - baseline visibility'),
(4737,384,'Kezan - 447 insurance sabotage stage'),
(4765,169,'Kezan - baseline visibility'),
(4765,384,'Kezan - 447 insurance sabotage stage'),
(4766,169,'Kezan - baseline visibility'),
(4766,384,'Kezan - 447 insurance sabotage stage'),
(4767,169,'Kezan - baseline visibility'),
(4767,384,'Kezan - 447 insurance sabotage stage'),
(4768,169,'Kezan - baseline visibility'),
(4768,384,'Kezan - 447 insurance sabotage stage'),
(4770,169,'Kezan - baseline visibility'),
(4770,384,'Kezan - 447 insurance sabotage stage'),
(4771,169,'Kezan - baseline visibility'),
(4771,384,'Kezan - 447 insurance sabotage stage'),
(4772,169,'Kezan - baseline visibility'),
(4772,384,'Kezan - 447 insurance sabotage stage'),
(4773,169,'Kezan - baseline visibility'),
(4773,384,'Kezan - 447 insurance sabotage stage'),
(4822,169,'Kezan - baseline visibility'),
(4822,384,'Kezan - 447 insurance sabotage stage'),
(4823,169,'Kezan - baseline visibility'),
(4823,384,'Kezan - 447 insurance sabotage stage'),
(4838,169,'Kezan - baseline visibility'),
(4838,384,'Kezan - 447 insurance sabotage stage'),
(4840,169,'Kezan - baseline visibility'),
(4840,384,'Kezan - 447 insurance sabotage stage');

DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId=26 AND SourceGroup=384 AND SourceEntry IN(4737,4765,4766,4767,4768,4770,4771,4772,4773,4822,4823,4838,4840)) OR (SourceTypeOrReferenceId=19 AND SourceEntry=14125 AND SourceGroup=0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,384,4737,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4737,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4737,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4737,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4765,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4765,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4765,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4765,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4766,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4766,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4766,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4766,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4767,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4767,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4767,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4767,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4768,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4768,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4768,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4768,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4770,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4770,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4770,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4770,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4771,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4771,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4771,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4771,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4772,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4772,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4772,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4772,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4773,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4773,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4773,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4773,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4822,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4822,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4822,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4822,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4823,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4823,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4823,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4823,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4838,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4838,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4838,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4838,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4840,0,0,47,0,14125,10,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4840,0,0,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4840,0,1,8,0,14125,0,0,0,0,0,'','447 - active or rewarded before evacuation'),
(26,384,4840,0,1,8,0,14126,0,0,1,0,0,'','447 - active or rewarded before evacuation'),
(19,0,14125,0,0,8,0,14121,0,0,0,0,0,'','447 - finish all four wealth-gathering quests'),
(19,0,14125,0,0,8,0,14122,0,0,0,0,0,'','447 - finish all four wealth-gathering quests'),
(19,0,14125,0,0,8,0,14123,0,0,0,0,0,'','447 - finish all four wealth-gathering quests'),
(19,0,14125,0,0,8,0,14124,0,0,0,0,0,'','447 - finish all four wealth-gathering quests');

COMMIT;
