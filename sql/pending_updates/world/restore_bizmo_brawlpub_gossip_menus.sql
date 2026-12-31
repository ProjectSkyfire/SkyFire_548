-- Restore Bizmo's Brawlpub gossip greetings and menu options.
-- Corrective migration: do not change the applied population/services updates.
-- Reference-confirmed short greetings are annotated per NPC.
-- TEMPORARY wording was explicitly requested by the owner where capture/reference text is unavailable.
-- No greeting below is claimed to be sniff-verified; all verification builds remain zero.

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (60000,60001,60002,60003,60004,60005,60006,60007,60008,60009,60010,60011,60012,60013,60014,60015,60016,60017,60018,60019,60020,60021,60022,60023,60024);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (60000,60001,60002,60003,60004,60005,60006,60007,60008,60009,60010,60011,60012,60013,60014,60015,60016,60017,60018,60019,60020,60021,60022,60023,60024);
DELETE FROM `npc_text` WHERE `ID` IN (60000,60001,60002,60003,60004,60005,60006,60007,60008,60009,60010,60011,60012,60013,60014,60015,60016,60017,60018,60019,60020,60021,60022,60023,60024,60025,60026,60027,60028);

-- 68408: https://www.wowhead.com/mop-classic/npc=68408/bizmos-brawlpub-bouncer
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60000,'If you want to join the brawl, just let me know.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60000,60000,0);
-- 68526: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60001,'Take a seat, keep your voice down, and don''t spill anything. What are you having?','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60001,60001,0);
-- 68531: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60002,'An introduction should come before business. Now, what brings you to my table?','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60002,60002,0);
-- 68537: https://www.wowhead.com/ptr/npc=68537/keith-the-party-westin
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60003,'There is not nearly enough dancing in this club!','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60003,60003,0);
-- 68539: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60004,'Bring me the right drink and keep your hands to yourself.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60004,60004,0);
-- 68540: https://warcraft.wiki.gg/wiki/Twix_Gearspark
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60005,'Something about watching people fight to the death really warms my heart!','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60005,60005,0);
-- 68768: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60006,'Every bout leaves me with two numbers. Someone wins, someone loses. The trick is knowing which way those numbers will fall.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60006,60006,0);
-- 68796: https://warcraft.wiki.gg/wiki/Brom_Ironboot
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60007,'... *burp*','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60007,60007,0);
-- 68797: https://warcraft.wiki.gg/wiki/Babby_Ironboot
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60008,'Buy me a drinksh will ya?','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60008,60008,0);
-- 68798: https://warcraft.wiki.gg/wiki/Verah_%22Violet%22_Bustle
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60009,'You''re better off not trusting anything I say. In fact, disregard this.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60009,60009,0);
-- 68799: https://warcraft.wiki.gg/wiki/Sniffy_Pete
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60010,'Do I smell bacon?','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60010,60010,0);
-- 68801: https://warcraft.wiki.gg/wiki/Flora_(Deeprun_Tram)
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60011,'Druids can sometimes be so serious, but I''m a real party animal. Yes, that was a joke. You should laugh. Now.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60011,60011,0);
-- 68803: https://warcraft.wiki.gg/wiki/Willow_Cloudstep
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60012,'This place looks rough and tumble, but everyone around here is a softie on the inside.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60012,60012,0);
-- 70720: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60013,'There''s a good fight down there and a better drink up here. Try not to spill either.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60013,60013,0);
-- 70721: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60014,'Keep your eyes on the ring. The interesting bit always happens just when you look away.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60014,60014,0);
-- 70722: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60015,'A private seat, a proper drink, and someone else''s bruises. This is how an evening should be spent.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60015,60015,0);
-- 70752: TEMPORARY NPC-specific greeting; replace when an original source is available.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60016,'Looking for another challenge? Bring me the unusual things you find, and I''ll see which fighters they remind me of.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60016,60016,0);
-- Townsley identification response: https://www.wowhead.com/mop-classic/npc=68526/barkeep-townsley
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60017,'Shhhhh! You''ll blow my cover!','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60017,60017,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60018,'Keep your voice down. You''ve found Connelly. We can talk business now.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60018,60018,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60019,'The first guest hides his eyes behind dark glasses.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60019,60019,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60020,'Look for a guest wearing a rose in her hair.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60020,60020,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60021,'The final guest wears a chef''s hat. Mind her temper.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60021,60021,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60022,'Some unusual objects can earn you a new challenge. Bring them to me, complete their quests, and collect the corresponding cards. A card lets you request that opponent again.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60022,60022,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60023,'The Brawler''s Guild is for level 90 fighters. Use a Blood-Soaked Invitation or a Brawler''s Pass to become a member. Spectators are welcome without one.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60023,60023,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60024,'Professor Kilt keeps a table in the upstairs Boom Room. Take the ramp at the far end of the pub. The bouncers will want to see your invitation.','',1.0,0);
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (60024,60024,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60025,'Is thish room is shpinning?','',1.0,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60026,'I shpilled me drink!','',1.0,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60027,'You gotsh somethin'' to say to me? You do the talkin'' and I''ll do the drinkin''!','',1.0,0);
-- TEMPORARY dialogue, retaining the existing quest clue order and access rules.
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`prob0`,`WDBVerified`) VALUES (60028,'I need to get some medication for my allergies.','',1.0,0);
UPDATE `creature_template` SET `gossip_menu_id`=60000 WHERE `entry`=68408;
UPDATE `creature_template` SET `gossip_menu_id`=60001 WHERE `entry`=68526;
UPDATE `creature_template` SET `gossip_menu_id`=60002 WHERE `entry`=68531;
UPDATE `creature_template` SET `gossip_menu_id`=60003 WHERE `entry`=68537;
UPDATE `creature_template` SET `gossip_menu_id`=60004 WHERE `entry`=68539;
UPDATE `creature_template` SET `gossip_menu_id`=60005 WHERE `entry`=68540;
UPDATE `creature_template` SET `gossip_menu_id`=60006 WHERE `entry`=68768;
UPDATE `creature_template` SET `gossip_menu_id`=60007 WHERE `entry`=68796;
UPDATE `creature_template` SET `gossip_menu_id`=60008 WHERE `entry`=68797;
UPDATE `creature_template` SET `gossip_menu_id`=60009 WHERE `entry`=68798;
UPDATE `creature_template` SET `gossip_menu_id`=60010 WHERE `entry`=68799;
UPDATE `creature_template` SET `gossip_menu_id`=60011 WHERE `entry`=68801;
UPDATE `creature_template` SET `gossip_menu_id`=60012 WHERE `entry`=68803;
UPDATE `creature_template` SET `gossip_menu_id`=60013 WHERE `entry`=70720;
UPDATE `creature_template` SET `gossip_menu_id`=60014 WHERE `entry`=70721;
UPDATE `creature_template` SET `gossip_menu_id`=60015 WHERE `entry`=70722;
UPDATE `creature_template` SET `gossip_menu_id`=60016 WHERE `entry`=70752;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_brawlpub_patron_gossip' WHERE `entry` IN (68796,68797,68799);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60000,0,0,'How can I become a brawler?',0,1,1,60023,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60023,0,0,'Back.',0,1,1,60000,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60001,0,0,'Agent Townsley?',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60001,1,0,'I am ready for the next delivery.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60001,2,0,'I need another Boom Room invitation.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60001,3,0,'Remind me who this drink is for.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60001,4,0,'Where is Professor Kilt?',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60002,0,0,'Are you Agent Connelly?',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60003,0,0,'A Pink Marmot, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60003,1,0,'A Rusty Dagger, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60003,2,0,'A Melon Martini, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60004,0,0,'A Pink Marmot, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60004,1,0,'A Rusty Dagger, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60004,2,0,'A Melon Martini, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60005,0,0,'A Pink Marmot, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60005,1,0,'A Rusty Dagger, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60005,2,0,'A Melon Martini, for you.',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60016,0,1,'Show me your challenge cards.',0,3,128,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60016,1,0,'How do challenge cards work?',0,1,1,0,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60017,0,0,'Back.',0,1,1,60001,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60019,0,0,'Back.',0,1,1,60001,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60020,0,0,'Back.',0,1,1,60001,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60021,0,0,'Back.',0,1,1,60001,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60024,0,0,'Back.',0,1,1,60001,0,0,0,'',0,0,0);
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`,`ActionMenuID`,`ActionPoiID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`VerifiedBuild`,`TrainerSkill`) VALUES (60022,0,0,'Back.',0,1,1,60016,0,0,0,'',0,0,0);
