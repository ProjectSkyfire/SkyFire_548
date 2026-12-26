-- Keep Jojo's reed-stack summon active without presenting it as a player reward.
INSERT IGNORE INTO `quest_reward_hidden_spell` (`spell_id`, `comment`)
VALUES (108786, 'Stronger Than Reeds: internal reed-stack scene summon');
