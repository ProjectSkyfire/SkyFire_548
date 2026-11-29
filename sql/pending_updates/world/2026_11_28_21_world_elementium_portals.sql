-- Restore the elemental portal controllers, Earthen Ring hub, and Loch Verrall handoff.
-- Creature GUIDs 1127000..1127099; gameobject GUIDs 1126000..1126099.
-- Keep event and rare ownership and locale tables unchanged.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1127000,46242,0,1,0,0,32957,0,-5271.669922,-4413.180176,402.804993,6.05629,120,0,0),
(1127001,46243,0,1,0,0,32963,0,-5274.830078,-4417.140137,402.821991,2.37365,120,0,0),
(1127002,46413,0,1,0,0,35295,0,-4400.850098,-3894.23999,283.286987,4.71239,120,0,0),
(1127003,46785,0,1,0,0,35297,0,-4935.680176,-4591.430176,325.001007,2.54818,60,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1127000,0,0,0,1,333,NULL),
(1127001,0,0,0,1,333,NULL),
(1127002,0,0,0,1,0,NULL),
(1127003,0,0,0,1,0,'12743')
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=46242;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=46243;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=46413;
UPDATE `creature_template` SET unit_flags=33280,unit_flags2=2048 WHERE entry=46204;
UPDATE `creature_template` SET unit_flags=33280,unit_flags2=2048 WHERE entry=46205;
UPDATE `creature_template` SET unit_flags=33280,unit_flags2=2048 WHERE entry=46578;
UPDATE `creature_template` SET unit_flags=33280,unit_flags2=2048 WHERE entry=46579;
UPDATE `creature_template` SET unit_flags=33280,unit_flags2=2048 WHERE entry=46610;
UPDATE `creature` SET id=46259,modelid=0,curhealth=0,curmana=0,MovementType=0,spawndist=0 WHERE id=46270 AND guid BETWEEN 1110000 AND 1119999;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_portal_ascendant',`spell1`=57780,`spell2`=19514,`spell3`=83005,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=10.0,unit_flags=32768,unit_flags2=2048 WHERE entry=46259;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_portal_ascendant',`spell1`=57780,`spell2`=19514,`spell3`=83005,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=2.0,unit_flags=32768,unit_flags2=2048 WHERE entry=46270;
UPDATE `creature` SET id=46256,modelid=0,curhealth=0,curmana=0,MovementType=0,spawndist=0 WHERE id=46272 AND guid BETWEEN 1110000 AND 1119999;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_portal_ascendant',`spell1`=78542,`spell2`=32011,`spell3`=78799,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=10.0,unit_flags=32768,unit_flags2=2048 WHERE entry=46256;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_portal_ascendant',`spell1`=78542,`spell2`=32011,`spell3`=78799,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=2.0,unit_flags=32768,unit_flags2=2048 WHERE entry=46272;
UPDATE `creature` SET id=46258,modelid=0,curhealth=0,curmana=0,MovementType=0,spawndist=0 WHERE id=46273 AND guid BETWEEN 1110000 AND 1119999;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_portal_ascendant',`spell1`=82839,`spell2`=82841,`spell3`=79872,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=10.0,unit_flags=32768,unit_flags2=2048 WHERE entry=46258;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_portal_ascendant',`spell1`=82839,`spell2`=82841,`spell3`=79872,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=2.0,unit_flags=32768,unit_flags2=2048 WHERE entry=46273;
UPDATE `creature_template` SET AIName='CombatAI',ScriptName='',`spell1`=11970,`spell2`=9053,`spell3`=12743,`spell4`=83018,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0 WHERE entry=46785;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(1126000,206017,0,1,0,0,-4348.0,-4189.189941,325.044006,0.052359,0.0,0.0,0.026176,0.999657,300,255,1),
(1126001,206019,0,1,0,0,-5018.339844,-4762.419922,470.404999,-0.95993,0.0,0.0,-0.461748,0.887011,300,255,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);
UPDATE `gameobject_template` SET type=10,data0=93,data1=27659,data2=0,data3=1000,data10=0,data13=1,AIName='',ScriptName='go_twilight_portal_controller' WHERE entry=206017;
UPDATE `gameobject_template` SET type=10,data0=93,data1=27659,data2=0,data3=1000,data10=0,data13=1,AIName='',ScriptName='go_twilight_portal_controller' WHERE entry=206018;
UPDATE `gameobject_template` SET type=10,data0=93,data1=27659,data2=0,data3=1000,data10=0,data13=1,AIName='',ScriptName='go_twilight_portal_controller' WHERE entry=206019;
DELETE FROM `creature_queststarter` WHERE quest IN(27657,27658,27659,27660,27661,27662);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(45796,27657),
(45675,27658),
(46242,27659),
(46242,27660),
(46413,27661),
(46243,27662)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27657,27658,27659,27660,27661,27662);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46242,27657),
(46242,27658),
(46242,27659),
(46413,27660),
(46413,27661),
(46243,27662)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=27636,NextQuestId=0,OfferRewardText='$n! I''m glad you''re here. Of course, I''m more than happy to lend you whatever assistance that I can. ',Details='My investigation into Cho''gall''s artifact has hit a dead end. The Twilight''s Hammer enslaved a group of Wildhammer smiths and then drowned them in the lake when they were done with their services.$B$B<Mathias spits.>$B$BWe need help. There''s an Earthen Ring woman, Earthcaller Yevaa, southwest at the Elementium mine.$B$BShe and her goblin initiate need help with the shutting down the elemental portals hereabouts. I''m thinking that in exchange, she can help us with our problem.',Objectives='Speak with Earthcaller Yevaa at the Elementium Depths in the Twilight Highlands.' WHERE Id=27657;
UPDATE `quest_template` SET PrevQuestId=27638,NextQuestId=0,OfferRewardText='$n! I''m glad you''re here. Of course, I''m more than willing to help you in any way that I can. ',Details='My investigation into Cho''gall''s artifact has hit a dead end. The Twilight''s Hammer enslaved a group of Wildhammer smiths and then drowned them in the lake when they were done with their services.$B$B<Garona spits.>$B$BI hate to say it, but we need help. There''s an Earthen Ring woman, a draenei named Earthcaller Yevaa.  She and her pet goblin are southwest at the Elementium mine.$B$BThey need help with shutting down the elemental portals around here. In exchange, she can help us with our problem.',Objectives='Speak with Earthcaller Yevaa at the Elementium Depths in the Twilight Highlands.' WHERE Id=27658;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText='The last portal is deep within the mine here, but we''ll deal with that in a bit. ',Details='I used to be the caretaker of the Earthen Ring''s portals here. But while we were away helping to save Deepholm, the Twilight''s Hammer moved in and corrupted the area.$B$BThey''re using powerful ascendants to guard our portals. That''s where they''ve made a critical error.$B$BI want you to go to the portals and use the controllers to overload them. This will unleash all of the portal''s energy, debilitating the ascendant. Slay it.',Objectives='Slay Debilitated Apexar, Debilitated Aetheron, and Debilitated Edemantus.' WHERE Id=27659;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText='I know why you are here, $n. Your reasons sing within your fluids. I know about the dead dwarf forgesmith polluting my lake. If you want to find out what his corpse remembers, you must earn it. ',Details='I have no knowledge of any artifact that Cho''gall is crafting, but I think I know one that can help.$B$BCountess Verrall is the ancient spirit of Loch Verrall to the north. She has no love for the Twilight''s Hammer, who have polluted her waters.$B$BSeek her for the wisdom that you seek.',Objectives='Speak with Countess Verrall at Loch Verrall in the Twilight Highlands.' WHERE Id=27660;
UPDATE `quest_template` SET PrevQuestId=27660,NextQuestId=0,OfferRewardText='I am pleased. Lord Cannon was always an unworthy adversary. Very well, $r, I will help you gain the information which you seek. ',Details='My arch-nemesis, Lord Cannon, has foolishly decided to throw his allegiance to the Twilight''s Hammer.$B$BIn the past, we''ve coexisted with a shaky truce, but his change of heart leaves me little choice but to put an end to him. Or, I should say, if you want the information that you seek from the dead dwarf, you''re going to kill Lord Cannon for me.$B$BSeek him at Cannon''s Inferno to the southeast.',Objectives='Slay Lord Cannon.' WHERE Id=27661;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText='What''d I tell you? Elementals aren''t so bad after all, eh? ',Details='Look, if there''s one thing I know, it''s elementals. I''ve been able to really gain an appreciation for how they feel. Let me tell you, they don''t appreciate being enslaved one bit!$B$BSo, what I''m saying here is that if you were to free the enslaved elementals, I''m sure that not only would they show their gratitude, they''d also likely turn on their masters.$B$BSounds like a win-win to me, $n.',Objectives='Free 10 Enslaved elementals by slaying them at the Twilight Citadel.' WHERE Id=27662;
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27657,27658,27659,27660,27661,27662);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27657,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(19,0,27657,0,0,8,0,27636,0,0,0,0,'','Earthen Ring progression'),
(20,0,27657,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(20,0,27657,0,0,8,0,27636,0,0,0,0,'','Earthen Ring progression'),
(19,0,27658,0,0,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(19,0,27658,0,0,8,0,27638,0,0,0,0,'','Earthen Ring progression'),
(20,0,27658,0,0,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(20,0,27658,0,0,8,0,27638,0,0,0,0,'','Earthen Ring progression'),
(19,0,27659,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(19,0,27659,0,0,8,0,27657,0,0,0,0,'','Earthen Ring progression'),
(19,0,27659,0,1,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(19,0,27659,0,1,8,0,27658,0,0,0,0,'','Earthen Ring progression'),
(20,0,27659,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(20,0,27659,0,0,8,0,27657,0,0,0,0,'','Earthen Ring progression'),
(20,0,27659,0,1,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(20,0,27659,0,1,8,0,27658,0,0,0,0,'','Earthen Ring progression'),
(19,0,27660,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(19,0,27660,0,0,8,0,27657,0,0,0,0,'','Earthen Ring progression'),
(19,0,27660,0,1,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(19,0,27660,0,1,8,0,27658,0,0,0,0,'','Earthen Ring progression'),
(20,0,27660,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(20,0,27660,0,0,8,0,27657,0,0,0,0,'','Earthen Ring progression'),
(20,0,27660,0,1,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(20,0,27660,0,1,8,0,27658,0,0,0,0,'','Earthen Ring progression'),
(19,0,27661,0,0,8,0,27660,0,0,0,0,'','Earthen Ring progression'),
(20,0,27661,0,0,8,0,27660,0,0,0,0,'','Earthen Ring progression'),
(19,0,27662,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(19,0,27662,0,0,8,0,27657,0,0,0,0,'','Earthen Ring progression'),
(19,0,27662,0,1,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(19,0,27662,0,1,8,0,27658,0,0,0,0,'','Earthen Ring progression'),
(20,0,27662,0,0,6,0,469,0,0,0,0,'','Earthen Ring progression'),
(20,0,27662,0,0,8,0,27657,0,0,0,0,'','Earthen Ring progression'),
(20,0,27662,0,1,6,0,67,0,0,0,0,'','Earthen Ring progression'),
(20,0,27662,0,1,8,0,27658,0,0,0,0,'','Earthen Ring progression')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
