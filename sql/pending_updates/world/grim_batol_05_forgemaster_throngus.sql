-- Forgemaster Throngus: his script, the Cave In Stalkers and Fire Patches of the fight, the spell scripts, his texts and the heroic loot (the
-- heroic copy had no loot table. During the Personal Phalanx five of the Twilight Archers shoot a flaming arrow at a random player every five seconds
-- (three on heroic), and the shield faces a random player every ten seconds.
UPDATE `creature_template` SET `ScriptName` = 'boss_forgemaster_throngus' WHERE `entry` = 40177;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 3, `faction_A` = 7, `faction_H` = 7, `unit_flags` = 33554432, `flags_extra` = 128 WHERE `entry` = 48711;

-- The Cave In Stalker hurts everyone within five yards each second, the Fire Patch of the heroic Encumbered does the same with fire
DELETE FROM `creature_template_addon` WHERE `entry` IN (40228, 48711);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(40228, 0, 0, 0, 0, 0, '74990'),
(48711, 0, 0, 0, 0, 0, '90752');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (74984, 75000, 74908, 74914, 74944, 74945, 74981, 75007, 75056) AND `ScriptName` IN
('spell_throngus_mighty_stomp', 'spell_throngus_pick_weapon', 'spell_throngus_personal_phalanx', 'spell_throngus_personal_phalanx_aoe', 'spell_throngus_flaming_arrow',
'spell_throngus_flame_arrow_barrage', 'spell_throngus_burning_dual_blades', 'spell_throngus_encumbered', 'spell_throngus_impaling_slam');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(74984, 'spell_throngus_mighty_stomp'),
(75000, 'spell_throngus_pick_weapon'),
(74908, 'spell_throngus_personal_phalanx'),
(74914, 'spell_throngus_personal_phalanx_aoe'),
(74944, 'spell_throngus_flaming_arrow'),
(74945, 'spell_throngus_flame_arrow_barrage'),
(74981, 'spell_throngus_burning_dual_blades'),
(75007, 'spell_throngus_encumbered'),
(75056, 'spell_throngus_impaling_slam');

-- The barrage goes out to the Twilight Archers, the shield's fixate effect to the stalker under the player
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (74945, 75071) AND `SourceGroup` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 74945, 0, 0, 31, 0, 3, 40197, 0, 0, 0, 0, '', 'Flame Arrow Barrage - Target Twilight Archer'),
(13, 1, 75071, 0, 0, 31, 0, 3, 40255, 0, 0, 0, 0, '', 'Fixate Effect - Target Fixate Stalker');

DELETE FROM `creature_text` WHERE `entry` IN (40177);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40177, 0, 0, 'NO! Throngus get whipped again if he no finish!', 14, 0, 100, 0, 0, 18943, 'Forgemaster Throngus - Group 0'),
(40177, 1, 0, 'You not get through defenses!', 14, 0, 100, 0, 0, 18947, 'Forgemaster Throngus - Group 1'),
(40177, 2, 0, 'Oh, this gonna HURT!', 14, 0, 100, 53, 0, 18949, 'Forgemaster Throngus - Group 2'),
(40177, 3, 0, 'Throngus SLICE you up!', 14, 0, 100, 0, 0, 18948, 'Forgemaster Throngus - Group 3'),
(40177, 4, 0, '|TInterface\\Icons\\inv_shield_76.blp:20|t%s equips his |cFFFF0000Shield|r and gains |cFFFF0000|Hspell:74908|h[Personal Phalanx]|h|r!', 41, 0, 100, 0, 0, 0, 'Forgemaster Throngus - Group 4'),
(40177, 5, 0, '|TInterface\\Icons\\inv_mace_15.blp:20|t%s equips his |cFFFF0000Mace|r and is |cFFFF0000|Hspell:75007|h[Encumbered]|h|r!', 41, 0, 100, 53, 0, 0, 'Forgemaster Throngus - Group 5'),
(40177, 6, 0, '|TInterface\\Icons\\ability_dualwield.blp:20|t%s equips his |cFFFF0000Swords|r and gains |cFFFF0000|Hspell:74981|h[Dual Blades]|h|r!', 41, 0, 100, 0, 0, 0, 'Forgemaster Throngus - Group 6'),
(40177, 7, 0, '$n is impaled!', 41, 0, 100, 0, 0, 0, 'Forgemaster Throngus - Group 7'),
(40177, 8, 0, 'Throngus use your corpse on body. Somewhere...', 14, 0, 100, 0, 0, 18944, 'Forgemaster Throngus - Group 8'),
(40177, 8, 1, 'You break easy!', 14, 0, 100, 0, 0, 18945, 'Forgemaster Throngus - Group 8'),
(40177, 9, 0, 'Death... Good choice. Not best choice maybe, but better than fail and live.', 14, 0, 100, 0, 0, 18946, 'Forgemaster Throngus - Group 9');

-- Heroic loot: one of the five items of the Dungeon Journal
DELETE FROM `creature_loot_template` WHERE `entry` = 48702;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(48702, 56445, 0, 1, 1, 1, 1),
(48702, 56446, 0, 1, 1, 1, 1),
(48702, 56447, 0, 1, 1, 1, 1),
(48702, 56448, 0, 1, 1, 1, 1),
(48702, 56449, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` = 48702;
