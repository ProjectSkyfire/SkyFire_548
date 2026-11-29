-- Restore the Eye Spy vision for both factions.
-- Dialogue durations follow the individual voice recordings; scenes remain private.
-- Preserve the player location and all locale records.
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=47257;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=47259;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=47260;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=47261;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=47262;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=47380;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=45838;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_actor' WHERE entry=46404;
UPDATE `creature_template` SET npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47257;
UPDATE `creature_template` SET npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47259;
UPDATE `creature_template` SET npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47260;
UPDATE `creature_template` SET npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47261;
UPDATE `creature_template` SET npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47262;
UPDATE `creature_template` SET npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47380;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_scene',VehicleId=0,npcflag=0,unit_flags=33555200,faction_A=35,faction_H=35 WHERE entry=47273;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_eye',npcflag=16777217,unit_flags=768,faction_A=35,faction_H=35 WHERE entry=47274;
UPDATE `creature_template` SET AIName='',ScriptName='npc_eye_spy_eye',npcflag=16777217,unit_flags=768,faction_A=35,faction_H=35 WHERE entry=48116;
DELETE FROM `npc_spellclick_spells` WHERE npc_entry IN(47274,48116) AND spell_id IN(88237,88252);
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(47274,88252,0,0),
(48116,88252,0,0)
ON DUPLICATE KEY UPDATE `spell_id`=VALUES(`spell_id`),`cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(47259,0,0,'The Alliance has made landfall master, and in great numbers upon the shore.',12,0,100,0,7537,21073,'Eye of Twilight vision'),
(47259,1,0,'We have confirmed the Horde presence at Dragonmaw Port, master. They are now in league.',12,0,100,0,8746,21074,'Eye of Twilight vision'),
(47259,2,0,'Our agents have been outed and killed, master.',12,0,100,0,4210,21075,'Eye of Twilight vision'),
(47257,0,0,'This changes nothing. (Nothing nothing changes. Crush them, crush.)',12,0,100,0,5204,22102,'Eye of Twilight vision'),
(47257,1,0,'What of our agents in Stormwind? (Stormwind! The eye, the eye sees into the city heart.) Bring me the eye.',12,0,100,0,8125,22103,'Eye of Twilight vision'),
(47257,2,0,'What of our agents in Orgrimmar? (City engulfed in stone and sand, we see it! The Eye sees into its heart.) Bring me the eye.',12,0,100,0,8674,22104,'Eye of Twilight vision'),
(47257,3,0,'(Blaspheme! Blaspheme disgust hate hate...) No matter. Where one eye closes, another opens. (The Master sees all! The Master knows all!) We will know our enemy''s hearts, for they are weak. The eye. Now.',12,0,100,0,15903,22105,'Eye of Twilight vision'),
(47257,4,0,'The shadow of the Master covers this world... (Darkness, all darkness.) Our enemies fight one another, across the Highland. Fools. (Blood, blood.) WAIT! There is another!',12,0,100,0,13712,22106,'Eye of Twilight vision'),
(47257,5,0,'A mortal dares peer into the eye! (Brave little plaything.) I see you, little one! You want to see what the Eye sees, do you? (Show it! Show it all!)',12,0,100,0,13184,22107,'Eye of Twilight vision'),
(47257,6,0,'Behold the chaos to come. (Madness, madness, bliss!) Do you like what you see mortal?',12,0,100,0,9595,22108,'Eye of Twilight vision'),
(47380,0,0,'(The master sees you! He sees! He sees! He wants! Wants wants...)',12,0,100,0,4340,22109,'Eye of Twilight vision')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`lang0`,`prob0`) VALUES
(22851,'The Weavers are arcanists who specialize in chronomancy; the art of weaving time.
Amongst the Timewalkers, we alone can repair damage to the timeways, open temporal portals, and other such tasks.
These things once came easily to the bronze dragonflight, but alas, no longer.','',0,1.0)
ON DUPLICATE KEY UPDATE `text0_0`=VALUES(`text0_0`),`text0_1`=VALUES(`text0_1`),`lang0`=VALUES(`lang0`),`prob0`=VALUES(`prob0`);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`) VALUES
(15873,22851)
ON DUPLICATE KEY UPDATE `TextID`=VALUES(`TextID`);
