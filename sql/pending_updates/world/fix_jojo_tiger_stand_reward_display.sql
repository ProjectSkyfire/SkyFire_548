-- Hide the internal scene summon in Stronger Than Bone's reward display.
-- Keep RewardSpellCast intact so Jojo's turn-in scene still starts.
INSERT IGNORE INTO `quest_reward_hidden_spell` (`spell_id`, `comment`)
VALUES (108858, 'Summon Tiger Stand - Stronger Than Bone scene');
