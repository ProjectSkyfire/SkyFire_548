-- A completed player's water-spout game must disappear after reward, including
-- already-active warnings that remain for another player's unfinished attempt.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_shu_water_spout' WHERE `entry`=60488;
-- Completion swaps the rock-game actor for this player's summoned companion.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_shu_pool_follower' WHERE `entry`=55213;
