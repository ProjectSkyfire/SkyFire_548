-- Shade of Akama: Akama's and the Ashtongue Broken's texts as TrinityCore has them, the Broken's script, Akama's gossip
-- flag (the script sets it while the encounter is not done), the soul channel bindings and the soul retrieve channel targets.
DELETE FROM `creature_text` WHERE `entry` IN (23191, 23319);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(23191, 0, 0, 'Broken of the Ashtongue tribe, your leader speaks!', 14, 0, 100, 0, 0, 0, 'Akama SAY_BROKEN_FREE_0'),
(23191, 1, 0, 'The Betrayer no longer holds sway over us.  His dark magic over the Ashtongue soul has been destroyed!', 14, 0, 100, 0, 0, 0, 'Akama SAY_BROKEN_FREE_1'),
(23191, 2, 0, 'Come out from the shadows!  I\'ve returned to lead you against our true enemy!  Shed your chains and raise your weapons against your Illidari masters!', 14, 0, 100, 0, 0, 0, 'Akama SAY_BROKEN_FREE_2'),
(23191, 3, 0, 'I will not last much longer!', 14, 0, 100, 0, 0, 11385, 'Akama SAY_LOW_HEALTH'),
(23191, 4, 0, 'No! Not yet!', 14, 0, 100, 0, 0, 11386, 'Akama SAY_DEAD'),
(23319, 0, 0, 'Hail our leader!  Hail Akama!', 14, 0, 100, 0, 0, 0, 'akama shade broken SAY_BROKEN_FREE_01'),
(23319, 1, 0, 'Hail Akama!', 14, 0, 100, 0, 0, 0, 'akama shade broken SAY_BROKEN_FREE_02');
UPDATE `creature_template` SET `ScriptName` = 'npc_ashtongue_broken' WHERE `entry` = 23319;
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 23191;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_shade_soul_channel_serverside', 'spell_shade_soul_channel');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(40401, 'spell_shade_soul_channel_serverside'),
(40520, 'spell_shade_soul_channel');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 40902;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 40902, 0, 1, 31, 0, 3, 22841, 0, 0, 0, 0, '', 'Akama Soul Retrieve Channel - Effect 1 hits Shade of Akama'),
(13, 4, 40902, 0, 2, 31, 0, 3, 23351, 0, 0, 0, 0, '', 'Akama Soul Retrieve Channel - Effect 2 hits Trigger');

-- The Shade's run speed was 0.008, so he could not move toward Akama
UPDATE `creature_template` SET `speed_run` = 0.571429 WHERE `entry` = 22841;
