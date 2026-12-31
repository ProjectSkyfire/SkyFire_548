-- Restore Deeprun Rat Roundup (6661), including personal rat followers.
-- Retail build 18019 capture, 2014-05-11: flute 21050 changes the existing
-- rat to entry 13017, applies 21051 and awards capture credit immediately.
-- Monty speaks at turn-in and casts 21052 approximately 2.3 seconds later.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_deeprun_rat'
WHERE `entry` IN (13016, 13017);
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_deeprun_monty'
WHERE `entry` = 12997;

DELETE FROM `spell_script_names` WHERE `spell_id` = 21052
    AND `ScriptName` = 'spell_deeprun_monty_bashes_rats';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(21052, 'spell_deeprun_monty_bashes_rats');

DELETE FROM `creature_text` WHERE `entry` = 12997 AND `groupid` = 0;
INSERT INTO `creature_text`
(`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(12997, 0, 0, 'Into the box me pretties! Thas it. One by one ye go.', 12, 0, 100, 0, 0, 0, 'Monty - Deeprun Rat Roundup turn-in');
