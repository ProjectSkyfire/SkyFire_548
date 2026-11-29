-- Restore the Crucible of Carnage arena residents and staged encounters.
-- Champions and combat hazards are summoned only while a match is active.
-- Preserve event pools, rare pools, and locale tables.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1130000,46936,0,1,0,0,12829,0,-4207.669922,-5111.709961,26.2267,4.86947,300,0.0,0),
(1130001,48390,0,1,0,0,36203,0,-4258.359863,-5001.509766,50.4188,5.48033,300,3.0,1),
(1130002,48390,0,1,0,0,36204,0,-4261.819824,-5013.72998,49.997398,6.00393,300,3.0,1),
(1130003,48390,0,1,0,0,36206,0,-4232.790039,-5042.810059,40.959499,2.62459,300,0.0,2),
(1130004,48390,0,1,0,0,36204,0,-4239.859863,-5005.879883,49.7724,1.3439,300,3.0,1),
(1130005,48384,0,1,0,0,10374,0,-4270.600098,-5114.319824,26.682199,1.93005,300,0.0,2),
(1130006,48381,0,1,0,0,36136,0,-4240.689941,-5005.060059,49.880299,0.331613,300,3.0,1),
(1130007,48390,0,1,0,0,36206,0,-4240.169922,-5000.529785,49.997398,3.61283,300,3.0,1),
(1130008,46935,0,1,0,0,17836,0,-4205.509766,-5111.839844,26.268801,5.13127,300,0.0,0),
(1130009,47512,0,1,0,0,30823,0,-4311.419922,-5130.129883,51.216,5.91001,300,0.0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1130000,0,0,0,1,0,NULL),
(1130001,0,0,3,1,0,NULL),
(1130002,0,0,0,1,0,NULL),
(1130003,11300030,0,0,0,0,NULL),
(1130004,0,0,0,1,0,NULL),
(1130005,11300050,0,0,0,0,NULL),
(1130006,0,0,65536,1,0,'89954'),
(1130007,0,0,1,1,0,NULL),
(1130008,0,0,0,1,0,NULL),
(1130009,0,0,65536,1,133,'87872')
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(11300030,1,-4225.759766,-5046.419922,41.972599,0.0,0,0,0,100,0),
(11300030,2,-4226.680176,-5046.029785,41.972599,0.0,0,0,0,100,0),
(11300030,3,-4228.470215,-5045.27002,41.580898,0.0,0,0,0,100,0),
(11300030,4,-4232.819824,-5042.799805,40.955898,0.0,0,0,0,100,0),
(11300030,5,-4241.27002,-5037.990234,41.2402,0.0,0,0,0,100,0),
(11300030,6,-4241.27002,-5037.990234,41.2402,0.0,0,0,0,100,0),
(11300050,1,-4269.379883,-5119.120117,26.629801,0.0,0,0,0,100,0),
(11300050,2,-4269.529785,-5118.129883,26.629801,0.0,0,0,0,100,0),
(11300050,3,-4269.790039,-5116.470215,26.629801,0.0,0,0,0,100,0),
(11300050,4,-4275.569824,-5101.080078,27.004801,0.0,0,0,0,100,0),
(11300050,5,-4275.569824,-5101.080078,27.004801,0.0,0,0,0,100,0)
ON DUPLICATE KEY UPDATE `point`=VALUES(`point`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`delay`=VALUES(`delay`),`move_flag`=VALUES(`move_flag`),`action`=VALUES(`action`),`action_chance`=VALUES(`action_chance`),`wpguid`=VALUES(`wpguid`);
UPDATE `creature_template` SET npcflag=npcflag | 3,AIName='',ScriptName='npc_twilight_crucible_promoter',unit_flags=768 WHERE entry=46935;
UPDATE `creature_template` SET npcflag=npcflag | 2,unit_flags=768 WHERE entry=46936;
UPDATE `creature_template` SET unit_flags=unit_flags | 768 WHERE entry=47512;
UPDATE `creature_template` SET unit_flags=unit_flags | 768 WHERE entry=48381;
UPDATE `creature_template` SET unit_flags=unit_flags | 768 WHERE entry=48384;
UPDATE `creature_template` SET unit_flags=unit_flags | 768 WHERE entry=48390;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=15.0,Mana_mod=1.0 WHERE entry=46944;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=16.0,Mana_mod=1.0 WHERE entry=46945;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=16.0,Mana_mod=1.0 WHERE entry=46946;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=16.0,Mana_mod=1.0 WHERE entry=46947;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=30.0,Mana_mod=1.0 WHERE entry=46948;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=40.0,Mana_mod=10.0 WHERE entry=46949;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_champion',unit_flags=0,npcflag=0,faction_A=14,faction_H=14,Health_mod=30.0,Mana_mod=1.0 WHERE entry=47517;
UPDATE `creature_template` SET VehicleId=1269 WHERE entry=46945;
UPDATE `creature_template` SET VehicleId=1269 WHERE entry=46946;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_crucible_gloomwing',unit_flags=0,npcflag=0,InhabitType=7,faction_A=14,faction_H=14 WHERE entry=47476;
UPDATE `creature_template` SET AIName='',ScriptName='',unit_flags=33555202,npcflag=0,faction_A=14,faction_H=14,InhabitType=1 WHERE entry=48591;
UPDATE `creature_template` SET AIName='',ScriptName='',unit_flags=33555202,npcflag=0,faction_A=14,faction_H=14,InhabitType=1 WHERE entry=48549;
UPDATE `creature_template` SET AIName='CombatAI',ScriptName='',unit_flags=0,faction_A=14,faction_H=14 WHERE entry=47525;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(46935,0,0,'The grand Crucible of Carnage awaits, $n. Remember, once a battle starts you have to stay in the arena. WIN OR DIE!',12,0,100.0,1,0,0,'Gurgthock to Player'),
(46935,1,0,'Here we are once again, ladies and gentlemen. The epic struggle between life and death in the Crucible of Carnage! For this round we have $n versus... a really fat ogre? Wait, seriously?! That''s all we could come up with on short notice? What am I paying you for? ',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,2,0,'Whatever, let the fight begin!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,3,0,'W-W-W-WINNER! We have a winner! Good job and stuff!',14,0,100.0,15,0,0,'Gurgthock to Player'),
(46935,4,0,'The battle is about to begin! $n vs. the vicious Dragonmaw, Torg Drakeflayer! I THINK he''s vicious anyway - hard to tell. I just let him because they let us take over their old arena here. Here''s hoping for some blood!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,5,0,'OOOOOOOH! Check that mess out! Amazing win! Way to stick it through him!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,6,0,'I''ve got a LITTLE somethin'' special for ya this time, folks! You aren''t half the man of this half-man! $N vs. the vicious Wildhammer... SULLY KNEECAPPER!!!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,7,0,'This match is sure to be SHORT! Okay, okay, I''m done. Let the bloodbath begin!',12,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,8,0,'Bah, couldn''t you have dragged it out a bit! People don''t pay me when you make it look that easy! Add some theatrics to it, will ya?!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,9,0,'Imagine my surprise when I was approached by the genius forsaken, Calder Gray, and propsitioned with a combatant made of all the best features of our previous champions... LITERALLY! Who could refuse a chance to challenge CALDER''S CREATION?!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,10,0,'You know what they say... if you can''t beat ''em, join ''em! And in this case, you won''t have the choice! Cruicible of Carnage, I adore you so.',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,11,0,'Bah, couldn''t you have dragged it out a bit! People don''t pay me when you make it look that easy! Add some theatrics to it, will ya?!',14,0,100.0,22,0,0,'Gurgthock to Calder Gray'),
(46935,12,0,'They went down like a sack of orc skulls!',14,0,100.0,22,0,0,'Gurgthock to Player'),
(46935,13,0,'OOOF! That one''s gonna require the "scraper."',14,0,100.0,0,0,0,''),
(46935,14,0,'Hailing from the semi-distant wreck of a landscape that was once Gilneas, our champion arises! Keep your pants up $n, you don''t want to show this guy a full moon!',14,0,100.0,22,0,0,''),
(46935,15,0,'There''s no denying it - they really put that dog down! So much for our former champion!',14,0,100.0,22,0,0,''),
(46935,16,0,'It looks like we have one more challenger yet to face though, so let''s get those wagers in!',14,0,100.0,22,0,0,''),
(46935,17,0,'The Twilight''s Hammer: happy to serve local nefarious schemes anytime, anywhere. And today is no exception! Our final combatant hails from the not so distant Bastion of Twilight! Or is it the Twilight Bastion... bah, who cares!',14,0,100.0,22,0,0,''),
(46935,18,0,'You all love to hate him, and he''s glad to shower his hate right back down on ya. LETS... GET... BLOODY!!!',14,0,100.0,22,0,0,''),
(46935,19,0,'I DON''T BELIEVE IT! WE HAVE A NEW CHAMPION OF CARNAGE!!! Our big, bad beefy challenger has been defeated by a ragtag crew of nobodies! Incredible finish!',14,0,100.0,5,0,0,''),
(46945,0,0,'All of the highlands belong to the Dragonmaw, even this pit!',14,0,100.0,22,0,0,'Torg Drakeflayer'),
(46945,1,0,'Pitiful meat bags! Feel the full force of the Dragonmaw!',14,0,100.0,0,0,0,'Torg Drakeflayer'),
(46946,0,0,'My little sister could best the lot of ya. This ain''t no arena. This is a nursery!',14,0,100.0,22,0,0,'Sully Kneecapper to Player'),
(46946,1,0,'Perhaps ye filthy animals would like another taste o the dirt!',14,0,100.0,0,0,0,'Sully Kneecapper'),
(46947,0,0,'Calder said that if I kill you, I get to have your parts!',14,0,100.0,22,0,0,'Cadaver Collage to Player'),
(46947,1,0,'Eww! Get away from me, you nasty thing!',14,0,100.0,1,0,0,'Cadaver Collage to Player'),
(46947,2,0,'As you wish, Daddy!',14,0,100.0,1,0,0,'Cadaver Collage to Calder Gray'),
(46947,3,0,'Oh! Too full... oh no... ',14,0,100.0,1,0,0,'Cadaver Collage to Calder Gray'),
(46948,0,0,'Why hello chaps, I have a not so surprising surprise for you this eve.',14,0,100.0,22,0,0,'Lord Geoffery Tulvan to Carriage Harness'),
(46948,1,0,'I dare say I''ve had enough of this. Time to bring out... THE BEAST WITHIN!',14,0,100.0,22,0,0,'Lord Geoffery Tulvan'),
(46948,2,0,'Enough toying around! It''s time to get my hands dirty!',14,0,100.0,22,0,0,'Lord Geoffery Wildwolf'),
(46949,0,0,'This land shall be purged in the Twilight''s Flame! ',14,0,100.0,22,0,0,'Emberscar the Devourer to Player'),
(46949,1,0,'Burn in the liquid heat of the Firelands!',14,0,100.0,0,0,0,'Emberscar the Devourer'),
(46949,2,0,'Even the skies burn with my fury!',14,0,100.0,0,0,0,''),
(47512,0,0,'Go forth, my beautiful angel! Ah, it is so very sad when one''s children leave the nest, isn''t it?',14,0,100.0,1,0,0,'Calder Gray to Player'),
(47512,1,0,'It''s time for your ultimate attack, my darling!',14,0,100.0,1,0,0,'Calder Gray to Cadaver Collage'),
(47512,2,0,'What... my creation! It didn''t even blot out the sky! I''d better recheck my notes...',14,0,100.0,1,0,0,'Calder Gray to Calder Gray'),
(47512,3,0,'Your bodies are all magnificent! If you''d be willing to take a small whiff of this chloroform, I promise that you will all wake up 10 times stronger and 100 times more... unified in purpose.',14,0,100.0,1,0,0,'Calder Gray to Calder Gray'),
(47512,4,0,'No? Well... my offer stands. Just come by anytime and I''ll be glad to give you the makeover you''ve always dreamed of.',14,0,100.0,1,0,0,'Calder Gray to Calder Gray')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
DELETE FROM `creature_queststarter` WHERE quest IN(27861,27862,27863,27864,27865,27866,27867,27868);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46935,27863),
(46935,27864),
(46935,27865),
(46935,27866),
(46935,27867),
(46935,27868)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27861,27862,27863,27864,27865,27866,27867,27868);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46936,27863),
(46936,27864),
(46936,27865),
(46936,27866),
(46936,27867),
(46936,27868)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET SpecialFlags=SpecialFlags | 2,PrevQuestId=0,NextQuestId=0,ExclusiveGroup=27861,Details='I''ll tell you what, buddy, this place is a far cry from the rolling plains of Nagrand or the bloodbowl in Zul''Drak, but hey, I go where the gold''s at! So welcome to Twi-Hi, pal.$B$BYou''re new to this pit, so let me set you straight. I''m the fight promoter and this feisty troll next to me is Wodin, my bodyguard. You''re the entertainment. When you wanna fight, let me know and I''ll set up the match.$B$BIf you''re ready and got a group of friends with you, we can start! What do you say?',Objectives='Get in the arena at the Crucible of Carnage and defeat Hurp''derp!',OfferRewardText='Not bad, friend. You might make some gold out here - if you manage to stay alive. ' WHERE Id=27863;
UPDATE `quest_template` SET SpecialFlags=SpecialFlags | 2,PrevQuestId=0,NextQuestId=0,ExclusiveGroup=0,Details='You''re going to love this one! The Dragonmaw heard you were entering the arena and they''re determined to make sure you don''t leave it.$B$BTime for some good ol'' $r on orc action! Let me know when you''re ready to do this!',Objectives='Get in the arena at the Crucible of Carnage and defeat Torg Drakeflayer!',OfferRewardText='No love in your heart for orcs I see. You really made a mess of that guy. ' WHERE Id=27864;
UPDATE `quest_template` SET SpecialFlags=SpecialFlags | 2,PrevQuestId=0,NextQuestId=0,ExclusiveGroup=0,Details='You''re going to love this one! The Wildhammer heard you were entering the arena and they''re determined to make sure you don''t leave it.$B$BTime for some good ol'' $r on dwarf action! Let me know when you''re ready to do this!',Objectives='Get in the arena at the Crucible of Carnage and defeat Sully Kneecapper!',OfferRewardText='No love in your heart for dwarves I see. You really made a mess of that guy. ' WHERE Id=27865;
UPDATE `quest_template` SET SpecialFlags=SpecialFlags | 2,PrevQuestId=0,NextQuestId=0,ExclusiveGroup=0,Details='Grim and gory, this next match is sure to have the crowd groanin'' one way or another. Calder Gray has been gathering the bodyparts of defeated challengers and building the perfect champion.$B$BThis thing is the ultimate cobbled collaboration of corpsified combatants. A magnificent mashup of mangled monstrosities. Are you ready to get messy?! Cause I am! Let me know when you''re ready so we can get this thing started!',Objectives='Get in the arena at the Crucible of Carnage and defeat the Cadaver Collage!',OfferRewardText='Wow! When I saw that... thing stumble into the arena, I thought you didn''t stand a chance. But you proved me wrong. You tore it apart! Grizzly business. ' WHERE Id=27866;
UPDATE `quest_template` SET SpecialFlags=SpecialFlags | 2,PrevQuestId=0,NextQuestId=0,ExclusiveGroup=0,Details='You''re going to have your hands full with this one, pal. We''ve got a seasoned gentleman warrior here! He hails from Gilneas, and he''s out to prove that he''s the best warrior this side of Azeroth.$B$BYou better pull up those boots and zip up those pants, because it''s going to get downright feral up in here. Give me the word when you''re down for some punishment.',Objectives='Get in the arena at the Crucible of Carnage and defeat Lord Geoffery Tulvan!',OfferRewardText='You really pulled that one out. I thought you were done for sure when he wolfed and started tearing up the arena. I guess I should know by now that you don''t go down easy. ' WHERE Id=27867;
UPDATE `quest_template` SET SpecialFlags=SpecialFlags | 2,PrevQuestId=0,NextQuestId=0,ExclusiveGroup=0,Details='We''ve got someone you''ll really love to hate this time around. I wasn''t sure at first if I should let him into the pit, but a fight''s a fight! And who am I to turn down some guaranteed cash?!$B$BThis guy hails from the Twilight Citadel itself, and comes toting a toasty punch. Better move fast and watch your back! Just give me the word when you''re ready for some action.',Objectives='Get in the arena at the Crucible of Carnage and defeat Emberscar the Devourer!',OfferRewardText='Looks like this title is yours! You really pulled that one out of the fire. Congratulations. I hope the coin serves you well. ' WHERE Id=27868;
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27861,27862,27863,27864,27865,27866,27867,27868);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27863,0,0,8,0,27861,0,0,1,0,'','Crucible round progression'),
(19,0,27863,0,0,8,0,27862,0,0,1,0,'','Crucible round progression'),
(19,0,27863,0,0,8,0,27863,0,0,1,0,'','Crucible round progression'),
(20,0,27863,0,0,8,0,27861,0,0,1,0,'','Crucible round progression'),
(20,0,27863,0,0,8,0,27862,0,0,1,0,'','Crucible round progression'),
(20,0,27863,0,0,8,0,27863,0,0,1,0,'','Crucible round progression'),
(19,0,27864,0,0,8,0,27861,0,0,0,0,'','Crucible round progression'),
(19,0,27864,0,0,6,0,469,0,0,0,0,'','Crucible round progression'),
(19,0,27864,0,1,8,0,27862,0,0,0,0,'','Crucible round progression'),
(19,0,27864,0,1,6,0,469,0,0,0,0,'','Crucible round progression'),
(19,0,27864,0,2,8,0,27863,0,0,0,0,'','Crucible round progression'),
(19,0,27864,0,2,6,0,469,0,0,0,0,'','Crucible round progression'),
(20,0,27864,0,0,8,0,27861,0,0,0,0,'','Crucible round progression'),
(20,0,27864,0,0,6,0,469,0,0,0,0,'','Crucible round progression'),
(20,0,27864,0,1,8,0,27862,0,0,0,0,'','Crucible round progression'),
(20,0,27864,0,1,6,0,469,0,0,0,0,'','Crucible round progression'),
(20,0,27864,0,2,8,0,27863,0,0,0,0,'','Crucible round progression'),
(20,0,27864,0,2,6,0,469,0,0,0,0,'','Crucible round progression'),
(19,0,27865,0,0,8,0,27861,0,0,0,0,'','Crucible round progression'),
(19,0,27865,0,0,6,0,67,0,0,0,0,'','Crucible round progression'),
(19,0,27865,0,1,8,0,27862,0,0,0,0,'','Crucible round progression'),
(19,0,27865,0,1,6,0,67,0,0,0,0,'','Crucible round progression'),
(19,0,27865,0,2,8,0,27863,0,0,0,0,'','Crucible round progression'),
(19,0,27865,0,2,6,0,67,0,0,0,0,'','Crucible round progression'),
(20,0,27865,0,0,8,0,27861,0,0,0,0,'','Crucible round progression'),
(20,0,27865,0,0,6,0,67,0,0,0,0,'','Crucible round progression'),
(20,0,27865,0,1,8,0,27862,0,0,0,0,'','Crucible round progression'),
(20,0,27865,0,1,6,0,67,0,0,0,0,'','Crucible round progression'),
(20,0,27865,0,2,8,0,27863,0,0,0,0,'','Crucible round progression'),
(20,0,27865,0,2,6,0,67,0,0,0,0,'','Crucible round progression'),
(19,0,27866,0,0,8,0,27864,0,0,0,0,'','Crucible round progression'),
(19,0,27866,0,1,8,0,27865,0,0,0,0,'','Crucible round progression'),
(20,0,27866,0,0,8,0,27864,0,0,0,0,'','Crucible round progression'),
(20,0,27866,0,1,8,0,27865,0,0,0,0,'','Crucible round progression'),
(19,0,27867,0,0,8,0,27866,0,0,0,0,'','Crucible round progression'),
(20,0,27867,0,0,8,0,27866,0,0,0,0,'','Crucible round progression'),
(19,0,27868,0,0,8,0,27867,0,0,0,0,'','Crucible round progression'),
(20,0,27868,0,0,8,0,27867,0,0,0,0,'','Crucible round progression')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
