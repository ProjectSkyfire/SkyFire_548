-- Restore the Ring of the Elements and the staged Iso'rath campaign.
-- Creature GUIDs 1128000..1128099. Keep events, rare pools, and locales unchanged.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1128000,45432,0,1,0,0,32963,0,-2562.600098,-4778.410156,180.863998,4.17134,300,0.0,0),
(1128001,45386,0,1,289,0,32957,0,-2554.409912,-4747.169922,180.740005,5.11381,300,0.0,0),
(1128002,45391,0,1,0,0,31600,0,-2551.379883,-4756.140137,180.664001,1.67552,300,0.0,0),
(1128003,45332,0,1,0,0,33035,0,-2526.969971,-4758.580078,180.565002,4.79965,300,0.0,0),
(1128004,45392,0,1,0,0,33042,0,-2563.570068,-4679.200195,161.348999,2.74017,300,3.0,1),
(1128005,45435,0,1,0,0,17703,0,-2530.040039,-4784.100098,180.007004,4.62512,300,0.0,0),
(1128006,45435,0,1,0,0,17703,0,-2536.360107,-4780.47998,180.007004,4.5204,300,0.0,0),
(1128007,45435,0,1,0,0,17703,0,-2539.179932,-4782.100098,180.007004,4.43314,300,0.0,0),
(1128008,45435,0,1,0,0,17703,0,-2523.610107,-4782.410156,180.007004,4.5204,300,0.0,0),
(1128009,50365,0,1,0,0,33020,0,-2534.25,-4785.330078,180.005997,4.45059,300,3.0,1),
(1128010,45362,0,1,288,0,32957,0,-2793.51001,-4767.560059,193.692001,1.13628,300,0.0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1128000,0,0,0,1,0,NULL),
(1128001,0,0,65536,1,0,NULL),
(1128002,0,0,65536,1,0,NULL),
(1128003,0,0,0,1,0,NULL),
(1128004,0,0,0,1,0,'78148 78150 83458'),
(1128005,0,0,0,1,0,''),
(1128006,0,0,0,1,0,''),
(1128007,0,0,0,1,0,''),
(1128008,0,0,0,1,0,''),
(1128009,0,0,65536,1,0,'49415'),
(1128010,0,0,65536,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45332;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45391;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45362;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45386;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45432;
UPDATE `creature_template` SET npcflag=1,AIName='',ScriptName='npc_isorath_gryphon' WHERE entry=45435;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_gryphon',VehicleId=1106,InhabitType=7,npcflag=0,unit_flags=768 WHERE entry=47973;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_gryphon',VehicleId=1317,InhabitType=7,npcflag=0,unit_flags=768 WHERE entry=48327;
DELETE FROM `creature_queststarter` WHERE quest IN(27374,27375,27299,27300,27301,27302,27303,27376,27377,27378,27379,27380);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(48367,27374),
(49374,27374),
(46324,27375),
(45332,27299),
(45332,27300),
(45391,27301),
(45432,27302),
(45362,27303),
(45332,27376),
(47991,27377),
(48051,27378),
(48059,27379),
(48731,27379),
(48732,27379),
(48733,27379),
(48734,27379),
(48059,27380),
(45332,27380)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27374,27375,27299,27300,27301,27302,27303,27376,27377,27378,27379,27380);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(45332,27374),
(45332,27375),
(45332,27299),
(45332,27300),
(45362,27301),
(45432,27302),
(45386,27303),
(47991,27376),
(48051,27377),
(48059,27378),
(48059,27379),
(45332,27380)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=28655,NextQuestId=0,OfferRewardText='Welcome, brotha. You''ve chosen a harsh time to be joinin'' us, but that is to our fortune. We could use ya help. ',Details='I can''t believe it, $n. Me own son - me own flesh and blood! Throwing his lot in with those fiends from the Twilight''s Hammer. Did you see what he became when he tried to destroy the wedding? Oh ... why? Why?$B$BIt''s that beast, $n. The enormous mouth emerging from the earth to our west. "The Maw of Madness!" My son said it spoke to him, but I thought it was just nightmares.$B$BThe Earthen Ring is trying to destroy it. Go to Earthcaller Torunscar, west of here, and see how you can help!',Objectives='Speak to Earthcaller Torunscar at the Ring of the Elements.' WHERE Id=27374;
UPDATE `quest_template` SET PrevQuestId=27945,NextQuestId=0,OfferRewardText='Welcome, brotha. You''ve chosen a harsh time to be joinin'' us, but that is to our fortune. We could use ya help. ',Details='A beast, $n! I saw a beast. A great maw, an even greater hungering. They can''t possibly know what they unleashed.$B$BIt is here. Its terrible shapeless body is erupting right into the Highlands.$B$BI saw you in my vision, $n. You struggle with the Earthen Ring to contain the beast. You will face the darkness.$B$BGo now, before the beast grows in power. Speak to Earthcaller Torunscar at the Circle of the Elements, northwest of here atop the ridge beyond the ruined Drakgor Encampment. Hurry!',Objectives='Speak with Earthcaller Torunscar at the Ring of the Elements.' WHERE Id=27375;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,OfferRewardText='Tank ya, $c. A bit of breathin'' room helps a lot. ',Details='It won''t be takin'' much convincin'' to turn us against da Twilight - dat''s already our goal. We''ve already come to battle here though, so we may be needin'' ya help before we can turn towards dey''re fortress.$B$BDa Twilight have already brought Iso''rath up from da ground to the south, I''m sure ya noticed. It''s tentacles have been burstin'' from da ground all around us. We could use a hand beatin'' them down if you be willin''.',Objectives='Kill 3 Tentacles of Iso''rath.' WHERE Id=27299;
UPDATE `quest_template` SET PrevQuestId=27299,NextQuestId=0,OfferRewardText='Revenge is bittersweet, but I''m glad we be havin'' someone as powerful as you do see dis done. ',Details='Da Twilight''s Hammer have destroyed a Dragonmaw town to the south and are performin'' dey''re summonin'' rituals from there. Offer dem no respite to continue wit dey''re incantations. Bring tha battle to dem!',Objectives='Kill 12 Twilight''s Hammer at the Ruins of Drakgor.' WHERE Id=27300;
UPDATE `quest_template` SET PrevQuestId=27299,NextQuestId=0,OfferRewardText='Thank the elements that you''ve come. Did my brothers send you? ',Details='We are preparing a ritual that may be of use in destroying Iso''rath, the old god bred abomination that the Twilight''s Hammer have brought up from the depths. We are delayed though, for one of our strongest was captured during an assault on their encampment.$B$BEarthcaller Yevaa is within the ruins to the south. She is not dead. I am sure of it. Please, rescue her. If any of us is deserving of your aid, it is her.',Objectives='Find Earthcaller Yevaa within the Ruins of Drakgor.' WHERE Id=27301;
UPDATE `quest_template` SET PrevQuestId=27299,NextQuestId=0,OfferRewardText='Now that''s what I''m talkin'' about! Can you think of all the uses for this stuff? I definitely can''t. But I can think of a lot, and I''m liking the possibilities. ',Details='I''m new to this gig. Very new. But ya know what? That gives me perspective!$B$BThese shaman buddies of mine have come upon somethin'' great, but they''re too single minded! They lean on the elements and they forget to make use of the common materials all around them.$B$BIn the ruins to the south, I saw those Twilight goons tote in barrels of flammable oil! They used it when they razed the town. I say we use it when we raze them.',Objectives='Gather 10 barrels of Pyreburn Oil.' WHERE Id=27302;
UPDATE `quest_template` SET PrevQuestId=27301,NextQuestId=0,OfferRewardText='Thank you, $n. You are quite capable. I''m extremely grateful that you''ve chosen to aid us. ',Details='It goes without saying that I had no desire to stay here, but there were materials we needed for the ritual... I delayed to secure them, and that is what lead to my capture.$B$BI will return to the circle, but I would be indebted to you if you would finish what I could not. We need hearts from the bound fire elementals that the Twilight''s Hammer enslave in the western portion of the encampment.$B$BThe elementals are without hope, but in this sacrifice they can extract their revenge.$B$BFind me at camp.',Objectives='Gather 5 Fleshburner Hearts.' WHERE Id=27303;
UPDATE `quest_template` SET PrevQuestId=27300,NextQuestId=0,OfferRewardText='The tentacles swept us off of our gryphons as well! They were far more nimble than we anticipated. No matter. We were prepared for this possibility. I can summon the elemental from here if you can keep me safe. ',Details='We are ready to attack the beast. First, we need to destroy it''s tentacles, then Yevaa will perform a ritual to summon a powerful fire elemental that we will drop into its maw.$B$BI want you to fly out with our first group attack. Hold steady until an opportunity presents itself, then join the battle with the rest of the shaman in cutting the tentacles down.$B$BTake any one of the gryphons when you''re ready to join the assault.',Objectives='Mount a gryphon to join the attack on Iso''rath.' WHERE Id=27376;
UPDATE `quest_template` SET PrevQuestId=27376,NextQuestId=0,OfferRewardText='I''ve brought you back from the brink of death, hero! Deathwing is upon us! We need your help. ',Details='We knew this was a possibility, but we had no idea how the beast would defend itself. Iso''rath''s body is reacting quickly to our threat.$B$BI can complete the summoning from here, but only if you can hold back Iso''rath''s defenses. Keep them busy! We will survive this!',Objectives='Defend yourself and Earthcaller Yevaa from Iso''rath''s bodily defenses.' WHERE Id=27377;
UPDATE `quest_template` SET PrevQuestId=27377,NextQuestId=0,OfferRewardText='You''re awake! Thank the elements. I''d almost lost all hope. ',Details='There''s no time! Deathwing struck before we could form against him. If you do not stop him, the Earthen Ring will end this day!',Objectives='Defeat Deathwing, the Aspect of Death.' WHERE Id=27378;
UPDATE `quest_template` SET PrevQuestId=27378,NextQuestId=0,OfferRewardText='United with the Earthen Ring, we can survive the horrors of Iso''rath. Now it is time to turn our vengeance upon him! ',Details='We need you! You were stuck in some kind of nightmare. So are many of the other shaman.$B$BIt doesn''t matter... our plan is falling apart. Some of our shaman are channeling protective auras that should combat the digestive juices and keep you alive, but we need you to rescue the other shaman from the tentacles.  We won''t be able to defeat Iso''rath without them!$B$BDon''t stay out in the stomach without the other shaman for too long or you''ll be digested alive!',Objectives='Rescue Hargoth Dimblaze, Earthmender Duarn, Stormcaller Jalara, and Stormcaller Mylra.$B$BReturn to the safety of the other shaman if Iso''rath''s defenses are eating away at you.' WHERE Id=27379;
UPDATE `quest_template` SET PrevQuestId=27379,NextQuestId=0,OfferRewardText='You saved many of my closest allies today, $n. I can only imagine what horrors you witnessed within Iso''rath, but you have the thanks of all of the Earthen Ring. ',Details='Iso''rath''s brain is revealed! The shaman you''ve saved should keep you somewhat safe amidst his defenses.$B$BStrike at the brain and destroy Iso''rath!',Objectives='Destroy the Brain of Iso''rath.' WHERE Id=27380;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(5437,169,'Normal world'),
(5437,288,'Yevaa before leaving the ruins'),
(5437,289,'Yevaa returned to the Ring'),
(5439,169,'Normal world'),
(5439,288,'Yevaa before leaving the ruins'),
(5439,289,'Yevaa returned to the Ring')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27374,27375,27299,27300,27301,27302,27303,27376,27377,27378,27379,27380)) OR (SourceTypeOrReferenceId=26 AND SourceGroup IN(288,289) AND SourceEntry IN(5437,5439));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27374,0,0,6,0,469,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27374,0,0,8,0,28655,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27374,0,0,6,0,469,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27374,0,0,8,0,28655,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27375,0,0,6,0,67,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27375,0,0,8,0,27945,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27375,0,0,6,0,67,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27375,0,0,8,0,27945,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27299,0,0,6,0,469,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27299,0,0,8,0,27374,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27299,0,1,6,0,67,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27299,0,1,8,0,27375,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27299,0,0,6,0,469,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27299,0,0,8,0,27374,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27299,0,1,6,0,67,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27299,0,1,8,0,27375,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27300,0,0,8,0,27299,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27300,0,0,8,0,27299,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27301,0,0,8,0,27299,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27301,0,0,8,0,27299,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27302,0,0,8,0,27299,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27302,0,0,8,0,27299,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27303,0,0,8,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27303,0,0,8,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27376,0,0,8,0,27300,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27376,0,0,8,0,27302,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27376,0,0,8,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27376,0,0,8,0,27300,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27376,0,0,8,0,27302,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27376,0,0,8,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27377,0,0,8,0,27376,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27377,0,0,8,0,27376,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27378,0,0,8,0,27377,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27378,0,0,8,0,27377,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27379,0,0,8,0,27378,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27379,0,0,8,0,27378,0,0,0,0,'','Iso''rath campaign stage'),
(19,0,27380,0,0,8,0,27379,0,0,0,0,'','Iso''rath campaign stage'),
(20,0,27380,0,0,8,0,27379,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5437,0,0,9,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5437,0,0,9,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5437,0,0,28,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5437,0,0,8,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,289,5437,0,0,9,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5437,0,1,28,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5437,0,1,9,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5437,0,1,28,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5437,0,1,8,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,289,5437,0,1,28,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5437,0,2,8,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5437,0,2,9,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5437,0,2,28,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5437,0,2,8,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,289,5437,0,2,8,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5439,0,0,9,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5439,0,0,9,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5439,0,0,28,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5439,0,0,8,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,289,5439,0,0,9,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5439,0,1,28,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5439,0,1,9,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5439,0,1,28,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5439,0,1,8,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,289,5439,0,1,28,0,27303,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5439,0,2,8,0,27301,0,0,0,0,'','Iso''rath campaign stage'),
(26,288,5439,0,2,9,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5439,0,2,28,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,288,5439,0,2,8,0,27303,0,0,1,0,'','Iso''rath campaign stage'),
(26,289,5439,0,2,8,0,27303,0,0,0,0,'','Iso''rath campaign stage')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
