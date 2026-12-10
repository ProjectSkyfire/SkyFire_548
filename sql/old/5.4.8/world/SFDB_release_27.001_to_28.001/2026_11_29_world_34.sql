-- Restore the Horde bait, weakened-drake capture and Demon Chain handoff.
-- Capture credit requires arrival at Bloodgulch; bait remains reusable on a failed attempt.
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35023,`modelid2`=0 WHERE entry=46313;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35580,`modelid2`=0,AIName='',ScriptName='npc_twilight_baited_drake' WHERE entry=47422;
UPDATE `creature_template` SET `minlevel`=84,`maxlevel`=84,`Health_mod`=1.1,`mindmg`=3097.0,`maxdmg`=5266.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=1147,`modelid2`=0,AIName='',ScriptName='npc_twilight_drake_bait_prop' WHERE entry=47427;
UPDATE `creature_template` SET VehicleId=1275,InhabitType=5 WHERE entry=47422;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=46313;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(88449,'spell_twilight_drake_bait'),
(8873,'spell_twilight_baited_breath')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1135000,46313,0,1,0,0,35023,0,-3709.820068,-5326.790039,36.918701,0.750492,300,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
UPDATE `quest_template` SET PrevQuestId=0,ExclusiveGroup=0,SourceItemId=0,Details='You can hold your own on the ground, $n. I''ll give you that.$B$BBut we Dragonmaw dominate the skies as well as land. Until you can prove to me you can handle a drake as well as a Dragonmaw, your Horde is nothing to me.$B$BLet''s see if you can wrangle one back to Bloodgulch.$B$BFirst you''ll need bait. Go out and kill one of the gryphons that wander the woods west or northeast of here. Make sure it''s untamed! Drakes hate the stink of dwarf on their food.$B$BGet the gryphon carcass and you''ll know what to do.',Objectives='Get a Fresh Gryphon Carcass.',OfferRewardText='<You gather up the fresh carcass.> ' WHERE Id=28041;
UPDATE `quest_template` SET PrevQuestId=28041,ExclusiveGroup=0,SourceItemId=62917,Details='<You sling the gore-spattered gryphon corpse over your shoulder, its wings dragging to the ground.>$B$B<Highland Black Drakes roost just southwest of the Crucible of Carnage, along a ring of low mountain peaks.>$B$B<If you drop the gryphon corpse there, a drake is sure to start feeding. With its guard down, you should be able to attack it until it is weak enough to mount and fly.>',Objectives='Lure in a Baited Black Drake, attack it until it is weak, and then ride it back to Bloodgulch. ',OfferRewardText='That was an impressive aerial display, $n, but I wish it had come at a better time. Narkrall is a great warrior, but he''s also an impatient fool. He''s about to get himself killed ... and we''re about to lose one of our most important weapons in the battle for the Highlands! ' WHERE Id=28043;
UPDATE `quest_template` SET PrevQuestId=28043,ExclusiveGroup=0,SourceItemId=0,Details='Narkrall revealed to me the secret of his influence over the drakes in this area. I thought the Demon Chain was a myth, but he''s had it all along.$B$BAnd now the fool is about to lose it!$B$BHis life is meaningless to me but the Dragonmaw can''t afford to lose that artifact. Follow him north, up to Thundermar. The city will be in chaos, so you may be able to land undetected. Return to me with the Demon Chain, even if you have to remove it from Narkrall''s corpse.$B$BFind that artifact, $n!',Objectives='Acquire the Demon Chain.',OfferRewardText=' If the stories are true, $n, it was on this length of chain that Deathwing had once fastened the Demon Soul, forged in his bid to control the other dragonflights. The Demon Stone has long been destroyed but perhaps this hunk of elementium holds some residual power... You''ve done a great thing today. ' WHERE Id=28123;
UPDATE `item_template` SET spellcharges_1=0 WHERE entry=62917;
DELETE FROM `creature_queststarter` WHERE quest IN(28041,28043,28123);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46313,28041),
(46313,28043),
(47417,28043),
(47417,28123)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(28041,28043,28123);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46313,28041),
(47417,28043),
(47417,28123)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(28041,28043,28123);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,28041,0,0,6,0,67,0,0,0,0,'','Baited drake progression'),
(19,0,28041,0,0,8,0,27751,0,0,0,0,'','Baited drake progression'),
(19,0,28041,0,0,8,0,27929,0,0,0,0,'','Baited drake progression'),
(20,0,28041,0,0,6,0,67,0,0,0,0,'','Baited drake progression'),
(20,0,28041,0,0,8,0,27751,0,0,0,0,'','Baited drake progression'),
(20,0,28041,0,0,8,0,27929,0,0,0,0,'','Baited drake progression'),
(19,0,28043,0,0,6,0,67,0,0,0,0,'','Baited drake progression'),
(19,0,28043,0,0,8,0,28041,0,0,0,0,'','Baited drake progression'),
(20,0,28043,0,0,6,0,67,0,0,0,0,'','Baited drake progression'),
(20,0,28043,0,0,8,0,28041,0,0,0,0,'','Baited drake progression'),
(19,0,28123,0,0,6,0,67,0,0,0,0,'','Baited drake progression'),
(19,0,28123,0,0,8,0,28043,0,0,0,0,'','Baited drake progression'),
(20,0,28123,0,0,6,0,67,0,0,0,0,'','Baited drake progression'),
(20,0,28123,0,0,8,0,28043,0,0,0,0,'','Baited drake progression')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=4 AND SourceGroup=35625 AND SourceEntry=63036;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(4,35625,63036,0,0,9,0,28123,0,0,0,0,'','Demon Chain only during its quest')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
