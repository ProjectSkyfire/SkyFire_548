-- Summon Agatha in Silverpine Forest while the quest is open and script her.
DELETE FROM `spell_area` WHERE `spell` = 83982 AND `area` = 130 AND `quest_start` = 27097;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
(83982, 130, 27097, 0, 0, 0, 2, 1, 10, 11);
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_agatha_rise_forsaken' WHERE `entry` = 44951;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 44951 AND `source_type` = 0;
