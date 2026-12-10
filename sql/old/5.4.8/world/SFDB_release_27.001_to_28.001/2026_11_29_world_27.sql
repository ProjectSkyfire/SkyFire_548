-- Restore the Skullcrusher finale, allied revives, altars and reinforcements.
-- Keep cinematic and combat actors private; preserve world events, rare pools and locales.
UPDATE `creature_template` SET `minlevel`=88,`maxlevel`=88,`Health_mod`=1.0,`mindmg`=9001.0,`maxdmg`=15302.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=169,`modelid2`=35324,AIName='',ScriptName='npc_twilight_hammer_finale' WHERE entry=46717;
UPDATE `creature_template` SET `minlevel`=87,`maxlevel`=87,`Health_mod`=150.0,`mindmg`=7052.0,`maxdmg`=11989.0,`dmg_multiplier`=15.8,`baseattacktime`=2000,`modelid1`=18698,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_finale_boss' WHERE entry=46732;
UPDATE `creature_template` SET `minlevel`=88,`maxlevel`=88,`Health_mod`=1.0,`mindmg`=9001.0,`maxdmg`=15302.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=22452,`modelid2`=20570,AIName='',ScriptName='npc_skullcrusher_finale' WHERE entry=46904;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=5.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=37.700001,`baseattacktime`=2000,`modelid1`=35332,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=46885;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=15.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=35.0,`baseattacktime`=2000,`modelid1`=34974,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=46892;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=15.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=42.200001,`baseattacktime`=2000,`modelid1`=34613,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=46893;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=20.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=35.0,`baseattacktime`=2000,`modelid1`=34288,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=46895;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=20.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=35.0,`baseattacktime`=2000,`modelid1`=33263,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=46897;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=5.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=48.0,`baseattacktime`=2000,`modelid1`=34602,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=47039;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35040,`modelid2`=35041,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=50600;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.1,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=34664,`modelid2`=34665,AIName='',ScriptName='npc_skullcrusher_ally' WHERE entry=50603;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=38384,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50635;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=37038,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50636;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=37042,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50638;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=37041,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50640;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=37043,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50643;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=33537,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50653;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=37148,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_prop' WHERE entry=50655;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=20.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=35.0,`baseattacktime`=2000,`modelid1`=18698,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_scene_actor' WHERE entry=46899;
UPDATE `creature_template` SET `minlevel`=88,`maxlevel`=88,`Health_mod`=1050.0,`mindmg`=9001.0,`maxdmg`=15302.0,`dmg_multiplier`=35.0,`baseattacktime`=1500,`modelid1`=34576,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_scene_actor' WHERE entry=46900;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=11686,`modelid2`=0,AIName='',ScriptName='npc_skullcrusher_scene_actor' WHERE entry=46905;
UPDATE `creature_template` SET npcflag=3,unit_flags=768 WHERE entry=46717;
UPDATE `creature_template` SET VehicleId=0,npcflag=0,InhabitType=7,modelid1=11686,modelid2=0 WHERE entry=46904;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=46732;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=46899;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=46900;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=46905;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50635;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50636;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50638;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50640;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50643;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50653;
UPDATE `creature_template` SET npcflag=0,RegenHealth=0 WHERE entry=50655;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50635;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50636;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50638;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50640;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50643;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50653;
UPDATE `creature_template` SET unit_flags=768,faction_A=35,faction_H=35 WHERE entry=50655;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(50635,88252,0,0),
(50636,88252,0,0),
(50638,88252,0,0),
(50643,88252,0,0),
(50653,88252,0,0),
(50655,88252,0,0),
(46885,93799,1,0),
(46892,93799,1,0),
(46893,93799,1,0),
(46895,93799,1,0),
(46897,93799,1,0),
(47039,93799,1,0)
ON DUPLICATE KEY UPDATE `spell_id`=VALUES(`spell_id`),`cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(93768,'spell_skullcrusher_owned_area'),
(93777,'spell_skullcrusher_owned_area'),
(93778,'spell_skullcrusher_owned_area'),
(93780,'spell_skullcrusher_owned_area'),
(93782,'spell_skullcrusher_owned_area'),
(93786,'spell_skullcrusher_owned_area'),
(93787,'spell_skullcrusher_owned_area'),
(93789,'spell_skullcrusher_owned_area'),
(93790,'spell_skullcrusher_owned_area'),
(93797,'spell_skullcrusher_owned_area'),
(93822,'spell_skullcrusher_owned_area'),
(93799,'spell_skullcrusher_revive')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(46900,0,0,'Back, vermin! (Insects! Weak and small!)',14,0,100,25,4005,22110,'Skullcrusher confrontation'),
(46900,1,0,'Look, mortal, upon the instrument of your undoing. (The Hammer, hand of the Gods Below.) Forged of molten blood... (...gift of the master. His gift!) Shaped upon the Last Altar of Storm.',14,0,100,408,16079,22111,'Skullcrusher confrontation'),
(46900,2,0,'The Hammer of Twilight. (The Hammer of Twilight!) Commissioned by the Aspect of Death. It is the breaker of worlds. It is not yours to wield. (Kill the intruders!) Kill them all!',14,0,100,408,16007,22112,'Skullcrusher confrontation'),
(46900,3,0,'What Deathwing has set in motion... (...no man can stop.) No man! Least of all you wretches. (Show them. Show them their end!)',14,0,100,408,15090,22113,'Skullcrusher confrontation')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
DELETE FROM `creature_queststarter` WHERE quest IN(27782,27783,27784,27786,27787,27788);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46243,27782),
(46243,27783),
(45796,27784),
(45675,27786),
(46717,27787),
(46717,27788)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27782,27783,27784,27786,27787,27788);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(45796,27782),
(45675,27783),
(46717,27784),
(46717,27786),
(45668,27787),
(45658,27788)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=27745,NextQuestId=27784,Details='We''ve had some good times. I''m really sorry to see you go. But, Mathias says he needs you.$B$BHe said it''s urgent!$B$BSo, you want to grab a drink or something after whatever, $g buddy : lady;?',Objectives='Speak with Master Mathias Shaw at the Twilight Citadel in the Twilight Highlands.',OfferRewardText='Good, you''re back. We know where Cho''gall''s ultimate weapon is located! ' WHERE Id=27782;
UPDATE `quest_template` SET PrevQuestId=27745,NextQuestId=27786,Details='We''ve had some good times. I''m really sorry to see you go. But, Garona says she needs you.$B$BShe said it''s urgent!$B$BSo, you want to grab a drink or something after whatever, $g buddy : lady;?',Objectives='Speak with Garona Halforcen at the Twilight Citadel in the Twilight Highlands.',OfferRewardText='Good, you''re back. It''s about time. We know where Cho''gall''s ultimate weapon is located! ' WHERE Id=27783;
UPDATE `quest_template` SET PrevQuestId=27782,NextQuestId=27787,Details='While you were in the mine, I was able to figure out where the Hammer of Twilight is being kept. They created it at the Altar of Twilight to the south.$B$BMore important than that, the cultists have made a critical error: Cho''gall is personally overseeing its final construction.$B$BMany SI:7 died to bring us this information.',Objectives='Get to the Hammer of Twilight.',OfferRewardText='The Hammer of Twilight floats in the middle of the altar, unprotected.... ' WHERE Id=27784;
UPDATE `quest_template` SET PrevQuestId=27783,NextQuestId=27788,Details='While you were in the mine, I was able to figure out where the Hammer of Twilight is being kept. They created it at the Altar of Twilight to the south.$B$BMore important than that, the cultists have made a critical error: Cho''gall is personally overseeing its final construction.$B$B<Garona begins sharpening her blades.>$B$BMany Kor''kron died to bring us this information.',Objectives='Get to the Hammer of Twilight.',OfferRewardText='The Hammer of Twilight floats in the middle of the altar, unprotected.... ' WHERE Id=27786;
UPDATE `quest_template` SET PrevQuestId=27784,NextQuestId=0,Details='It was a trap! Cho''gall lured you in with the Hammer of Twilight so that his gronn could finish you off.$B$BSurvive and slay Skullcrusher the Mountain!',Objectives='Survive and then slay Skullcrusher the Mountain.',OfferRewardText='You did it, lad! You beat that damned gronn and sent Cho''gall packing into the Twilight Bastion. Don''t you worry. With your help and that of your friends, we''ll get in there and we''ll kill Cho''gall once and for all! ' WHERE Id=27787;
UPDATE `quest_template` SET PrevQuestId=27786,NextQuestId=0,Details='It was a trap! Cho''gall lured you in with the Hammer of Twilight so that his gronn could finish you off.$B$BSurvive and slay Skullcrusher the Mountain!',Objectives='Survive and then slay Skullcrusher the Mountain.',OfferRewardText='You did it, $n! You beat that damned gronn and sent Cho''gall packing into the Twilight Bastion. Don''t you worry. With your help and that of your friends, we''ll get in there and we''ll kill Cho''gall once and for all! ' WHERE Id=27788;
UPDATE `creature` SET phaseId=304,phaseGroup=0,MovementType=0,spawndist=0 WHERE guid=89842 AND id=46717;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4922,169,'Normal world'),
(4922,304,'The Hammer of Twilight confrontation'),
(5473,169,'Normal world'),
(5473,304,'The Hammer of Twilight confrontation'),
(5584,169,'Normal world'),
(5584,304,'The Hammer of Twilight confrontation')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27782,27783,27784,27786,27787,27788)) OR (SourceTypeOrReferenceId=26 AND SourceGroup=304 AND SourceEntry IN(4922,5473,5584));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27782,0,0,6,0,469,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27782,0,0,8,0,27745,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27782,0,0,6,0,469,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27782,0,0,8,0,27745,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27783,0,0,6,0,67,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27783,0,0,8,0,27745,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27783,0,0,6,0,67,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27783,0,0,8,0,27745,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27784,0,0,6,0,469,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27784,0,0,8,0,27782,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27784,0,0,6,0,469,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27784,0,0,8,0,27782,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27786,0,0,6,0,67,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27786,0,0,8,0,27783,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27786,0,0,6,0,67,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27786,0,0,8,0,27783,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27787,0,0,6,0,469,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27787,0,0,8,0,27784,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27787,0,0,6,0,469,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27787,0,0,8,0,27784,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27788,0,0,6,0,67,0,0,0,0,'','Skullcrusher faction progression'),
(19,0,27788,0,0,8,0,27786,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27788,0,0,6,0,67,0,0,0,0,'','Skullcrusher faction progression'),
(20,0,27788,0,0,8,0,27786,0,0,0,0,'','Skullcrusher faction progression'),
(26,304,4922,0,0,6,0,469,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,4922,0,0,8,0,27782,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,4922,0,0,8,0,27787,0,0,1,0,'','Hammer of Twilight stage'),
(26,304,4922,0,1,6,0,67,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,4922,0,1,8,0,27783,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,4922,0,1,8,0,27788,0,0,1,0,'','Hammer of Twilight stage'),
(26,304,5473,0,0,6,0,469,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5473,0,0,8,0,27782,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5473,0,0,8,0,27787,0,0,1,0,'','Hammer of Twilight stage'),
(26,304,5473,0,1,6,0,67,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5473,0,1,8,0,27783,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5473,0,1,8,0,27788,0,0,1,0,'','Hammer of Twilight stage'),
(26,304,5584,0,0,6,0,469,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5584,0,0,8,0,27782,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5584,0,0,8,0,27787,0,0,1,0,'','Hammer of Twilight stage'),
(26,304,5584,0,1,6,0,67,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5584,0,1,8,0,27783,0,0,0,0,'','Hammer of Twilight stage'),
(26,304,5584,0,1,8,0,27788,0,0,1,0,'','Hammer of Twilight stage')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
