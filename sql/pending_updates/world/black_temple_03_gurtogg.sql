-- Gurtogg Bloodboil: texts as TrinityCore has them (the babbling enrage is a sound the script plays), the Fel Geyser's
-- script name and the spell script bindings.
DELETE FROM `creature_text` WHERE `entry` IN (22948);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(22948, 0, 0, 'Horde will... crush you.', 14, 0, 100, 0, 0, 11432, 'bloodboil SOUND_AGGRO'),
(22948, 1, 0, 'Time to feast.', 14, 0, 100, 0, 0, 11433, 'bloodboil SAY_SLAY1'),
(22948, 1, 1, 'More! I want more!', 14, 0, 100, 0, 0, 11434, 'bloodboil SAY_SLAY2'),
(22948, 2, 0, 'Drink your blood. Eat your flesh.', 14, 0, 100, 0, 0, 11435, 'bloodboil SAY_SPECIAL1'),
(22948, 2, 1, 'I hunger.', 14, 0, 100, 0, 0, 11436, 'bloodboil SAY_SPECIAL2'),
(22948, 3, 0, 'I\'ll rip the meat from your bones!', 14, 0, 100, 0, 0, 11438, 'bloodboil SAY_ENRAGE');
UPDATE `creature_template` SET `ScriptName` = 'npc_fel_geyser' WHERE `entry` = 23254;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_gurtogg_bloodboil_bloodboil', 'spell_gurtogg_bloodboil_insignificance');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(42005, 'spell_gurtogg_bloodboil_bloodboil'),
(40618, 'spell_gurtogg_bloodboil_insignificance');
