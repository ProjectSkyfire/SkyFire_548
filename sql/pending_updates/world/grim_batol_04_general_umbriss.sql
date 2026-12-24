-- General Umbriss: his script, the Skardyn he summons (the Malignant Trogg and the Trogg Dwellers), the Bleeding Wound script, the targets
-- of Blitz, Ground Siege and the spread of Modgud's Malice, his texts and the heroic loot (the heroic copy had no loot table).
UPDATE `creature_template` SET `ScriptName` = 'boss_general_umbriss' WHERE `entry` = 39625;
UPDATE `creature_template` SET `ScriptName` = 'npc_umbriss_skardyn' WHERE `entry` IN (39984, 45467);

DELETE FROM `spell_script_names` WHERE `spell_id` = 74846 AND `ScriptName` = 'spell_umbriss_bleeding_wound';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(74846, 'spell_umbriss_bleeding_wound');

-- Ground Siege and Blitz hit the stalker the boss puts under the player
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND ((`SourceEntry` IN (74634, 74670) AND `SourceGroup` = 1) OR (`SourceEntry` = 90170 AND `SourceGroup` = 7));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 74634, 0, 0, 31, 0, 3, 40030, 0, 0, 0, 0, '', 'Ground Siege - Target Ground Siege Stalker'),
(13, 1, 74670, 0, 0, 31, 0, 3, 40040, 0, 0, 0, 0, '', 'Blitz - Target Blitz Stalker'),
(13, 7, 90170, 0, 0, 31, 0, 3, 39625, 0, 0, 0, 0, '', 'Modgud''s Malice - Target General Umbriss'),
(13, 7, 90170, 0, 1, 31, 0, 3, 45467, 0, 0, 0, 0, '', 'Modgud''s Malice - Target Trogg Dweller');

DELETE FROM `creature_text` WHERE `entry` IN (39625);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39625, 0, 0, 'Cover the rear! Alexstrasza''s brood decimate our ranks!', 14, 0, 100, 0, 0, 18537, 'General Umbriss - Group 0'),
(39625, 0, 1, 'Reinforce the front! We are being invaded!', 14, 0, 100, 0, 0, 18536, 'General Umbriss - Group 0'),
(39625, 1, 0, 'A million more await my orders. What chance do you have?', 14, 0, 100, 0, 0, 18530, 'General Umbriss - Group 1'),
(39625, 2, 0, 'Attack you cowardly vermin!', 14, 0, 100, 0, 0, 18535, 'General Umbriss - Group 2'),
(39625, 2, 1, 'Vermin, your dinner awaits!', 14, 0, 100, 0, 0, 18531, 'General Umbriss - Group 2'),
(39625, 3, 0, 'Messy...', 14, 0, 100, 0, 0, 18532, 'General Umbriss - Group 3'),
(39625, 4, 0, '|TInterface\\Icons\\ability_warrior_charge.blp:20|tGeneral Umbriss sets his eyes on |cFFFF0000$n|r and begins to cast |cFFFF0000|Hspell:74670|h[Blitz]|h|r!', 41, 0, 100, 0, 0, 0, 'General Umbriss - Group 4'),
(39625, 5, 0, '|TInterface\\Icons\\spell_nature_earthquake.blp:20|tGeneral Umbriss begins to cast |cFFFF0000|Hspell:74634|h[Ground Siege]|h|r!', 41, 0, 100, 0, 0, 0, 'General Umbriss - Group 5'),
(39625, 6, 0, '%s goes into a frenzy!', 41, 0, 100, 0, 0, 0, 'General Umbriss - Group 6');

-- Heroic loot: one of the five items of the Dungeon Journal
DELETE FROM `creature_loot_template` WHERE `entry` = 48337;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(48337, 56440, 0, 1, 1, 1, 1),
(48337, 56441, 0, 1, 1, 1, 1),
(48337, 56442, 0, 1, 1, 1, 1),
(48337, 56443, 0, 1, 1, 1, 1),
(48337, 56444, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 48337;
