-- Implement The New You shopping with native purchase spells and macaroon costs.
-- https://www.wowhead.com/mop-classic/quest=14109/the-new-you
-- https://www.wowhead.com/mop-classic/quest=14110/the-new-you
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN(35126,35128,35130);
DELETE FROM `smart_scripts` WHERE entryorguid IN(35126,35128,35130) AND source_type=0 AND id=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(35126,0,0,0,62,0,100,0,10620,0,0,0,0,85,66780,0,0,0,0,0,7,0,0,0,0,0,0,0,'Gappy Silvertooth - The New You gossip - Invoker casts native purchase spell (reagents checked)'),
(35128,0,0,0,62,0,100,0,10622,0,0,0,0,85,66781,0,0,0,0,0,7,0,0,0,0,0,0,0,'Szabo - The New You gossip - Invoker casts native purchase spell (reagents checked)'),
(35130,0,0,0,62,0,100,0,10624,0,0,0,0,85,66782,0,0,0,0,0,7,0,0,0,0,0,0,0,'Missa Spekkies - The New You gossip - Invoker casts native purchase spell (reagents checked)');
DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId=15 AND SourceGroup IN(10620,10622,10624) AND SourceEntry=0) OR (SourceTypeOrReferenceId=22 AND SourceGroup=1 AND SourceEntry IN(35126,35128,35130) AND SourceId=0) OR (SourceTypeOrReferenceId=14 AND ((SourceGroup=10622 AND SourceEntry IN(14700,14701)) OR (SourceGroup=10624 AND SourceEntry IN(14703,14704))));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,10620,0,0,0,47,0,14109,8,0,0,0,0,'','The New You active'),
(15,10620,0,0,0,2,0,47044,5,0,0,0,0,'','Enough carried macaroons for native purchase'),
(15,10620,0,0,0,2,0,47045,1,1,1,0,0,'','Do not buy an already owned quest item'),
(15,10620,0,0,1,47,0,14110,8,0,0,0,0,'','The New You active'),
(15,10620,0,0,1,2,0,47044,5,0,0,0,0,'','Enough carried macaroons for native purchase'),
(15,10620,0,0,1,2,0,47045,1,1,1,0,0,'','Do not buy an already owned quest item'),
(22,1,35126,0,0,47,0,14109,8,0,0,0,0,'','The New You active'),
(22,1,35126,0,0,2,0,47044,5,0,0,0,0,'','Enough carried macaroons for native purchase'),
(22,1,35126,0,0,2,0,47045,1,1,1,0,0,'','Do not buy an already owned quest item'),
(22,1,35126,0,1,47,0,14110,8,0,0,0,0,'','The New You active'),
(22,1,35126,0,1,2,0,47044,5,0,0,0,0,'','Enough carried macaroons for native purchase'),
(22,1,35126,0,1,2,0,47045,1,1,1,0,0,'','Do not buy an already owned quest item'),
(15,10622,0,0,0,47,0,14109,8,0,0,0,0,'','The New You active'),
(15,10622,0,0,0,2,0,47044,3,0,0,0,0,'','Enough carried macaroons for native purchase'),
(15,10622,0,0,0,2,0,47046,1,1,1,0,0,'','Do not buy an already owned quest item'),
(15,10622,0,0,1,47,0,14110,8,0,0,0,0,'','The New You active'),
(15,10622,0,0,1,2,0,47044,3,0,0,0,0,'','Enough carried macaroons for native purchase'),
(15,10622,0,0,1,2,0,47046,1,1,1,0,0,'','Do not buy an already owned quest item'),
(22,1,35128,0,0,47,0,14109,8,0,0,0,0,'','The New You active'),
(22,1,35128,0,0,2,0,47044,3,0,0,0,0,'','Enough carried macaroons for native purchase'),
(22,1,35128,0,0,2,0,47046,1,1,1,0,0,'','Do not buy an already owned quest item'),
(22,1,35128,0,1,47,0,14110,8,0,0,0,0,'','The New You active'),
(22,1,35128,0,1,2,0,47044,3,0,0,0,0,'','Enough carried macaroons for native purchase'),
(22,1,35128,0,1,2,0,47046,1,1,1,0,0,'','Do not buy an already owned quest item'),
(15,10624,0,0,0,47,0,14109,8,0,0,0,0,'','The New You active'),
(15,10624,0,0,0,2,0,47044,2,0,0,0,0,'','Enough carried macaroons for native purchase'),
(15,10624,0,0,0,2,0,47047,1,1,1,0,0,'','Do not buy an already owned quest item'),
(15,10624,0,0,1,47,0,14110,8,0,0,0,0,'','The New You active'),
(15,10624,0,0,1,2,0,47044,2,0,0,0,0,'','Enough carried macaroons for native purchase'),
(15,10624,0,0,1,2,0,47047,1,1,1,0,0,'','Do not buy an already owned quest item'),
(22,1,35130,0,0,47,0,14109,8,0,0,0,0,'','The New You active'),
(22,1,35130,0,0,2,0,47044,2,0,0,0,0,'','Enough carried macaroons for native purchase'),
(22,1,35130,0,0,2,0,47047,1,1,1,0,0,'','Do not buy an already owned quest item'),
(22,1,35130,0,1,47,0,14110,8,0,0,0,0,'','The New You active'),
(22,1,35130,0,1,2,0,47044,2,0,0,0,0,'','Enough carried macaroons for native purchase'),
(22,1,35130,0,1,2,0,47047,1,1,1,0,0,'','Do not buy an already owned quest item'),
(14,10622,14700,0,0,2,0,47044,3,0,0,0,0,'','Normal shopping greeting with enough macaroons'),
(14,10622,14701,0,0,2,0,47044,3,0,1,0,0,'','Bank reminder when short of macaroons'),
(14,10624,14703,0,0,2,0,47044,2,0,0,0,0,'','Normal shopping greeting with enough macaroons'),
(14,10624,14704,0,0,2,0,47044,2,0,1,0,0,'','Bank reminder when short of macaroons');
DELETE FROM `gossip_menu` WHERE MenuID=10620 AND TextID=14699;
COMMIT;
