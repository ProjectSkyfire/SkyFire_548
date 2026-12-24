-- Illidan Stormrage: texts for Illidan, Akama, Maiev and the spirits of Udalo and Olum as TrinityCore has them, the
-- script names of the encounter's creatures, Akama's flags (the script sets them), the spell script bindings, and the
-- spell targets. Remove Parasitic Shadowfiends (41923) is not in this client and is done in the script.
DELETE FROM `creature_text` WHERE `entry` IN (22917, 23089, 23197, 23410, 23411);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(22917, 0, 0, 'Come, my minions. Deal with this traitor as he deserves!', 14, 0, 100, 0, 0, 11465, 'Illidan SAY_ILLIDAN_MINION'),
(22917, 1, 0, 'Who shall be next to taste my blades?', 14, 0, 100, 0, 0, 11473, 'Illidan SAY_ILLIDAN_KILL'),
(22917, 1, 1, 'This is too easy!', 14, 0, 100, 0, 0, 11472, 'Illidan SAY_ILLIDAN_KILL'),
(22917, 2, 0, 'I will not be touched by rabble such as you!', 14, 0, 100, 0, 0, 11479, 'Illidan SAY_ILLIDAN_TAKEOFF'),
(22917, 3, 0, 'Behold the Flames of Azzinoth!', 14, 0, 100, 0, 0, 11480, 'Illidan SAY_ILLIDAN_SUMMONFLAMES'),
(22917, 4, 0, 'Stare into the eyes of the Betrayer!', 14, 0, 100, 0, 0, 11481, 'Illidan SAY_ILLIDAN_EYE_BLAST'),
(22917, 5, 0, 'Behold the power... of the demon within!', 14, 0, 100, 0, 0, 11475, 'Illidan SAY_ILLIDAN_MORPH'),
(22917, 6, 0, 'You\'ve wasted too much time, mortals. Now you shall fall.', 14, 0, 100, 0, 0, 11474, 'Illidan SAY_ILLIDAN_ENRAGE'),
(22917, 7, 0, 'Feel the hatred of ten thousand years!', 14, 0, 100, 0, 0, 11467, 'Illidan SAY_ILLIDAN_TAUNT'),
(22917, 7, 1, 'Give in to your fear!', 14, 0, 100, 0, 0, 11468, 'Illidan SAY_ILLIDAN_TAUNT'),
(22917, 7, 2, 'You know nothing of power!', 14, 0, 100, 0, 0, 11469, 'Illidan SAY_ILLIDAN_TAUNT'),
(22917, 7, 3, 'Such... arrogance!', 14, 0, 100, 0, 0, 11471, 'Illidan SAY_ILLIDAN_TAUNT'),
(22917, 8, 0, 'Akama. Your duplicity is hardly surprising. I should have slaughtered you and your malformed brethren long ago.', 14, 0, 100, 6, 0, 11463, 'Illidan SAY_ILLIDAN_DUPLICITY'),
(22917, 9, 0, 'Boldly said. But I remain... unconvinced.', 14, 0, 100, 6, 0, 11464, 'Illidan SAY_ILLIDAN_UNCONVINCED'),
(22917, 10, 0, 'You are not prepared!', 14, 0, 100, 406, 0, 11466, 'Illidan SAY_ILLIDAN_PREPARED'),
(22917, 11, 0, 'Is this it, mortals? Is this all the fury you can muster?', 14, 0, 100, 0, 0, 11476, 'Illidan SAY_ILLIDAN_SHADOW_PRISON'),
(22917, 12, 0, 'Maiev... How is it even possible?', 14, 0, 100, 1, 0, 11477, 'Illidan SAY_ILLIDAN_CONFRONT_MAIEV'),
(22917, 13, 0, 'Feel the hatred of ten thousand years!', 14, 0, 100, 0, 0, 11470, 'Illidan SAY_ILLIDAN_FRENZY'),
(22917, 14, 0, 'You have won... Maiev. But the huntress... is nothing without the hunt. You... are nothing... without me.', 14, 0, 100, 0, 0, 11478, 'Illidan SAY_ILLIDAN_DEFEATED'),
(23089, 0, 0, 'This door is all that stands between us and the Betrayer.  Stand aside, friends.', 12, 0, 100, 1, 0, 0, 'SAY_AKAMA_DOOR'),
(23089, 1, 0, 'I cannot do this alone...', 12, 0, 100, 274, 0, 0, 'SAY_AKAMA_ALONE'),
(23089, 2, 0, 'I thank you for your aid, brothers.  Our people will be redeemed!', 12, 0, 100, 66, 0, 0, 'SAY_AKAMA_SALUTE'),
(23089, 3, 0, 'Be wary, friends. The Betrayer meditates in the court just beyond.', 12, 0, 100, 0, 0, 11388, 'SAY_AKAMA_BETRAYER'),
(23089, 4, 0, 'We\'ve come to end your reign, Illidan. My people, and all of Outland, shall be free!', 14, 0, 100, 25, 0, 11389, 'SAY_AKAMA_FREE'),
(23089, 5, 0, 'The time has come! The moment is at hand!', 14, 0, 100, 22, 0, 11380, 'SAY_AKAMA_TIME_HAS_COME'),
(23089, 6, 0, 'I will deal with these mongrels! Strike now, friends! Strike at the Betrayer!', 14, 0, 100, 22, 0, 11390, 'SAY_AKAMA_MINIONS'),
(23089, 7, 0, 'The Light will bless these dismal halls once again.... I swear it.', 14, 0, 100, 1, 0, 11387, 'SAY_AKAMA_LIGHT'),
(23089, 8, 0, 'Let us finish what we\'ve started.  I will lead you to Illidan\'s abode once you\'ve recovered your strength.', 12, 0, 100, 1, 0, 0, 'SAY_AKAMA_FINISH'),
(23197, 0, 0, 'That is for Naisha!', 14, 0, 100, 0, 0, 11493, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_TAUNT'),
(23197, 0, 1, 'Bleed as I have bled!', 14, 0, 100, 0, 0, 11494, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_TAUNT'),
(23197, 0, 3, 'Meet your end, demon!', 14, 0, 100, 0, 0, 11500, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_TAUNT'),
(23197, 1, 0, 'Their fury pales before mine, Illidan. We have some unsettled business between us.', 14, 0, 100, 6, 0, 11491, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_APPEAR'),
(23197, 2, 0, 'My long hunt is finally over. Today, Justice will be done!', 14, 0, 100, 5, 0, 11492, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_JUSTICE'),
(23197, 3, 0, 'There shall be no prison for you this time!', 14, 0, 100, 0, 0, 11495, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_TRAP'),
(23197, 4, 0, '%s falls to the floor.', 16, 0, 100, 0, 0, 0, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_DOWN'),
(23197, 5, 0, 'It is finished. You are beaten.', 14, 0, 100, 0, 0, 11496, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_FINISHED'),
(23197, 6, 0, 'He\'s right. I feel nothing... I am... nothing.', 14, 0, 100, 0, 0, 11497, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_OUTRO'),
(23197, 7, 0, 'Farewell, champions.', 14, 0, 100, 0, 0, 11498, 'Maiev Shadowsong SAY_MAIEV_SHADOWSONG_FAREWELL'),
(23410, 0, 0, 'You are not alone, Akama.', 12, 0, 100, 0, 0, 0, 'SAY_SPIRIT_ALONE'),
(23411, 0, 0, 'Your people will always be with you!', 12, 0, 100, 0, 0, 0, 'SAY_SPIRIT_ALONE');
UPDATE `creature_template` SET `ScriptName` = 'npc_illidan_generic_fire' WHERE `entry` IN (23069, 23259, 23336);
UPDATE `creature_template` SET `ScriptName` = 'npc_illidan_db_target' WHERE `entry` = 23070;
UPDATE `creature_template` SET `ScriptName` = 'npc_maiev' WHERE `entry` = 23197;
UPDATE `creature_template` SET `ScriptName` = 'npc_illidari_elite' WHERE `entry` = 23226;
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 23089;
-- The cage trap trigger creature does the trap's work; the object itself has no script, as in TrinityCore.
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` = 185916;
-- The shadowfiends are summoned by the Parasitic Shadowfiend aura script now.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (-41914, -41917) AND `spell_effect` = 41915;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_illidan_agonizing_flames', 'spell_illidan_akama_door_channel', 'spell_illidan_akama_teleport', 'spell_illidan_cage_teleport', 'spell_illidan_cage_trap', 'spell_illidan_caged', 'spell_illidan_demon_transform1', 'spell_illidan_demon_transform2', 'spell_illidan_despawn_akama', 'spell_illidan_draw_soul', 'spell_illidan_eye_blast', 'spell_illidan_find_target', 'spell_illidan_flame_blast', 'spell_illidan_flame_burst', 'spell_illidan_parasitic_shadowfiend', 'spell_illidan_parasitic_shadowfiend_proc', 'spell_illidan_return_glaives', 'spell_illidan_tear_of_azzinoth_channel', 'spell_illidan_throw_warglaive', 'spell_maiev_down');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(40834, 'spell_illidan_agonizing_flames'),
(41268, 'spell_illidan_akama_door_channel'),
(41077, 'spell_illidan_akama_teleport'),
(40693, 'spell_illidan_cage_teleport'),
(40761, 'spell_illidan_cage_trap'),
(40760, 'spell_illidan_caged'),
(40511, 'spell_illidan_demon_transform1'),
(40398, 'spell_illidan_demon_transform2'),
(41242, 'spell_illidan_despawn_akama'),
(40904, 'spell_illidan_draw_soul'),
(39908, 'spell_illidan_eye_blast'),
(41081, 'spell_illidan_find_target'),
(40631, 'spell_illidan_flame_blast'),
(41126, 'spell_illidan_flame_burst'),
(41914, 'spell_illidan_parasitic_shadowfiend'),
(41917, 'spell_illidan_parasitic_shadowfiend'),
(41913, 'spell_illidan_parasitic_shadowfiend_proc'),
(39873, 'spell_illidan_return_glaives'),
(39857, 'spell_illidan_tear_of_azzinoth_channel'),
(39635, 'spell_illidan_throw_warglaive'),
(39849, 'spell_illidan_throw_warglaive'),
(40409, 'spell_maiev_down');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (39635, 39849, 40647, 40693, 40761);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 39635, 0, 0, 31, 0, 3, 23448, 52502, 0, 0, 0, '', 'Throw Glaive - Effect 0 hits one Glaive Target'),
(13, 1, 39849, 0, 0, 31, 0, 3, 23448, 52503, 0, 0, 0, '', 'Throw Glaive - Effect 0 hits the other Glaive Target'),
(13, 4, 40647, 0, 0, 31, 0, 3, 23089, 0, 0, 0, 0, '', 'Shadow Prison - Effect 2 hits Akama'),
(13, 1, 40693, 0, 0, 31, 0, 3, 23197, 0, 0, 0, 0, '', 'Cage Trap - Effect 0 hits Maiev Shadowsong'),
(13, 1, 40761, 0, 0, 31, 0, 3, 22917, 0, 0, 0, 0, '', 'Cage Trap (Illidan) - Effect 0 hits Illidan Stormrage');

-- Akama showed both of his options at once
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = 8713;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 8713, 10835, 0, 0, 13, 0, 10, 2, 0, 0, 0, 0, '', 'Show Gossip if Akama is in Waiting Fight State'),
(14, 8713, 10960, 0, 0, 13, 0, 10, 1, 0, 0, 0, 0, '', 'Show Gossip if Akama is in Intro State'),
(15, 8713, 0, 0, 0, 13, 0, 10, 1, 0, 0, 0, 0, '', 'Show Option if Akama in Intro State'),
(15, 8713, 1, 0, 0, 13, 0, 10, 2, 0, 0, 0, 0, '', 'Show Option if Akama is in Waiting Fight State');

-- The music controller the Illidan script looks for did not exist
DELETE FROM `gameobject_template` WHERE `entry` = 185966;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `AIName`, `ScriptName`, `WDBVerified`) VALUES
(185966, 5, 3972, 'Illidan Music Controller', '', '', '', 0, 0, 1, 0, 0, 1, 1, 0, 0, -1, '', '', 12340);
DELETE FROM `gameobject` WHERE `guid` = 911300;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(911300, 185966, 564, 16, 0, 0, 706.406, 302.182, 353.744, 0.157961, 0, 0, 0.588741, 0.808322, 7200, 0, 1);
