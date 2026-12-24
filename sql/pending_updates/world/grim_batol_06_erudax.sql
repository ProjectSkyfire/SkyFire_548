-- Erudax: his script, the Faceless Corruptors and the hatchlings of the fight, the spell scripts and the targets of his spells, the place the
-- second corruptor of heroic comes in, his texts and the heroic loot (the heroic copy had no loot table).
UPDATE `creature_template` SET `ScriptName` = 'boss_erudax' WHERE `entry` = 40484;
UPDATE `creature_template` SET `ScriptName` = 'npc_erudax_faceless_corruptor' WHERE `entry` IN (40600, 48844);
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI' WHERE `entry` IN (39388, 48832) AND `AIName` = '';

-- The hatchlings burn the party with Twilight Blast while they live
DELETE FROM `creature_template_addon` WHERE `entry` = 39388;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(39388, 0, 0, 0, 0, 0, '76192');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (75656, 75692, 75694, 75520) AND `ScriptName` IN
('spell_erudax_shadow_gale_trigger', 'spell_erudax_shadow_gale', 'spell_erudax_shadow_gale_aura', 'spell_erudax_twilight_corruption', 'spell_erudax_twilight_corruption_aura');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(75656, 'spell_erudax_shadow_gale_trigger'),
(75692, 'spell_erudax_shadow_gale'),
(75694, 'spell_erudax_shadow_gale_aura'),
(75520, 'spell_erudax_twilight_corruption'),
(75520, 'spell_erudax_twilight_corruption_aura');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (75520, 75656, 75664, 75763, 75809) AND `SourceGroup` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 75520, 0, 0, 31, 0, 3, 40486, 0, 0, 0, 0, '', 'Twilight Corruption - Target Alexstrasza''s Egg'),
(13, 1, 75656, 0, 0, 31, 0, 3, 40566, 0, 0, 0, 0, '', 'Shadow Gale - Target Shadow Gale Controller Stalker'),
(13, 1, 75664, 0, 0, 31, 0, 3, 40567, 0, 0, 0, 0, '', 'Shadow Gale - Target Shadow Gale Stalker'),
(13, 1, 75763, 0, 0, 31, 0, 3, 40484, 0, 0, 0, 0, '', 'Umbral Mending - Target Erudax'),
(13, 1, 75809, 0, 0, 31, 0, 3, 40600, 0, 0, 0, 0, '', 'Shield of Nightmares - Target Faceless Corruptor'),
(13, 1, 75809, 0, 1, 31, 0, 3, 48844, 0, 0, 0, 0, '', 'Shield of Nightmares - Target Faceless Corruptor');

-- The corruptors come in at the portal; the second one, which only comes on heroic, has no place of its own in the data
DELETE FROM `spell_target_position` WHERE `id` = 75704 AND `effIndex` = 1;
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(75704, 1, 670, -641.515, -827.8, 235.5, 3.069);

DELETE FROM `creature_text` WHERE `entry` IN (40484);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40484, 0, 0, 'The darkest days are still ahead!', 14, 0, 100, 0, 0, 18638, 'Erudax - Group 0'),
(40484, 1, 0, '|TInterface\\Icons\\spell_shadow_shadowfury.blp:20|t%s begins to cast |cFFA043E7|Hspell:75694|h[Shadow Gale]|h|r!', 41, 0, 100, 0, 0, 0, 'Erudax - Group 1'),
(40484, 2, 0, 'F''lakh ghet! The shadow''s hunger cannot be sated!', 14, 0, 100, 0, 0, 18644, 'Erudax - Group 2'),
(40484, 3, 0, 'Come, suffering... Enter, chaos!', 14, 0, 100, 0, 0, 18646, 'Erudax - Group 3'),
(40484, 4, 0, '%s summons a |cFFFF0000Faceless Guardian|r!', 41, 0, 100, 0, 0, 0, 'Erudax - Group 4'),
(40484, 5, 0, '|TInterface\\Icons\\spell_shadow_sacrificialshield.blp:20|t%s begins to cast |cFF006EFD|Hspell:75809|h[Shield of Nightmares]|h|r on the |cFF006EFDFaceless Corruptor|r!', 41, 0, 100, 0, 0, 0, 'Erudax - Group 5'),
(40484, 6, 0, 'Flesh for the offering!', 14, 0, 100, 0, 0, 18640, 'Erudax - Group 6'),
(40484, 6, 1, 'Ahahaha!', 16, 0, 100, 0, 0, 18639, 'Erudax - Group 6'),
(40484, 7, 0, 'Ywaq maq oou; ywaq maq ssaggh. Yawq ma shg''fhn.', 14, 0, 100, 0, 0, 18641, 'Erudax - Group 7');

-- Heroic loot: two of the ten items of the Dungeon Journal and the Chaos Orb
DELETE FROM `creature_loot_template` WHERE `entry` = 48822;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(48822, 52078, 100, 1, 0, 1, 1),
(48822, 488220, 100, 1, 0, -488220, 2);

DELETE FROM `reference_loot_template` WHERE `entry` = 488220;
INSERT INTO `reference_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(488220, 56455, 0, 1, 1, 1, 1),
(488220, 56456, 0, 1, 1, 1, 1),
(488220, 56457, 0, 1, 1, 1, 1),
(488220, 56458, 0, 1, 1, 1, 1),
(488220, 56459, 0, 1, 1, 1, 1),
(488220, 56460, 0, 1, 1, 1, 1),
(488220, 56461, 0, 1, 1, 1, 1),
(488220, 56462, 0, 1, 1, 1, 1),
(488220, 56463, 0, 1, 1, 1, 1),
(488220, 56464, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 48822;
