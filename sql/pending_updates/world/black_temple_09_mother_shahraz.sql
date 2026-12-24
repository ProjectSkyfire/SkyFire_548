-- Mother Shahraz: texts as TrinityCore has them, with the frenzy and berserk emotes the script uses, and the spell script
-- bindings.
DELETE FROM `creature_text` WHERE `entry` IN (22947);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(22947, 0, 0, 'You play, you pay.', 14, 0, 100, 0, 0, 11501, 'shahraz SAY_TAUNT1'),
(22947, 0, 1, 'I\'m not impressed.', 14, 0, 100, 0, 0, 11502, 'shahraz SAY_TAUNT2'),
(22947, 0, 2, 'Enjoying yourselves?', 14, 0, 100, 0, 0, 11503, 'shahraz SAY_TAUNT3'),
(22947, 1, 0, 'So... business or pleasure?', 14, 0, 100, 0, 0, 11504, 'shahraz SAY_AGGRO'),
(22947, 2, 0, 'You seem a little tense...', 14, 0, 100, 0, 0, 11505, 'shahraz SAY_SPELL1'),
(22947, 2, 1, 'Don\'t be shy.', 14, 0, 100, 0, 0, 11506, 'shahraz SAY_SPELL2'),
(22947, 2, 2, 'I\'m all... yours.', 14, 0, 100, 0, 0, 11507, 'shahraz SAY_SPELL3'),
(22947, 3, 0, 'Easy come, easy go.', 14, 0, 100, 0, 0, 11508, 'shahraz SAY_SLAY1'),
(22947, 3, 1, 'So much for a happy ending.', 14, 0, 100, 0, 0, 11509, 'shahraz SAY_SLAY2'),
(22947, 4, 0, 'Stop toying with my emotions!', 14, 0, 100, 0, 0, 11510, 'shahraz SAY_ENRAGE'),
(22947, 5, 0, 'I wasn\'t finished.', 14, 0, 100, 0, 0, 11511, 'shahraz SAY_DEATH'),
(22947, 6, 0, '%s goes into a frenzy!', 41, 0, 100, 0, 0, 0, 'shahraz EMOTE_ENRAGE'),
(22947, 7, 0, '%s goes into a berserker rage!', 16, 0, 100, 0, 0, 0, 'shahraz EMOTE_BERSERK');
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_mother_shahraz_fatal_attraction', 'spell_mother_shahraz_fatal_attraction_link', 'spell_mother_shahraz_saber_lash', 'spell_mother_shahraz_generic_periodic', 'spell_mother_shahraz_random_periodic');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(40869, 'spell_mother_shahraz_fatal_attraction'),
(40870, 'spell_mother_shahraz_fatal_attraction_link'),
(40816, 'spell_mother_shahraz_saber_lash'),
(40862, 'spell_mother_shahraz_generic_periodic'),
(40863, 'spell_mother_shahraz_generic_periodic'),
(40865, 'spell_mother_shahraz_generic_periodic'),
(40866, 'spell_mother_shahraz_generic_periodic'),
(40867, 'spell_mother_shahraz_random_periodic');
