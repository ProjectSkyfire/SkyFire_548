-- Restore the Twilight Gate squad drops, artillery and staged assault for both factions.
-- Preserve event ownership, rare pools, and locale records.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1133000,45862,0,1,0,0,17612,0,-4739.950195,-4621.120117,276.553986,0.0,60,0,0),
(1133001,45862,0,1,0,0,17612,0,-4776.27002,-4651.959961,240.901993,0.0,60,0,0),
(1133002,45862,0,1,0,0,17612,0,-4737.009766,-4652.560059,245.526001,0.0,60,0,0),
(1133003,45658,0,1,0,0,33263,0,-4805.189941,-4823.569824,196.507996,0.837758,300,0,0),
(1133004,45862,0,1,0,0,17612,0,-4736.649902,-4592.529785,239.968002,0.0,60,0,0),
(1133005,45665,0,1,0,0,34602,0,-4804.620117,-4826.129883,196.257996,0.872665,300,0,0),
(1133006,45947,0,1,0,0,34784,0,-4828.919922,-4848.649902,199.158005,1.88496,300,0,0),
(1133007,45864,0,1,0,0,17612,0,-4411.609863,-4600.200195,210.287003,0.0,60,0,0),
(1133008,45865,0,1,0,0,17612,0,-4323.220215,-4483.089844,244.733002,0.0,60,0,0),
(1133009,45865,0,1,0,0,17612,0,-4323.819824,-4513.97998,248.337006,0.0,60,0,0),
(1133010,45865,0,1,0,0,17612,0,-4339.290039,-4505.069824,241.078995,0.0,60,0,0),
(1133011,45863,0,1,0,0,17612,0,-4591.049805,-4528.240234,226.117004,0.0,60,0,0),
(1133012,45862,0,1,0,0,17612,0,-4709.069824,-4625.75,252.360992,0.0,60,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1133000,0,0,0,1,0,NULL),
(1133001,0,0,0,1,0,NULL),
(1133002,0,0,0,1,0,NULL),
(1133003,0,14573,65536,0,0,NULL),
(1133004,0,0,0,1,0,NULL),
(1133005,0,10720,65536,0,0,NULL),
(1133006,0,0,0,1,0,NULL),
(1133007,0,0,0,1,0,NULL),
(1133008,0,0,0,1,0,NULL),
(1133009,0,0,0,1,0,NULL),
(1133010,0,0,0,1,0,NULL),
(1133011,0,0,0,1,0,NULL),
(1133012,0,0,0,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(1133000,205590,0,1,0,0,-4482.830078,-4443.799805,253.916,-0.610866,0.0,0.0,-0.300706,0.953717,300,255,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);
UPDATE `creature_template` SET npcflag=npcflag | 1,AIName='',ScriptName='npc_twilight_assault_dispatcher' WHERE entry=45904;
UPDATE `creature_template` SET npcflag=npcflag | 1,AIName='',ScriptName='npc_twilight_assault_dispatcher' WHERE entry=45947;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45658;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=45665;
UPDATE `creature_template` SET unit_flags=33555200,npcflag=0,faction_A=35,faction_H=35 WHERE entry=45862;
UPDATE `creature_template` SET unit_flags=33555200,npcflag=0,faction_A=35,faction_H=35 WHERE entry=45863;
UPDATE `creature_template` SET unit_flags=33555200,npcflag=0,faction_A=35,faction_H=35 WHERE entry=45864;
UPDATE `creature_template` SET unit_flags=33555200,npcflag=0,faction_A=35,faction_H=35 WHERE entry=45865;
UPDATE `creature_template` SET VehicleId=1155,InhabitType=7,npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_assault_flight' WHERE entry=45881;
UPDATE `creature_template` SET VehicleId=1155,InhabitType=7,npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_assault_flight' WHERE entry=45942;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_assault_passenger' WHERE entry=45773;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_assault_passenger' WHERE entry=45943;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_assault_passenger' WHERE entry=45900;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_assault_passenger' WHERE entry=45944;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_assault_passenger' WHERE entry=45877;
UPDATE `creature_template` SET unit_flags=33555200,npcflag=0,faction_A=35,faction_H=35 WHERE entry=45877;
INSERT INTO `vehicle_template_accessory` (`entry`,`accessory_entry`,`seat_id`,`minion`,`description`,`summontype`,`summontimer`) VALUES
(45881,45773,0,1,'Wildhammer pilot',8,0),
(45881,45900,1,1,'SI:7 passenger',8,0),
(45942,45943,0,1,'Crushblow pilot',8,0),
(45942,45944,1,1,'Kor''kron passenger',8,0)
ON DUPLICATE KEY UPDATE `accessory_entry`=VALUES(`accessory_entry`),`seat_id`=VALUES(`seat_id`),`minion`=VALUES(`minion`),`description`=VALUES(`description`),`summontype`=VALUES(`summontype`),`summontimer`=VALUES(`summontimer`);
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(45881,46598,1,0),
(45942,46598,1,0)
ON DUPLICATE KEY UPDATE `spell_id`=VALUES(`spell_id`),`cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
UPDATE `creature_template` SET npcflag=0,unit_flags=768,AIName='',ScriptName='npc_twilight_assault_mountain' WHERE entry=45986;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(45986,0,0,'WHAT WAS THAT?!',14,0,100.0,33,0,10082,'Skullcrusher leaves the gate'),
(45986,1,0,'THERE''S NOTHING HERE EXCEPT FOR THIS FOG!',14,0,100.0,15,0,10081,'Skullcrusher leaves the gate'),
(45986,2,0,'KEEP FIGHTING! I''M GOING UP TOP TO SPEAK WITH CHO''GALL!',14,0,100.0,33,0,0,'Skullcrusher leaves the gate')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
UPDATE `gameobject_template` SET AIName='',ScriptName='go_twilight_assault_explosives' WHERE entry=205590;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(85478,'spell_twilight_assault_artillery'),
(85481,'spell_twilight_assault_artillery'),
(85720,'spell_twilight_assault_signal')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
UPDATE `quest_template` SET PrevQuestId=28248,NextQuestId=0,Details='Mathias Shaw and the SI:7 are here to assist us with operations up top in the Twilight Citadel. I need you to escort them there.$B$BThe Wildhammer are being kind enough to give us a lift in. The agents have some things that they need to do down in the Twilight Gate area first, though.$B$BSpeak with Angus Stillmountain and get yourself a squad to drop off. You''ll fly them in. A big blue X marks the spot.',Objectives='Get a Wildhammer Hellions squad from Angus Stillmountain and then escort them to the drop off point in the Twilight Gate.',OfferRewardText='That must have been deadly. While I don''t approve of their methods, no one can question the effectiveness of Master Mathias Shaw and his SI:7. Not to mention that you''re here. Our victory is all but assured. ' WHERE Id=27490;
UPDATE `quest_template` SET PrevQuestId=28249,NextQuestId=0,Details='Garona and a detachment of the Kor''kron are here to assist us with operations up top in the Twilight Citadel. I need you to escort them there.$B$BI''ve called upon a local tribe of trolls to give us a lift in with their wind riders. The assassins have some things that they need to do down in the Twilight Gate area first, though.$B$BSpeak with the troll chief, Jon-Jon Jellyneck and get yourself a detachment of Kor''kron to drop off. You''ll fly them in. A big red X marks the spot.',Objectives='Get a Crushblow Wind Rider squad from Jon-Jon Jellyneck and then escort them to the drop off point in the Twilight Gate.',OfferRewardText='That must have been exciting. Despite any losses that the Kor''kron may have incurred along the way, no one will be able to doubt their effectiveness, nor that of Garona. And with you in the mix, it''s only a matter of time before victory is ours. ' WHERE Id=27491;
UPDATE `quest_template` SET PrevQuestId=28248,NextQuestId=0,Details='As with any offensive, you first need to soften them up. We''ve been having a heck of a time getting in there. But someone like you... well, let''s just say I have no doubt in my mind that you can get into the Twilight Gate to the southwest and teach the Bloodeye Clan ogres and ettins a thing or two!',Objectives='Slay 10 ogres or ettins at the Twilight Gate.',OfferRewardText='That''s the spirit, lad! Today''s already shaping up to be a good one. ' WHERE Id=27492;
UPDATE `quest_template` SET PrevQuestId=28249,NextQuestId=0,Details='I want you to get in there past those boulders to the northwest at the Twilight Gate. Kill every Bloodeye Clan ogre and ettin in sight. Think you can handle that for me, $n?',Objectives='Slay 10 Bloodeye Clan ogres or ettins at the Twilight Gate.',OfferRewardText='And here I thought that today couldn''t get any better. I enjoy being wrong, occasionally. ' WHERE Id=27493;
UPDATE `quest_template` SET PrevQuestId=28248,NextQuestId=0,Details='I prefer a stand up honorable fight. These monsters deserve nothing better than to be destroyed by the weapons in our hands. However, this particular situation calls for the use of more powerful measures.$B$BTake this flare and mark each of the four buildings within the Twilight Gate to the southwest. Our cannons will handle the rest.',Objectives='Use the Artillery Flare to target the Northern, Northeastern, Southwestern, and Southern buildings at the Twilight Gate.',OfferRewardText='Thanks to you, our cannoneers hit their marks. Tell me about the situation within the Twilight Gate. ' WHERE Id=27496;
UPDATE `quest_template` SET PrevQuestId=28249,NextQuestId=0,Details='A pity that we''re no longer allowed to drop the Plague on our enemies. It would prove quite effective in this situation. Oh well, at least we have war machines to destroy their precious gates.$B$BI want you to take this flare. Use it to mark each of the four buildings within the Twilight Gate to the northwest. The war machines will handle the rest.',Objectives='Use the Artillery Flare to target the Northern, Northeastern, Southwestern, and Southern buildings at the Twilight Gate.',OfferRewardText='I must say that I rather enjoyed the sight of their buildings being hit. ' WHERE Id=27497;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=27498,Details='If the Twilight Gate is to fall, we need to get Skullcrusher the Mountain out of there!$B$BBefore they left, I saw to it that your SI:7 agents took some explosives hidden in a Twilight''s Hammer crate. By now, they will have planted them on the steps leading up to the upper portion of the Citadel.$B$BI want you to set the explosives off and then signal us when that monster''s out of the way.$B$BThat''s when we''ll attack and finish off the ogre compound!',Objectives='Detonate the Hidden Explosives to lure Skullcrusher the Mountain away from the Twilight Gate.',OfferRewardText='Skullcrusher has moved away from the gate. Signal the attack from atop one of the gate towers.' WHERE Id=27494;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=27499,Details='If the Twilight Gate is to fall, we must get Skullcrusher the Mountain out of there!$B$BBefore they left, I saw to it that your Kor''kron assassins took some explosives hidden in a Twilight''s Hammer crate. By now, they will have planted them on the steps leading up to the upper portion of the Citadel.$B$BI want you to set the explosives off and then signal us when that monster''s out of the way.$B$BThat''s when we''ll attack and finish off the ogre compound!',Objectives='Detonate the Hidden Explosives to lure Skullcrusher the Mountain away from the Twilight Gate.',OfferRewardText='Skullcrusher has moved away from the gate. Signal the attack from atop one of the gate towers.' WHERE Id=27495;
UPDATE `quest_template` SET PrevQuestId=27494,NextQuestId=27500,Details='Now that you''ve lured Skullcrusher the Mountain away from the Twilight Gate, it''s time to signal your forces at Victor''s Point to attack!',Objectives='Use the Attack Signal from atop one of the towers at the Twilight Gate.',OfferRewardText='The attack has begun. There is still one loose end to tie up: Za''brox and Beeble''phod.' WHERE Id=27498;
UPDATE `quest_template` SET PrevQuestId=27495,NextQuestId=27501,Details='Now that you''ve lured Skullcrusher the Mountain away from the Twilight Gate, it''s time to signal your forces at Crushblow to attack!',Objectives='Use the Attack Signal from atop one of the towers at the Twilight Gate.',OfferRewardText='The attack has begun. There is still one loose end to tie up: Za''brox and Beeble''phod.' WHERE Id=27499;
UPDATE `quest_template` SET PrevQuestId=27498,NextQuestId=0,Details='Now while the attack upon the Twilight Gate is launched, there is one last loose end to tie up: Za''brox and Beeble''phod, the disciples of Cho''gall.$B$BIntelligence has placed them within the Den of the Disciples, a small ogre cave at the southwest corner of the Twilight Gate.$B$BYou''re fairly certain that Cassius and Kurdran will want proof of their deaths.',Objectives='Collect the four heads of Za''brox and Beeble''phod.',OfferRewardText=' That''s quite a gruesome trophy collection you have there. I would have believed you if you had simply said they were dead. Regardless, thank you for having the foresight to take care of them. The Twilight Gate will soon be ours. Time to move up to the Twilight Citadel. ' WHERE Id=27500;
UPDATE `quest_template` SET PrevQuestId=27499,NextQuestId=0,Details='Now while the attack upon the Twilight Gate is launched, there is one last loose end to tie up: Za''brox and Beeble''phod, the disciples of Cho''gall.$B$BIntelligence has placed them within the Den of the Disciples, a small ogre cave at the southwest corner of the Twilight Gate.$B$BYou''re fairly certain that Lady Cozwyn and Zaela will want proof of their deaths.',Objectives='Collect the four heads of Za''brox and Beeble''phod.',OfferRewardText=' That''s quite a gruesome trophy collection you have there. I would have believed you if you had simply said they were dead, though I do appreciate the extra effort. Thank you for having the foresight to take care of them. The Twilight Gate will soon be ours. Time to move up to the Twilight Citadel. ' WHERE Id=27501;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=27636,Details='Now that the attack is underway, it''s time to deal with the Twilight Citadel. If you don''t mind, I''d like for you to escort the SI:7 forces to Master Mathias Shaw.$B$BHe''s hiding somewhere up top. The SI:7 squad commander can tell you where.$B$BThank you, $n. We look forward to joining you in the assault upon the Citadel!',Objectives='Speak with the SI:7 Squad Commander and then escort the SI:7 squad.',OfferRewardText='The squad has been lost. You must find its commander at the Twilight Citadel.' WHERE Id=27502;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=27638,Details='Now that the attack is underway, it''s time to deal with the Twilight Citadel. If you don''t mind, I''d like for you to escort the Kor''kron forces up to Garona.$B$BShe''s hiding somewhere up top. The Kor''kron squad commander can tell you where.$B$BThank you, $n. We look forward to joining you in the assault upon the Citadel!',Objectives='Speak with the Kor''kron Squad Commander and then escort the Kor''kron squad.',OfferRewardText='The squad has been lost. You must find its commander at the Twilight Citadel.' WHERE Id=27503;
UPDATE `quest_template` SET PrevQuestId=27502,NextQuestId=0,Details='The SI:7 are all dead. Time to find Master Mathias Shaw.$B$BGood thing the squad commander told you where he would be.',Objectives='Find Master Mathias Shaw at the Twilight Citadel in the Twilight Highlands.',OfferRewardText='Where are the rest of my people? ' WHERE Id=27636;
UPDATE `quest_template` SET PrevQuestId=27503,NextQuestId=0,Details='The Kor''kron are all dead. Time to find Garona Halforcen.$B$BGood thing the squad commander told you where she would be.',Objectives='Find Garona Halforcen at the Twilight Citadel in the Twilight Highlands.',OfferRewardText='Where are the Kor''kron? ' WHERE Id=27638;
DELETE FROM `creature_queststarter` WHERE quest IN(27490,27491,27492,27493,27496,27497,27494,27495,27498,27499,27500,27501,27502,27503,27636,27638,27608,27609);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(45669,27490),
(45665,27491),
(45668,27492),
(45658,27493),
(45669,27496),
(45665,27497),
(45668,27494),
(45658,27495),
(45669,27500),
(45665,27501),
(45669,27502),
(45665,27503)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27490,27491,27492,27493,27496,27497,27494,27495,27498,27499,27500,27501,27502,27503,27636,27638,27608,27609);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(45669,27490),
(45665,27491),
(45668,27492),
(45658,27493),
(45669,27496),
(45665,27497),
(45669,27500),
(45665,27501),
(45669,27608),
(45665,27609),
(45796,27636),
(45675,27638)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27490,27491,27492,27493,27496,27497,27494,27495,27498,27499,27500,27501,27502,27503,27636,27638);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27490,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27490,0,0,8,0,28248,0,0,0,0,'','Twilight Gate progression'),
(20,0,27490,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27490,0,0,8,0,28248,0,0,0,0,'','Twilight Gate progression'),
(19,0,27491,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27491,0,0,8,0,28249,0,0,0,0,'','Twilight Gate progression'),
(20,0,27491,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27491,0,0,8,0,28249,0,0,0,0,'','Twilight Gate progression'),
(19,0,27492,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27492,0,0,8,0,28248,0,0,0,0,'','Twilight Gate progression'),
(20,0,27492,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27492,0,0,8,0,28248,0,0,0,0,'','Twilight Gate progression'),
(19,0,27493,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27493,0,0,8,0,28249,0,0,0,0,'','Twilight Gate progression'),
(20,0,27493,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27493,0,0,8,0,28249,0,0,0,0,'','Twilight Gate progression'),
(19,0,27496,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27496,0,0,8,0,28248,0,0,0,0,'','Twilight Gate progression'),
(20,0,27496,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27496,0,0,8,0,28248,0,0,0,0,'','Twilight Gate progression'),
(19,0,27497,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27497,0,0,8,0,28249,0,0,0,0,'','Twilight Gate progression'),
(20,0,27497,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27497,0,0,8,0,28249,0,0,0,0,'','Twilight Gate progression'),
(19,0,27494,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27494,0,0,8,0,27490,0,0,0,0,'','Twilight Gate progression'),
(19,0,27494,0,0,8,0,27492,0,0,0,0,'','Twilight Gate progression'),
(19,0,27494,0,0,8,0,27496,0,0,0,0,'','Twilight Gate progression'),
(20,0,27494,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27494,0,0,8,0,27490,0,0,0,0,'','Twilight Gate progression'),
(20,0,27494,0,0,8,0,27492,0,0,0,0,'','Twilight Gate progression'),
(20,0,27494,0,0,8,0,27496,0,0,0,0,'','Twilight Gate progression'),
(19,0,27495,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27495,0,0,8,0,27491,0,0,0,0,'','Twilight Gate progression'),
(19,0,27495,0,0,8,0,27493,0,0,0,0,'','Twilight Gate progression'),
(19,0,27495,0,0,8,0,27497,0,0,0,0,'','Twilight Gate progression'),
(20,0,27495,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27495,0,0,8,0,27491,0,0,0,0,'','Twilight Gate progression'),
(20,0,27495,0,0,8,0,27493,0,0,0,0,'','Twilight Gate progression'),
(20,0,27495,0,0,8,0,27497,0,0,0,0,'','Twilight Gate progression'),
(19,0,27498,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27498,0,0,8,0,27494,0,0,0,0,'','Twilight Gate progression'),
(20,0,27498,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27498,0,0,8,0,27494,0,0,0,0,'','Twilight Gate progression'),
(19,0,27499,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27499,0,0,8,0,27495,0,0,0,0,'','Twilight Gate progression'),
(20,0,27499,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27499,0,0,8,0,27495,0,0,0,0,'','Twilight Gate progression'),
(19,0,27500,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27500,0,0,8,0,27498,0,0,0,0,'','Twilight Gate progression'),
(20,0,27500,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27500,0,0,8,0,27498,0,0,0,0,'','Twilight Gate progression'),
(19,0,27501,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27501,0,0,8,0,27499,0,0,0,0,'','Twilight Gate progression'),
(20,0,27501,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27501,0,0,8,0,27499,0,0,0,0,'','Twilight Gate progression'),
(19,0,27502,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27502,0,0,8,0,27500,0,0,0,0,'','Twilight Gate progression'),
(19,0,27502,0,1,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27502,0,1,8,0,27608,0,0,0,0,'','Twilight Gate progression'),
(20,0,27502,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27502,0,0,8,0,27500,0,0,0,0,'','Twilight Gate progression'),
(20,0,27502,0,1,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27502,0,1,8,0,27608,0,0,0,0,'','Twilight Gate progression'),
(19,0,27503,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27503,0,0,8,0,27501,0,0,0,0,'','Twilight Gate progression'),
(19,0,27503,0,1,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27503,0,1,8,0,27609,0,0,0,0,'','Twilight Gate progression'),
(20,0,27503,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27503,0,0,8,0,27501,0,0,0,0,'','Twilight Gate progression'),
(20,0,27503,0,1,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27503,0,1,8,0,27609,0,0,0,0,'','Twilight Gate progression'),
(19,0,27636,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(19,0,27636,0,0,8,0,27502,0,0,0,0,'','Twilight Gate progression'),
(20,0,27636,0,0,6,0,469,0,0,0,0,'','Twilight Gate faction'),
(20,0,27636,0,0,8,0,27502,0,0,0,0,'','Twilight Gate progression'),
(19,0,27638,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(19,0,27638,0,0,8,0,27503,0,0,0,0,'','Twilight Gate progression'),
(20,0,27638,0,0,6,0,67,0,0,0,0,'','Twilight Gate faction'),
(20,0,27638,0,0,8,0,27503,0,0,0,0,'','Twilight Gate progression')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
