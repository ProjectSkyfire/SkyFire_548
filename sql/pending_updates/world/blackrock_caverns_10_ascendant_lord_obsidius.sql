-- Ascendant Lord Obsidius: his script, the Shadows of Obsidius that he trades places with at 69% and 34% health, their absorb, the twitching that turns
-- them on whoever hits them, the Crepuscular Veil and his texts.
UPDATE `creature_template` SET `ScriptName` = 'boss_ascendant_lord_obsidius' WHERE `entry` = 39705 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `spell_script_names` WHERE `spell_id` IN (76164, 76167, 76189, 76196, 76200, 76242);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76164, 'spell_obsidius_shadow_of_obsidius'),
(76167, 'spell_obsidius_twitchy'),
(76189, 'spell_obsidius_crepuscular_veil'),
(76196, 'spell_obsidius_transformation'),
(76200, 'spell_obsidius_transformation_scale'),
(76242, 'spell_obsidius_transformation_not_selectable');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` IN (76196);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 76196, 0, 0, 31, 0, 3, 40817, 0, 0, 0, 0, '', 'Transformation - Target Shadow of Obsidius');

DELETE FROM `creature_text` WHERE `entry` = 39705;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39705, 0, 0, 'You come seeking answers? Then have them! Look upon your answer to living!', 14, 0, 100, 0, 0, 18899, 'Ascendant Lord Obsidius - Aggro'),
(39705, 1, 0, 'Your kind has no place in the master''s world.', 14, 0, 100, 0, 0, 18900, 'Ascendant Lord Obsidius - Killing a player'),
(39705, 2, 0, 'Earth can be shaped, molded... You cannot! You are useless!', 14, 0, 100, 0, 0, 18901, 'Ascendant Lord Obsidius - Switching shadows'),
(39705, 3, 0, 'I cannot be destroyed... Only... de... layed...', 14, 0, 100, 0, 0, 18902, 'Ascendant Lord Obsidius - Death'),
(39705, 4, 0, '%s prepares to trade places with one of his shadows!', 41, 0, 100, 0, 0, 0, 'Ascendant Lord Obsidius - Switching shadows emote');
