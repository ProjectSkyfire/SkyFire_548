-- Ozruk: his script, the Rupture Controller of the heroic Ground Slam, his texts, Paralyze's damage and the heroic loot.
UPDATE `creature_template` SET `ScriptName` = 'boss_ozruk' WHERE `entry` = 42188;
UPDATE `creature_template` SET `ScriptName` = 'npc_ozruk_rupture_controller' WHERE `entry` = 49597;

DELETE FROM `spell_script_names` WHERE `spell_id` = 92426 AND `ScriptName` = 'spell_ozruk_paralyze_stun';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(92426, 'spell_ozruk_paralyze_stun');

DELETE FROM `creature_text` WHERE `entry` = 42188;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(42188, 0, 0, 'None may pass into the World''s Heart!', 14, 0, 100, 0, 0, 21919, 'Ozruk - Aggro'),
(42188, 1, 0, '|TInterface\\Icons\\ability_warrior_shieldreflection.blp:20|tOzruk casts |cFFFF0000|Hspell:78939|h[Elementium Bulwark]|h|r!', 41, 0, 100, 0, 0, 0, 'Ozruk - Elementium Bulwark'),
(42188, 2, 0, 'Break yourselves upon my body. Feel the strength of the earth!', 14, 0, 100, 0, 0, 21921, 'Ozruk - Elementium Spike Shield'),
(42188, 3, 0, '%s becomes enraged!', 41, 0, 100, 0, 0, 0, 'Ozruk - Enrage'),
(42188, 4, 0, 'A protector has fallen. The World''s Heart lies exposed!', 14, 0, 100, 0, 0, 21922, 'Ozruk - Death');

-- The Rupture spikes: the SmartAI of the 4.3.4 data
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 49576 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 49576;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(49576, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 5, 449, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Rupture - On Just Summoned - Play Emote 449'),
(49576, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 92381, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Rupture - Linked - Cast Rupture on Self'),
(49576, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 3600, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Rupture - Linked - Despawn');

DELETE FROM `creature_loot_template` WHERE `entry` = 49654;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(49654, 56338, 0, 1, 1, 1, 1),
(49654, 56339, 0, 1, 1, 1, 1),
(49654, 56340, 0, 1, 1, 1, 1),
(49654, 56341, 0, 1, 1, 1, 1),
(49654, 56342, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 49654;
