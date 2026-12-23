-- Implement Monkey Business banana feeding and the exploding-monkey response.
-- Keep the native 35-yard banana range and 1.5-second explosion cast.
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_lost_isles_bomb_throwing_monkey' WHERE `entry`=34699;
DELETE FROM `spell_script_names` WHERE `spell_id` IN(67917,67919) AND `ScriptName` IN('spell_lost_isles_nitro_bananas','spell_lost_isles_exploding_bananas');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(67917,CONVERT(X'7370656c6c5f6c6f73745f69736c65735f6e6974726f5f62616e616e6173' USING utf8mb4)),
(67919,CONVERT(X'7370656c6c5f6c6f73745f69736c65735f6578706c6f64696e675f62616e616e6173' USING utf8mb4));
COMMIT;
