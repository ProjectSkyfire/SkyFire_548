-- Naj'entus and Supremus texts as TrinityCore has them: both enrage lines share one group and the death line follows,
-- as the script expects.
DELETE FROM `creature_text` WHERE `entry` IN (22887, 22898);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(22887, 0, 0, 'You will die in the name of Lady Vashj!', 14, 0, 100, 0, 0, 11450, 'najentus SAY_AGGRO'),
(22887, 1, 0, 'Stick around...', 14, 0, 100, 0, 0, 11451, 'najentus SAY_NEEDLE1'),
(22887, 1, 1, 'I\'ll deal with you later.', 14, 0, 100, 0, 0, 11452, 'najentus SAY_NEEDLE2'),
(22887, 2, 0, 'Your success was short-lived!', 14, 0, 100, 0, 0, 11455, 'najentus SAY_SLAY1'),
(22887, 2, 1, 'Time for you to go.', 14, 0, 100, 0, 0, 11456, 'najentus SAY_SLAY2'),
(22887, 3, 0, 'Be\'lanen dalorai!', 14, 0, 100, 0, 0, 11453, 'najentus SAY_SPECIAL1'),
(22887, 3, 1, 'Blood... will... flow!', 14, 0, 100, 0, 0, 11454, 'najentus SAY_SPECIAL2'),
(22887, 4, 0, 'Bal, lamer zhita!', 14, 0, 100, 0, 0, 11457, 'najentus SAY_ENRAGE1'),
(22887, 4, 1, 'My patience has run out! Die! Die!', 14, 0, 100, 0, 0, 11458, 'High Warlord Naj\'entus SAY_ENRAGE2'),
(22887, 5, 0, 'Lord Illidan will... crush you!', 14, 0, 100, 0, 0, 11459, 'High Warlord Naj\'entus SAY_DEATH'),
(22898, 0, 0, 'Supremus acquires a new target!', 41, 0, 100, 0, 0, 0, 'supremus EMOTE_NEW_TARGET'),
(22898, 1, 0, 'Supremus punches the ground in anger!', 41, 0, 100, 0, 0, 0, 'supremus EMOTE_PUNCH_GROUND'),
(22898, 2, 0, 'The ground begins to crack open!', 41, 0, 100, 0, 0, 0, 'supremus EMOTE_GROUND_CRACK');

-- Needle Spine's explosion is cast by its spell script now.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 39835;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_najentus_needle_spine', 'spell_najentus_needle_spine_explosion');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(39992, 'spell_najentus_needle_spine'),
(39835, 'spell_najentus_needle_spine_explosion');

-- Supremus: the Molten Flame stalker's script name, and the Volcano is not selectable.
UPDATE `creature_template` SET `ScriptName` = 'npc_molten_flame' WHERE `entry` = 23095;
UPDATE `creature_template` SET `unit_flags` = (`unit_flags` | 33554432) & ~2, `speed_run` = 1.28968279702 WHERE `entry` = 23085;

-- The Supremus Volcano could be attacked
UPDATE `creature_template` SET `faction_A` = 35, `faction_H` = 35 WHERE `entry` = 23085;
