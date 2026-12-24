-- Corla, Herald of Twilight: her script and the Twilight Zealots that kneel beside her (two, three on heroic), the beam that feeds the stacks of
-- Evolution, the evolution of a zealot or of a player, her texts and the achievement Arrested Development.
UPDATE `creature_template` SET `ScriptName` = 'boss_corla_herald_of_twilight' WHERE `entry` = 39679 AND `AIName` = '' AND `ScriptName` = '';
UPDATE `creature_template` SET `ScriptName` = 'npc_corla_twilight_zealot' WHERE `entry` = 50284 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `spell_script_names` WHERE `spell_id` IN (75676, 75697, 76524);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(75676, 'spell_corla_nether_beam'),
(75697, 'spell_corla_evolution'),
(76524, 'spell_corla_grievous_whirl');

-- Evolution is cast on the zealots, Drain Essence and the beam use the invisible stalkers of the room
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` IN (75610, 75645, 75677);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 75610, 0, 0, 31, 0, 3, 50284, 0, 0, 0, 0, '', 'Evolution targets Twilight Zealot'),
(13, 1, 75645, 0, 0, 31, 0, 3, 39842, 0, 0, 0, 0, '', 'Drain Essence targets Invisible Stalker'),
(13, 1, 75677, 0, 0, 31, 0, 3, 39842, 0, 0, 0, 0, '', 'Nether Beam - Target Invisible Stalker');

DELETE FROM `creature_text` WHERE `entry` = 39679;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39679, 0, 0, 'HERETICS! You will suffer for this interruption!', 14, 0, 100, 0, 0, 18589, 'Corla, Herald of Twilight - Aggro'),
(39679, 1, 0, 'There is only one true path of enlightenment! DEATH!', 14, 0, 100, 0, 0, 18590, 'Corla, Herald of Twilight - Killing a player'),
(39679, 2, 0, 'Bask in his power! Rise as an agent of the master''s rage!', 14, 0, 100, 0, 0, 18592, 'Corla, Herald of Twilight - Evolved Zealot'),
(39679, 3, 0, 'For the master I''d die a thousand times... A thousan...', 14, 0, 100, 0, 0, 18594, 'Corla, Herald of Twilight - Death'),
(39679, 4, 0, 'A Twilight Zealot has evolved!', 41, 0, 100, 0, 0, 0, 'Corla, Herald of Twilight - Evolved Zealot emote');

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` = 15944 AND `type` IN (0, 11);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(15944, 11, 0, 0, 'achievement_arrested_development');
