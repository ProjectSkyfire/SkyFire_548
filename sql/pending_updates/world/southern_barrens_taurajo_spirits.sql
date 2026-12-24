-- Honoring the Dead: the totem summons each spirit on its body and credits the player.
-- The removed guids 8330608 to 8330611 are the permanent copies of Krulmoo's, Dranh's, Yonada's and Omusa's spirits, which only exist for a moment after the totem is used.
UPDATE `creature_template` SET `unit_flags` = 768, `unit_flags2` = 2048, `dynamicflags` = 0
WHERE `entry` IN (3703, 5944, 6387, 8016, 10378, 38554);
DELETE FROM `creature_template_addon` WHERE `entry` IN (3703, 5944, 6387, 8016, 10378, 38554, 37747, 37756, 37758, 37759);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(3703, 0, 0, 0, 1, 0, '29266'),
(5944, 0, 0, 0, 1, 0, '29266'),
(6387, 0, 0, 0, 1, 0, '29266'),
(8016, 0, 0, 0, 1, 0, '29266'),
(10378, 0, 0, 0, 1, 0, '29266'),
(38554, 0, 0, 7, 1, 0, NULL),
(37747, 0, 0, 0, 1, 0, '22650'),
(37756, 0, 0, 0, 1, 0, '22650'),
(37758, 0, 0, 0, 1, 431, '22650'),
(37759, 0, 0, 0, 1, 0, '22650');
DELETE FROM `creature` WHERE `guid` IN (8330608, 8330609, 8330610, 8330611);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3703, 5944, 6387, 37747, 37756, 37758, 37759);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 70476;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 70476, 0, 0, 31, 0, 3, 3703, 0, 0, 0, 0, '', 'Funerary Totem targets Krulmoo Fullmoon'),
(13, 1, 70476, 0, 1, 31, 0, 3, 5944, 0, 0, 0, 0, '', 'Funerary Totem targets Yonada'),
(13, 1, 70476, 0, 2, 31, 0, 3, 6387, 0, 0, 0, 0, '', 'Funerary Totem targets Dranh'),
(13, 1, 70476, 0, 3, 31, 0, 3, 10378, 0, 0, 0, 0, '', 'Funerary Totem targets Omusa Thunderhorn');
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (3703, 5944, 6387, 37747, 37756, 37758, 37759);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 10378 AND `id` >= 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3703, 0, 0, 1, 8, 0, 100, 0, 70476, 0, 15000, 15000, 0, 12, 37747, 3, 16000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Krulmoo Fullmoon - On Spell Hit Funerary Totem - Summon Krulmoo''s Spirit'),
(3703, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 37747, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Krulmoo Fullmoon - On Spell Hit Funerary Totem - Credit Krulmoo Eulogized'),
(5944, 0, 0, 1, 8, 0, 100, 0, 70476, 0, 15000, 15000, 0, 12, 37758, 3, 16000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Yonada - On Spell Hit Funerary Totem - Summon Yonada''s Spirit'),
(5944, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 37758, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Yonada - On Spell Hit Funerary Totem - Credit Yonada Eulogized'),
(6387, 0, 0, 1, 8, 0, 100, 0, 70476, 0, 15000, 15000, 0, 12, 37756, 3, 16000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dranh - On Spell Hit Funerary Totem - Summon Dranh''s Spirit'),
(6387, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 37756, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dranh - On Spell Hit Funerary Totem - Credit Dranh Eulogized'),
(10378, 0, 3, 4, 8, 0, 100, 0, 70476, 0, 15000, 15000, 0, 12, 37759, 3, 22000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Omusa Thunderhorn - On Spell Hit Funerary Totem - Summon Omusa''s Spirit'),
(10378, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 33, 37759, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Omusa Thunderhorn - On Spell Hit Funerary Totem - Credit Omusa Eulogized'),
(37747, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Krulmoo''s Spirit - On Just Summoned - Say Line 0'),
(37756, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dranh''s Spirit - On Just Summoned - Say Line 0'),
(37756, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 5, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dranh''s Spirit - On Just Summoned - Bow'),
(37758, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Yonada''s Spirit - On Just Summoned - Say Line 0'),
(37759, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Omusa''s Spirit - On Just Summoned - Say Line 0'),
(37759, 0, 1, 2, 1, 0, 100, 1, 9000, 9000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Omusa''s Spirit - Out of Combat 9 s after summon - Say Line 1'),
(37759, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 43, 0, 6851, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Omusa''s Spirit - Out of Combat 9 s after summon - Mount Wyvern');
DELETE FROM `creature_text` WHERE `entry` IN (37747, 37756, 37758, 37759);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(37747, 0, 0, 'I ran to wake up the others when the attack hit. Were they able to escape? I tried to fight off the soldiers with a skinning knife...', 12, 0, 100, 0, 0, 0, 'Krulmoo''s Spirit'),
(37756, 0, 0, 'I can feel the embrace now of all living things, the Earthmother''s eternal peace. Thank you.', 12, 0, 100, 0, 0, 0, 'Dranh''s Spirit'),
(37758, 0, 0, 'Alliance - they''ve surrounded the camp! What are they doing here? Why are they attacking Taurajo? Get the children - run! RUN!', 12, 0, 100, 0, 0, 0, 'Yonada''s Spirit'),
(37759, 0, 0, 'No, stay with the others. Escort them north, away from the fighting. I will stay here with the wyverns and cover your escape. Go!', 12, 0, 100, 0, 0, 0, 'Omusa''s Spirit'),
(37759, 1, 0, '...wait, it is over? I''ve been run through ... Ah. Of course. I understand now. I am expected elsewhere.', 12, 0, 100, 0, 0, 0, 'Omusa''s Spirit');
