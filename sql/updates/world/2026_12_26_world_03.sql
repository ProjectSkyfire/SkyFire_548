-- Present the Temple scene as story dialogue rather than a technical spell reward.
-- RewardSpellCast 106282 remains active and summons its retail controller 56550.
INSERT IGNORE INTO `quest_reward_hidden_spell` (`spell_id`, `comment`)
VALUES (106282, 'Huo Temple turn-in: internal story scene controller');

UPDATE `creature_template` SET `ScriptName` = 'npc_huo_temple_turnin_controller'
WHERE `entry` = 56550;
UPDATE `creature_template` SET `ScriptName` = 'npc_huo_temple_companion'
WHERE `entry` IN (61126, 61127);

-- The Singing Pools is a delivery quest: retain Aysa's turn-in destination.
-- Objective index 32 is not an objective and points back to the Temple giver.
DELETE FROM `quest_poi_points` WHERE `questId` = 29521 AND `id` = 1;
DELETE FROM `quest_poi` WHERE `questId` = 29521 AND `id` = 1 AND `objIndex` = 32;
