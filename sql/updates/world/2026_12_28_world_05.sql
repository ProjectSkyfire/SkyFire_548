-- The wound defense uses its own healers, attackers and Ji handoff.
UPDATE `creature_template` SET `ScriptName`='npc_pei_wu_story',`AIName`=''
WHERE `entry` IN(56418,57739,60834,60878,60770,60877,60858);
-- Script-owned healer clicks expose their flag after template validation.
UPDATE `creature_template` SET `npcflag`=`npcflag`&~16777216 WHERE `entry` IN(60770,60877);
UPDATE `creature_template` SET `RegenHealth`=1 WHERE `entry`=60878;
-- The giver remains in the wound phase until turn-in. The controller also
-- provides the healed-phase handoff and sets its runtime phases itself.
UPDATE `creature` SET `phaseId`=544 WHERE `map`=860 AND `id`=56418;
UPDATE `creature` SET `phaseId`=0 WHERE `map`=860 AND `id`=57739;
-- The reward performs the existing healed-phase transition and blackout.
INSERT IGNORE INTO `quest_reward_hidden_spell` (`spell_id`,`comment`)
VALUES(108926,'The Healing of Shen-zin Su: internal healed-phase transition');
UPDATE `quest_template` SET `PrevQuestId`=30767 WHERE `Id`=29799;
UPDATE `quest_template` SET `OfferRewardText`='You are a sight to see when under pressure, $n! We wouldn''t have stood a chance without you.$B$BI think it''s working. The flow of blood is slowing. I knew it would work!' WHERE `Id`=29799;
