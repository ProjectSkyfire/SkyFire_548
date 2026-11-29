-- Restore the Black Breach eye and both faction vision quest handoffs.
-- Preserve existing Thundermar attack stages, event pools, rare pools, and locales.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1131000,46323,0,1,0,0,34613,0,-3657.01001,-5246.77002,42.221199,2.9147,300,0,0),
(1131001,47274,0,1,295,0,35507,0,-3659.48999,-5246.580078,41.9398,0.0,300,0,0),
(1131002,47261,0,1,0,0,0,0,-3333.800049,-5491.069824,51.468601,0.146283,600,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1131000,0,0,65536,1,0,NULL),
(1131001,0,0,65536,1,0,''),
(1131002,0,0,0,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(1131000,206569,0,1,0,0,-3333.659912,-5491.069824,49.455399,0.0,0.0,0.0,0.0,1.0,300,255,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);
DELETE FROM `creature_queststarter` WHERE quest IN(27947,27951,27954,27955,28241,28242,28243,28244);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46323,27947),
(46323,27955),
(48010,28241),
(48010,28244)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(27947,27951,27954,27955,28241,28242,28243,28244);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46323,27954),
(46323,27955),
(48010,28243),
(48010,28244)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `gameobject_queststarter` WHERE quest IN(27947,27951,27954,27955,28241,28242,28243,28244);
INSERT INTO `gameobject_queststarter` (`id`,`quest`) VALUES
(206569,27951),
(206569,27954),
(206569,28242),
(206569,28243)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `gameobject_questender` WHERE quest IN(27947,27951,27954,27955,28241,28242,28243,28244);
INSERT INTO `gameobject_questender` (`id`,`quest`) VALUES
(206569,27947),
(206569,27951),
(206569,28241),
(206569,28242)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,Details='Cho''gall keeps track of his minions through powerful magical orbs: "The Eyes of Twilight."$B$BIn Mount Hyjal, the Guardians of Hyjal managed to find and manipulate one to their own ends. We must do the same. I want one of those orbs, and I want to use it to peer into the very heart of Cho''gall''s lair.$B$BSearch the Black Breach, across the river to the northeast, and find an Eye of Twilight. Do whatever you need to bring it back to me!  ',Objectives='Locate an Eye of Twilight within the Black Breach.',OfferRewardText='<The Eye sits before you, humming ominously with dark energies.>$B$B<Without warning, the orb rotates, as if to look at you. You sense a malevolent presence, as though the orb is alive.>' WHERE Id=27947;
UPDATE `quest_template` SET PrevQuestId=27947,NextQuestId=0,Details='<The eye speaks to you, its ''voice'' reverberating as if coming from everywhere at once.>$B$BYou seek my sight, $r? My powers come at a price. These disciples of the twilight have been honoring me with the blood of Wildhammer dwarves from the nearby ruins, but still I thirst. Perhaps you can do better.$B$BSlay my old masters, and my vision is yours. Honor me with the slaughter of the Shaman of the Black. Blood is blood, after all.',Objectives='Slay 10 Shaman of the Black.',OfferRewardText=' Ah, the succulent thrill of life extinguished. Do you feel it, $c? Do you relish it as I do? No, I see not. You fight to protect the lives of others. Pity. ' WHERE Id=27951;
UPDATE `quest_template` SET PrevQuestId=27951,NextQuestId=0,Details='Very well then, $r. You have purchased my services in blood. Take me back to Garona Halforcen.$B$BOh yes, I already know where you''re taking me. Garona''s relentless quest for vengeance is no secret. It will be a delight to watch it unfold.',Objectives='Take the Eye of Twilight to Garona Halforcen at Bloodgulch in Twilight Highlands.',OfferRewardText='You found one? I''ve been searching everywhere. Give it here! Some of these eyes are won over with riddles or verse. Others require magic. What did this one demand? Ah, it''s no matter. What matters is that it''s ours. ' WHERE Id=27954;
UPDATE `quest_template` SET PrevQuestId=27954,NextQuestId=0,Details='This terrible thing makes my hair stand on end. Cho''gall uses these to control his minions - now it''s time to use it against him.$B$BLet me see... hmm, it''s all cloudy. All I can see is you. Why is it showing me you?$B$B<Garona sets the eye out in front of her.>$B$BLook into the eye and tell me what you see. Peer into Cho''gall''s lair! What is he doing? Is he heavily guarded? Tell me!',Objectives='Peer into the Eye of Twilight for Garona.',OfferRewardText='You''ve gone pale, $c. What did the Eye show you? You saw Cho''gall? Wait - Cho''gall saw you? He''s watching us? He''s watching us right now!? Damn this stupid dark magic! I''m going to have to infiltrate Cho''gall''s stronghold myself. ' WHERE Id=27955;
UPDATE `quest_template` SET PrevQuestId=0,NextQuestId=0,Details='Cho''gall keeps track of his minions through these funny magical balls: "The Eyes of Twilight."$B$BIf I could get me hands on one of those, I bet we could use it to look in on Cho''gall and see what his creeps are up to. Get me one!$B$BSearch the Black Breach, east of here and just north of the river. Find me an Eye of Twilight, and do whatever you gotta do to bring it back here.',Objectives='Locate an Eye of Twilight within the Black Breach.',OfferRewardText='<The Eye sits before you, humming ominously with dark energies.>$B$B<Without warning, the orb rotates, as if to look at you. You sense a malevolent presence, as though the orb is alive.>' WHERE Id=28241;
UPDATE `quest_template` SET PrevQuestId=28241,NextQuestId=0,Details='<The eye speaks to you, its ''voice'' reverberating as if coming from everywhere at once.>$B$BYou seek my sight, $r? My powers come at a price. These disciples of the twilight have been honoring me with the blood of Wildhammer dwarves from the nearby ruins, but still I thirst. Perhaps you can do better.$B$BSlay my old masters, and my vision is yours. Honor me with the slaughter of the Shaman of the Black. Blood is blood, after all.',Objectives='Slay 10 Shaman of the Black.',OfferRewardText=' Ah, the succulent thrill of life extinguished. Do you feel it, $c? Do you relish it as I do? No, I see not. You fight to protect the lives of others. Pity. ' WHERE Id=28242;
UPDATE `quest_template` SET PrevQuestId=28242,NextQuestId=0,Details='Very well then, $r. You have purchased my services in blood. Take me back to the "Low Shaman" of Thundermar.$B$BOh yes, I already know where you''re taking me. Blundy''s meager, ale-soaked abilities are trivial. But you - you fascinate me, $r. With my sight and your abilities, imagine the havoc we could unleash into this pathetic world together...',Objectives='Take the Eye of Twilight to Low Shaman Blundy at Thundermar in Twilight Highlands.',OfferRewardText='You found one? A gen-u-ine Eye of Twilight? Lemme see. Oh Gods. It''s lookin'' at me. It''s lookin'' right back! I need a drink. Can you face that thing toward the wall or somethin''? ' WHERE Id=28243;
UPDATE `quest_template` SET PrevQuestId=28243,NextQuestId=0,Details='I''ll be honest, $n. That thing gives me the willy-willies. But seein'' as you went to all the trouble of bringin'' it here, I s''pose we ought to put it to use.$B$BYou first.$B$BPeer into the eye and ask it to show you inside Cho''gall''s Bastion of Twilight. We''ll find out what that fat two-headed bugger is up to, and use it against him. ',Objectives='Peer into the Eye of Twilight for Low Shaman Blundy.',OfferRewardText='What did you see, $n? Cho''gall? Wait - he saw YOU!? Oh aye, that wee sneaky eye! It looks both ways. That cheeky looker! Where''s me hammer!? ' WHERE Id=28244;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=46323;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(5138,169,'Normal world'),
(5138,295,'The Horde Eye of Twilight')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(27947,27951,27954,27955,28241,28242,28243,28244)) OR (SourceTypeOrReferenceId=26 AND SourceGroup=295 AND SourceEntry=5138);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27947,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27947,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,27951,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,27951,0,0,8,0,27947,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27951,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27951,0,0,8,0,27947,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,27954,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,27954,0,0,8,0,27951,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27954,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27954,0,0,8,0,27951,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,27955,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,27955,0,0,8,0,27954,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27955,0,0,6,0,67,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,27955,0,0,8,0,27954,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28241,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28241,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28242,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28242,0,0,8,0,28241,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28242,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28242,0,0,8,0,28241,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28243,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28243,0,0,8,0,28242,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28243,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28243,0,0,8,0,28242,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28244,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(19,0,28244,0,0,8,0,28243,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28244,0,0,6,0,469,0,0,0,0,'','Eye of Twilight quest stage'),
(20,0,28244,0,0,8,0,28243,0,0,0,0,'','Eye of Twilight quest stage'),
(26,295,5138,0,0,9,0,27955,0,0,0,0,'','Eye of Twilight quest stage')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
