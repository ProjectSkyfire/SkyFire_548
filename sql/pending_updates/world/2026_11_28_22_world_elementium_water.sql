-- Restore the Water of Life information scene and faction handoffs.
-- Creature GUIDs 1127100..1127199. Preserve locales, events, and rare pools.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`,`spawndist`) VALUES
(1127100,46819,0,1,0,0,35296,-4303.52002,-4286.910156,288.346008,0.506145,60,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`MovementType`=VALUES(`MovementType`),`spawndist`=VALUES(`spawndist`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1127100,0,0,0,1,0,'87256 87259')
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_finlay',unit_flags=768,unit_flags2=2048,npcflag=0 WHERE entry=46819;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_water_of_life',unit_flags=33555200,npcflag=0 WHERE entry=46848;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(86499,'spell_twilight_water_of_life')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(46819,0,0,'Wh... what is this?',12,0,100.0,6,0,3418,'Corpse of Forgemaster Finlay to Player'),
(46819,1,0,'I''m dead! Murdered by the Twilight''s Hammer.',12,0,100.0,5,0,3415,'Corpse of Forgemaster Finlay to Player'),
(46819,2,0,'The Spirit of the Loch sent you here. You seek information.',12,0,100.0,1,0,20702,'Corpse of Forgemaster Finlay to Player'),
(46819,3,0,'They captured and enslaved us. Put us to work on a weapon.',12,0,100.0,1,0,3414,'Corpse of Forgemaster Finlay to Player'),
(46819,4,0,'A special project... an artifact for Cho''gall.',12,0,100.0,1,0,20702,'Corpse of Forgemaster Finlay to Player'),
(46819,5,0,'We were to be rewarded for the best work we''d ever done, and we were... with this.',12,0,100.0,274,0,3418,'Corpse of Forgemaster Finlay to Player'),
(46819,6,0,'They imbued it with the power of an Old God.',12,0,100.0,1,0,3414,'Corpse of Forgemaster Finlay to Player'),
(46819,7,0,'The weapon which you seek is called the Hammer of Twilight.',12,0,100.0,1,0,3417,'Corpse of Forgemaster Finlay to Player'),
(46819,8,0,'Now leave me be. I see the Light....',12,0,100.0,15,0,3416,'Corpse of Forgemaster Finlay to Player')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
DELETE FROM `creature_queststarter` WHERE quest IN(27719,27798,27711,27712);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46413,27719),
(46413,27798),
(45796,27711),
(45675,27712)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27719,27798,27711,27712);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(45796,27719),
(45675,27798),
(46243,27711),
(46243,27712)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=27661,NextQuestId=0,OfferRewardText='The Hammer of Twilight? And you say you got this information out of a drowned Wildhammer dwarf? You''re kidding, right? ',Details='Take my Water of Life and pass it into the corpse of the drowned dwarf.$B$BHe was a worker of metals in life, and though his body now feeds my loch, the Water will allow him to tell you what you want to know.$B$BThen, take your information and be gone from my demesne.',Objectives='Use the Water of Life to extract information from the Corpse of Forgemaster Finlay.',SourceItemId=62503 WHERE Id=27719;
UPDATE `quest_template` SET PrevQuestId=27661,NextQuestId=0,OfferRewardText='The Hammer of Twilight? And you say you got this information out of a drowned Wildhammer dwarf? You''re kidding, right? ',Details='Take my Water of Life and pass it into the corpse of the drowned dwarf.$B$BHe was a worker of metals in life, and though his body now feeds my loch, the Water will allow him to tell you what you want to know.$B$BThen take your information and be gone from my demesne.',Objectives='Use the Water of Life to extract information from the Corpse of Forgemaster Finlay.',SourceItemId=62503 WHERE Id=27798;
UPDATE `quest_template` SET PrevQuestId=27702,NextQuestId=0,OfferRewardText='$n, glad you''re back! Have I got something fun for us to do! ',Details='The Earthcaller''s initiate, Goldmine, has need of you.$B$BI think that they''re ready for you to help them with whatever''s down in that mine.',Objectives='Speak with Initiate Goldmine at the Elementium Depths in the Twilight Highlands.' WHERE Id=27711;
UPDATE `quest_template` SET PrevQuestId=27703,NextQuestId=0,OfferRewardText='$n, glad you''re back! Have I got something fun for us to do! ',Details='The Earthcaller has a goblin initiate? Goldmine is his name? He has need of you.$B$BI think that they''re ready for you to do their dirty work with whatever''s down in that mine.',Objectives='Speak with Initiate Goldmine at the Elementium Depths in the Twilight Highlands.' WHERE Id=27712;
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27719,27798,27711,27712);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27719,0,0,6,0,469,0,0,0,0,'','Water of Life faction progression'),
(19,0,27719,0,0,8,0,27661,0,0,0,0,'','Water of Life faction progression'),
(20,0,27719,0,0,6,0,469,0,0,0,0,'','Water of Life faction progression'),
(20,0,27719,0,0,8,0,27661,0,0,0,0,'','Water of Life faction progression'),
(19,0,27798,0,0,6,0,67,0,0,0,0,'','Water of Life faction progression'),
(19,0,27798,0,0,8,0,27661,0,0,0,0,'','Water of Life faction progression'),
(20,0,27798,0,0,6,0,67,0,0,0,0,'','Water of Life faction progression'),
(20,0,27798,0,0,8,0,27661,0,0,0,0,'','Water of Life faction progression'),
(19,0,27711,0,0,6,0,469,0,0,0,0,'','Water of Life faction progression'),
(19,0,27711,0,0,8,0,27702,0,0,0,0,'','Water of Life faction progression'),
(19,0,27711,0,0,8,0,27719,0,0,0,0,'','Water of Life faction progression'),
(19,0,27711,0,0,8,0,27659,0,0,0,0,'','Water of Life faction progression'),
(19,0,27711,0,0,8,0,27662,0,0,0,0,'','Water of Life faction progression'),
(20,0,27711,0,0,6,0,469,0,0,0,0,'','Water of Life faction progression'),
(20,0,27711,0,0,8,0,27702,0,0,0,0,'','Water of Life faction progression'),
(20,0,27711,0,0,8,0,27719,0,0,0,0,'','Water of Life faction progression'),
(20,0,27711,0,0,8,0,27659,0,0,0,0,'','Water of Life faction progression'),
(20,0,27711,0,0,8,0,27662,0,0,0,0,'','Water of Life faction progression'),
(19,0,27712,0,0,6,0,67,0,0,0,0,'','Water of Life faction progression'),
(19,0,27712,0,0,8,0,27703,0,0,0,0,'','Water of Life faction progression'),
(19,0,27712,0,0,8,0,27798,0,0,0,0,'','Water of Life faction progression'),
(19,0,27712,0,0,8,0,27659,0,0,0,0,'','Water of Life faction progression'),
(19,0,27712,0,0,8,0,27662,0,0,0,0,'','Water of Life faction progression'),
(20,0,27712,0,0,6,0,67,0,0,0,0,'','Water of Life faction progression'),
(20,0,27712,0,0,8,0,27703,0,0,0,0,'','Water of Life faction progression'),
(20,0,27712,0,0,8,0,27798,0,0,0,0,'','Water of Life faction progression'),
(20,0,27712,0,0,8,0,27659,0,0,0,0,'','Water of Life faction progression'),
(20,0,27712,0,0,8,0,27662,0,0,0,0,'','Water of Life faction progression')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
