-- Karsh Steelbender: his script, the armor that he heats at the lava fountain, the heat wave and the burning metal that grow with its stacks, the bound
-- flames of the heroic fight, his texts and the achievement Too Hot to Handle.
UPDATE `creature_template` SET `ScriptName` = 'boss_karsh_steelbender' WHERE `entry` = 39698 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `spell_script_names` WHERE `spell_id` IN (75846, 75854, 76015);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(75846, 'spell_karsh_superheated_quicksilver_armor'),
(75854, 'spell_karsh_quicksilver_armor'),
(76015, 'spell_karsh_superheated_quicksilver_armor_proc');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` IN (93499);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 93499, 0, 0, 31, 0, 3, 39842, 0, 0, 0, 0, '', 'Bound Flames - Target Invisible Stalker');

DELETE FROM `creature_text` WHERE `entry` = 39698;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39698, 0, 0, 'Bodies to test my armaments upon!', 14, 0, 100, 0, 0, 18852, 'Karsh Steelbender - Aggro'),
(39698, 1, 0, 'Merely an impurity in the compound...', 14, 0, 100, 0, 0, 18853, 'Karsh Steelbender - Killing a player'),
(39698, 2, 0, 'Feel the burn!', 14, 0, 100, 0, 0, 18854, 'Karsh Steelbender to Karsh Steelbender - Superheated Quicksilver Armor'),
(39698, 3, 0, 'We number in the millions! Your efforts are wasted...', 14, 0, 100, 0, 0, 18855, 'Karsh Steelbender - Death'),
(39698, 4, 0, '%s''s armor shimmers with heat. Strike now!', 41, 0, 100, 0, 0, 0, 'Karsh Steelbender to Karsh Steelbender - Aura Emote');

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 15947 AND `type` IN (0, 11);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(15947, 11, 0, 0, 'achievement_too_hot_to_handle');
