-- Restore the MoP 5.1-5.4.8 Stranglethorn Fishing Extravaganza.
-- https://www.wowhead.com/mop-classic/event=301/stranglethorn-fishing-extravaganza
-- https://www.wowhead.com/mop-classic/quest=8193/grand-prize
-- https://www.wowhead.com/mop-classic/quest=32435/second-place
-- https://www.wowhead.com/mop-classic/quest=32436/third-place
-- Sunday 14:00-16:00 realm local time; turn-ins remain open until 17:00.
-- The calendar scheduler preserves these hours across DST. GM test starts do not move them.
UPDATE `game_event` SET `start_time`='2026-12-13 00:00:00', `end_time`='2037-01-01 00:00:00',
 `occurence`=10080, `length`=1440, `world_event`=0 WHERE `eventEntry`=14;
UPDATE `game_event` SET `start_time`='2026-12-13 14:00:00', `end_time`='2037-01-01 00:00:00',
 `occurence`=10080, `length`=120, `holiday`=301, `world_event`=0,
 `description`='Stranglethorn Fishing Extravaganza - fishing' WHERE `eventEntry`=15;
UPDATE `game_event` SET `start_time`='2026-12-13 14:00:00', `end_time`='2037-01-01 00:00:00',
 `occurence`=10080, `length`=180, `world_event`=0 WHERE `eventEntry`=62;

-- Neutral to both factions, including anglers hostile to Booty Bay.
UPDATE `creature_template` SET `npcflag`=3, `faction_A`=35, `faction_H`=35
 WHERE `entry` IN (15077,15078,15079);
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`curhealth`)
 SELECT 15077,0,1,-14471.9,464.25,15.08,1.57,120,4430
 WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=15077);
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`curhealth`)
 SELECT 15078,0,1,-14469.2,463.1,15.08,1.57,120,4430
 WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=15078);
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`curhealth`)
 SELECT 15079,0,1,-14474.5,463.4,15.08,1.57,120,4430
 WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=15079);
DELETE FROM `game_event_creature` WHERE ABS(`eventEntry`) IN (14,15,62)
 AND `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (15077,15078,15079));
INSERT INTO `game_event_creature` (`eventEntry`,`guid`)
 SELECT 62,`guid` FROM `creature` WHERE `id` IN (15077,15078,15079);

-- All three places require a fresh set of forty fish. Core checks current placement at reward time.
-- Reuse the existing quest text, updated for MoP's ordinary schools and three prize places.
UPDATE `quest_template` SET `Title`='Grand Prize', `Method`=0, `SpecialFlags`=1,
 `RequiredRaces`=0, `RequiredClasses`=0, `RequiredSkillId`=356, `RequiredSkillPoints`=1,
 `RewardChoiceItemId1`=19970,`RewardChoiceItemId2`=19979,`RewardChoiceItemId3`=50255,
 `RewardChoiceItemId4`=50287,`RewardChoiceItemId5`=19971,`RewardChoiceItemId6`=0,
 `RewardChoiceItemCount1`=1,`RewardChoiceItemCount2`=1,`RewardChoiceItemCount3`=1,
 `RewardChoiceItemCount4`=1,`RewardChoiceItemCount5`=1,`RewardChoiceItemCount6`=0,
 `CompletedText`='Return to Riggle Bassbait in Booty Bay.',
 `RequestItemsText`='Bring me 40 Speckled Tastyfish from fishing schools throughout Stranglethorn. The first three turn-ins receive ranked prizes!$b$bJang buys any remaining Tastyfish in batches of five. Hurry, the fish spoil quickly!'
 WHERE `Id`=8193;
DELETE FROM `quest_template` WHERE `Id` IN (32435,32436);
INSERT INTO `quest_template` (`Id`,`Type`,`Flags`,`Level`,`Title`,`Flags2`,`Method`,`PointX`,`PointY`,`Details`,`EndText`,`MaxLevel`,`MinLevel`,`LimitTime`,`Objectives`,`PointMapId`,`RewardXPId`,`ZoneOrSort`,`NextQuestId`,`PointOption`,`PrevQuestId`,`RewardHonor`,`RewardMoney`,`RewardSpell`,`SoundAccept`,`SoundTurnIn`,`WDBVerified`,`SourceItemId`,`SpecialFlags`,`CompletedText`,`DetailsEmote1`,`DetailsEmote2`,`DetailsEmote3`,`DetailsEmote4`,`RequiredRaces`,`RewardItemId1`,`RewardItemId2`,`RewardItemId3`,`RewardItemId4`,`RewardSkillId`,`RewardTalents`,`RewardTitleId`,`SourceSpellId`,`ExclusiveGroup`,`EmoteOnComplete`,`OfferRewardText`,`RequiredClasses`,`RequiredSkillId`,`RewardMailDelay`,`RewardSpellCast`,`NextQuestIdChain`,`RequestItemsText`,`RewardFactionId1`,`RewardFactionId2`,`RewardFactionId3`,`RewardFactionId4`,`RewardFactionId5`,`RewardItemCount1`,`RewardItemCount2`,`RewardItemCount3`,`RewardItemCount4`,`SuggestedPlayers`,`EmoteOnIncomplete`,`MinimapTargetMark`,`OfferRewardEmote1`,`OfferRewardEmote2`,`OfferRewardEmote3`,`OfferRewardEmote4`,`RewardArenaPoints`,`RewardCurrencyId1`,`RewardCurrencyId2`,`RewardCurrencyId3`,`RewardCurrencyId4`,`RewardSkillPoints`,`DetailsEmoteDelay1`,`DetailsEmoteDelay2`,`DetailsEmoteDelay3`,`DetailsEmoteDelay4`,`QuestGiverPortrait`,`QuestTurnInPortrait`,`QuestTurnTargetName`,`QuestTurnTextWindow`,`RequiredMaxRepValue`,`RequiredMinRepValue`,`RequiredSkillPoints`,`RewardChoiceItemId1`,`RewardChoiceItemId2`,`RewardChoiceItemId3`,`RewardChoiceItemId4`,`RewardChoiceItemId5`,`RewardChoiceItemId6`,`RewardMoneyMaxLevel`,`RewardPackageItemId`,`QuestGiverTargetName`,`QuestGiverTextWindow`,`RewardCurrencyCount1`,`RewardCurrencyCount2`,`RewardCurrencyCount3`,`RewardCurrencyCount4`,`RewardMailTemplateId`,`RewardReputationMask`,`RequiredMaxRepFaction`,`RequiredMinRepFaction`,`RequiredSourceItemId1`,`RequiredSourceItemId2`,`RequiredSourceItemId3`,`RequiredSourceItemId4`,`RewardFactionValueId1`,`RewardFactionValueId2`,`RewardFactionValueId3`,`RewardFactionValueId4`,`RewardFactionValueId5`,`RewardHonorMultiplier`,`OfferRewardEmoteDelay1`,`OfferRewardEmoteDelay2`,`OfferRewardEmoteDelay3`,`OfferRewardEmoteDelay4`,`RewardChoiceItemCount1`,`RewardChoiceItemCount2`,`RewardChoiceItemCount3`,`RewardChoiceItemCount4`,`RewardChoiceItemCount5`,`RewardChoiceItemCount6`,`RequiredSourceItemCount1`,`RequiredSourceItemCount2`,`RequiredSourceItemCount3`,`RequiredSourceItemCount4`,`RewardFactionValueIdOverride1`,`RewardFactionValueIdOverride2`,`RewardFactionValueIdOverride3`,`RewardFactionValueIdOverride4`,`RewardFactionValueIdOverride5`) VALUES (32435,0,0,-1,'Second Place',0,0,0.0,0.0,'','',0,1,7200,'',0,0,-101,0,0,0,0,250,0,890,878,15595,0,1,'Return to Riggle Bassbait in Booty Bay.',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Hand over your forty fish to claim this prize!',0,356,0,0,0,'Bring 40 Speckled Tastyfish to claim the next available place in the Stranglethorn Fishing Extravaganza.',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,NULL,NULL,0,0,1,50255,50287,19971,0,0,0,0,0,NULL,NULL,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0.0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0);
INSERT INTO `quest_template` (`Id`,`Type`,`Flags`,`Level`,`Title`,`Flags2`,`Method`,`PointX`,`PointY`,`Details`,`EndText`,`MaxLevel`,`MinLevel`,`LimitTime`,`Objectives`,`PointMapId`,`RewardXPId`,`ZoneOrSort`,`NextQuestId`,`PointOption`,`PrevQuestId`,`RewardHonor`,`RewardMoney`,`RewardSpell`,`SoundAccept`,`SoundTurnIn`,`WDBVerified`,`SourceItemId`,`SpecialFlags`,`CompletedText`,`DetailsEmote1`,`DetailsEmote2`,`DetailsEmote3`,`DetailsEmote4`,`RequiredRaces`,`RewardItemId1`,`RewardItemId2`,`RewardItemId3`,`RewardItemId4`,`RewardSkillId`,`RewardTalents`,`RewardTitleId`,`SourceSpellId`,`ExclusiveGroup`,`EmoteOnComplete`,`OfferRewardText`,`RequiredClasses`,`RequiredSkillId`,`RewardMailDelay`,`RewardSpellCast`,`NextQuestIdChain`,`RequestItemsText`,`RewardFactionId1`,`RewardFactionId2`,`RewardFactionId3`,`RewardFactionId4`,`RewardFactionId5`,`RewardItemCount1`,`RewardItemCount2`,`RewardItemCount3`,`RewardItemCount4`,`SuggestedPlayers`,`EmoteOnIncomplete`,`MinimapTargetMark`,`OfferRewardEmote1`,`OfferRewardEmote2`,`OfferRewardEmote3`,`OfferRewardEmote4`,`RewardArenaPoints`,`RewardCurrencyId1`,`RewardCurrencyId2`,`RewardCurrencyId3`,`RewardCurrencyId4`,`RewardSkillPoints`,`DetailsEmoteDelay1`,`DetailsEmoteDelay2`,`DetailsEmoteDelay3`,`DetailsEmoteDelay4`,`QuestGiverPortrait`,`QuestTurnInPortrait`,`QuestTurnTargetName`,`QuestTurnTextWindow`,`RequiredMaxRepValue`,`RequiredMinRepValue`,`RequiredSkillPoints`,`RewardChoiceItemId1`,`RewardChoiceItemId2`,`RewardChoiceItemId3`,`RewardChoiceItemId4`,`RewardChoiceItemId5`,`RewardChoiceItemId6`,`RewardMoneyMaxLevel`,`RewardPackageItemId`,`QuestGiverTargetName`,`QuestGiverTextWindow`,`RewardCurrencyCount1`,`RewardCurrencyCount2`,`RewardCurrencyCount3`,`RewardCurrencyCount4`,`RewardMailTemplateId`,`RewardReputationMask`,`RequiredMaxRepFaction`,`RequiredMinRepFaction`,`RequiredSourceItemId1`,`RequiredSourceItemId2`,`RequiredSourceItemId3`,`RequiredSourceItemId4`,`RewardFactionValueId1`,`RewardFactionValueId2`,`RewardFactionValueId3`,`RewardFactionValueId4`,`RewardFactionValueId5`,`RewardHonorMultiplier`,`OfferRewardEmoteDelay1`,`OfferRewardEmoteDelay2`,`OfferRewardEmoteDelay3`,`OfferRewardEmoteDelay4`,`RewardChoiceItemCount1`,`RewardChoiceItemCount2`,`RewardChoiceItemCount3`,`RewardChoiceItemCount4`,`RewardChoiceItemCount5`,`RewardChoiceItemCount6`,`RequiredSourceItemCount1`,`RequiredSourceItemCount2`,`RequiredSourceItemCount3`,`RequiredSourceItemCount4`,`RewardFactionValueIdOverride1`,`RewardFactionValueIdOverride2`,`RewardFactionValueIdOverride3`,`RewardFactionValueIdOverride4`,`RewardFactionValueIdOverride5`) VALUES (32436,0,0,-1,'Third Place',0,0,0.0,0.0,'','',0,1,7200,'',0,0,-101,0,0,0,0,250,0,890,878,15595,0,1,'Return to Riggle Bassbait in Booty Bay.',0,0,0,0,0,19971,0,0,0,0,0,0,0,0,0,'Hand over your forty fish to claim this prize!',0,356,0,0,0,'Bring 40 Speckled Tastyfish to claim the next available place in the Stranglethorn Fishing Extravaganza.',0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,NULL,NULL,0,0,1,0,0,0,0,0,0,0,0,NULL,NULL,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0.0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0);
UPDATE `quest_template` SET `Method`=0, `SpecialFlags`=1, `RequiredSkillId`=356, `RequiredSkillPoints`=1,
 `RequiredRaces`=0, `RequiredClasses`=0 WHERE `Id` IN (8194,8221,8224,8225);
UPDATE `quest_template` SET `RequestItemsText`='I buy Speckled Tastyfish in batches of five during the tournament and for one hour afterward.' WHERE `Id`=8194;
DELETE FROM `creature_queststarter` WHERE `id`=15077 AND `quest` IN (8193,32435,32436);
DELETE FROM `creature_questender` WHERE `id`=15077 AND `quest` IN (8193,32435,32436);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (15077,8193),(15077,32435),(15077,32436);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES (15077,8193),(15077,32435),(15077,32436);

-- These legacy quests had no MoP objective records, allowing turn-ins without fish.
DELETE FROM `quest_objective` WHERE `questId` IN (8193,8194,8221,8224,8225,32435,32436);
INSERT INTO `quest_objective` (`questId`,`id`,`index`,`type`,`objectId`,`amount`,`flags`,`description`) VALUES
 (8193,9004000,0,1,19807,40,0,''),
 (32435,9004001,0,1,19807,40,0,''),
 (32436,9004002,0,1,19807,40,0,''),
 (8194,9004003,0,1,19807,5,0,''),
 (8221,9004004,0,1,19805,1,0,''),
 (8224,9004005,0,1,19806,1,0,''),
 (8225,9004006,0,1,19803,1,0,'');

-- The old default gossip incorrectly announced a winner before the contest began.
UPDATE `npc_text` SET `text0_0`='Bring forty Speckled Tastyfish to claim an available tournament prize. There are three ranked places!$B$BJang buys extra Tastyfish, and Fishbot 5000 exchanges the rare catches.', `text0_1`='' WHERE `ID`=7714;
UPDATE `npc_text` SET `text0_0`='', `text0_1`='I buy your extra Speckled Tastyfish, five at a time. Fish turn-ins close one hour after contest fishing ends.' WHERE `ID`=7696;

-- The core selects existing contest loot 17280 only for ordinary Stranglethorn schools
-- while event 15 is active. No obsolete Tastyfish pool spawns or global school loot edits.
