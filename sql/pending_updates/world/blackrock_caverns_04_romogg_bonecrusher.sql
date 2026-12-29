-- Rom'ogg Bonecrusher: his script, Chains of Woe that hold the party for the Skullcracker, the Quake that raises the Angered Earth on heroic, the call for
-- help, his texts and the achievement Crushing Bones and Cracking Skulls (ten Angered Earth killed by the Skullcracker).
UPDATE `creature_template` SET `ScriptName` = 'boss_romogg_bonecrusher' WHERE `entry` = 39665 AND `AIName` = '' AND `ScriptName` = '';
UPDATE `creature_template` SET `ScriptName` = 'npc_romogg_chains_of_woe' WHERE `entry` = 40447 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `spell_script_names` WHERE `spell_id` IN (75272, 75437, 75539, 82137, 82189);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(75272, 'spell_romogg_cast_basepoints_on_target'),
(75437, 'spell_romogg_chains_of_woe_teleport'),
(75539, 'spell_romogg_chains_of_woe'),
(82137, 'spell_romogg_call_for_help'),
(82189, 'spell_romogg_chains_of_woe_root');

-- The pull and the root hit players only
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` IN (75437, 82189);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 75437, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Chains of Woe targets Player'),
(13, 1, 82189, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Chains of Woe targets Player');

DELETE FROM `creature_text` WHERE `entry` = 39665;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39665, 0, 0, 'Boss Cho''gall not gonna be happy ''bout dis!', 14, 0, 100, 0, 0, 18925, 'Rom''ogg Bonecrusher - Aggro'),
(39665, 1, 0, 'Dat''s what you get! Noting!', 14, 0, 100, 0, 0, 18926, 'Rom''ogg Bonecrusher - Killing a player'),
(39665, 2, 0, 'Stand still! Rom''ogg crack your skulls!', 14, 0, 100, 0, 0, 18927, 'Rom''ogg Bonecrusher - Skullcracker'),
(39665, 3, 0, 'Rom''ogg sorry...', 14, 0, 100, 0, 0, 18928, 'Rom''ogg Bonecrusher - Death'),
(39665, 4, 0, '%s calls for help!', 16, 0, 100, 0, 0, 0, 'Rom''ogg Bonecrusher - Emote call for help'),
(39665, 5, 0, '%s prepares to unleash The Skullcracker on nearby enemies!', 41, 0, 100, 0, 0, 0, 'Rom''ogg Bonecrusher - Skullcracker emote');

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 15943 AND `type` IN (0, 11);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(15943, 11, 0, 0, 'achievement_crushing_bones_and_cracking_skulls');
