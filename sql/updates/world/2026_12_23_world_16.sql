-- Hide Life Savings' cinematic helper from quest reward displays.
-- Its native RewardSpellCast and cinematic effects remain unchanged.
INSERT IGNORE INTO `quest_reward_hidden_spell` (`spell_id`,`comment`)
VALUES (91847,'Life Savings: Quest Complete - cinematic helper');
