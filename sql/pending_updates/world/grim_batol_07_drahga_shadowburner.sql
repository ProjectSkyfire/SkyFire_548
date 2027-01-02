-- Drahga Shadowburner: his script and Valiona's, the Invoked Flaming Spirits, the stalkers of Invocation of Flame and Seeping Twilight with the auras
-- that make them work, the spell scripts and targets of Devouring Flames, the texts of both and the heroic loot (the heroic copy had no loot table).
UPDATE `creature_template` SET `ScriptName` = 'boss_drahga_shadowburner' WHERE `entry` = 40319;
UPDATE `creature_template` SET `ScriptName` = 'npc_drahga_valiona' WHERE `entry` = 40320;
UPDATE `creature_template` SET `ScriptName` = 'npc_drahga_invoked_flaming_spirit' WHERE `entry` = 40357;

-- Invocation of Flame calls a spirit every five seconds and burns the ground around it, the spirit blows up on touch, Seeping Twilight slows and burns;
-- Valiona flies
DELETE FROM `creature_template_addon` WHERE `entry` IN (40320, 40355, 40357, 40365);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(40320, 0, 0, 50331648, 1, 0, NULL),
(40355, 0, 0, 0, 0, 0, '75222 75232'),
(40357, 0, 0, 0, 0, 0, '75235'),
(40365, 0, 0, 0, 0, 0, '75318 75274');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (90945, 90949) AND `ScriptName` IN ('spell_drahga_devouring_flames_targeting', 'spell_drahga_devouring_flames');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(90945, 'spell_drahga_devouring_flames_targeting'),
(90949, 'spell_drahga_devouring_flames');

-- Devouring Flames is channelled at the stalker Valiona puts under a player
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 90950 AND `SourceGroup` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 90950, 0, 0, 31, 0, 3, 48798, 0, 0, 0, 0, '', 'Devouring Flames - Target Devouring Flames Stalker');

DELETE FROM `creature_text` WHERE `entry` IN (40319, 40320);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40319, 1, 0, 'I will burn you from the inside out!', 14, 0, 100, 0, 0, 18610, 'Drahga Shadowburner - Group 1'),
(40319, 2, 0, '|TInterface\\Icons\\spell_fire_elemental_totem.blp:20|t%s Summons an |cFFFF6F00|Hspell:75218|h[Invocation of Flame]|h|r!', 41, 0, 100, 0, 0, 0, 'Drahga Shadowburner - Group 2'),
(40319, 3, 0, 'BY FIRE BE... BURNED!', 14, 0, 100, 0, 0, 18619, 'Drahga Shadowburner - Group 3'),
(40319, 3, 1, 'INCINERATE THEM, MINIONS!', 14, 0, 100, 0, 0, 18616, 'Drahga Shadowburner - Group 3'),
(40319, 4, 0, 'Dragon, you will do as I command! Catch me!', 14, 0, 100, 22, 0, 18621, 'Drahga Shadowburner - Group 4'),
(40319, 5, 0, 'You should have come better prepared!', 14, 0, 100, 0, 0, 18612, 'Drahga Shadowburner - Group 5'),
(40319, 5, 1, 'An easy kill!', 14, 0, 100, 0, 0, 18611, 'Drahga Shadowburner - Group 5'),
(40319, 6, 0, 'Valiona, finish them! Avenge me!', 14, 0, 100, 0, 0, 18614, 'Drahga Shadowburner - Group 6'),
(40320, 0, 0, 'If they do not kill you, I will do it myself!', 14, 0, 100, 0, 0, 18523, 'Valiona - Group 0'),
(40320, 1, 0, '|TInterface\\Icons\\spell_fire_twilightflamebreath.blp:20|t%s begins to cast |cFFFF0000|Hspell:90949|h[Devouring Flames]|h|r!', 41, 0, 100, 0, 0, 0, 'Valiona - Group 1'),
(40320, 2, 0, 'I will not die for you, Drahga.', 14, 0, 100, 0, 0, 18524, 'Valiona - Group 2');

-- Heroic loot: one of the five items of the Dungeon Journal
DELETE FROM `creature_loot_template` WHERE `entry` = 48784;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(48784, 56450, 0, 1, 1, 1, 1),
(48784, 56451, 0, 1, 1, 1, 1),
(48784, 56452, 0, 1, 1, 1, 1),
(48784, 56453, 0, 1, 1, 1, 1),
(48784, 56454, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 48784;

-- Valiona was a static spawn at (-377.974, -668.229, 195.078); boss_drahga_shadowburner summons her at that point
-- when Drahga is at 30% health.
DELETE FROM `creature` WHERE `guid` = 222122 AND `map` = 670;
DELETE FROM `creature_addon` WHERE `guid` = 222122;
DELETE FROM `creature_formations` WHERE `leaderGUID` = 222122 OR `memberGUID` = 222122;
