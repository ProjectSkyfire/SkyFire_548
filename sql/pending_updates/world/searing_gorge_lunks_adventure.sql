-- Lunk's Adventure: Spider Rider (27959) and Cranky Little Dwarfs (27983) cannot be finished. Killing a Glassweb Spider
-- or a Dark Iron Steamsmith can summon Lunk (spells 88152 and 88291, already cast by the spider's script), who offers
-- the quest. The accepted quest summons a follower Lunk (88166 and 88292 through spell_area) who rides the weakened
-- creature and gives the credit (47279 and 47381). None of the four Lunk entries had SmartAI or speech, so the offer
-- never went away, the follower never moved and the credit was never given, and the Steamsmith had only its Steam Jet
-- row, without the death summon and the ride script.
-- Scripts and speech are as in Legends of Azeroth 5.4.8; the Steamsmith keeps its Steam Jet row. The accept row of
-- the second Lunk removes the aura of its own summon spell (88291), where the source names the first one (88152).

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (47280, 47281, 47332, 47333) AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (47280, 47281, 47332, 47333) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(47280, 0, 0, 1, 19, 0, 100, 1, 27959, 0, 0, 0, 0, 28, 88152, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Quest Accepted - Remove Summon Lunk Aura'),
(47280, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Quest Accepted - Despawn'),
(47281, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - Store Target'),
(47281, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - State Defensive'),
(47281, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - Set Run'),
(47281, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 29, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - Follow'),
(47281, 0, 4, 0, 38, 0, 100, 0, 1, 0, 0, 0, 0, 33, 47279, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 'Lunk - On Data Set 1 - Killcredit'),
(47281, 0, 5, 0, 20, 0, 100, 0, 27959, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Quest Reward - Despawn'),
(47332, 0, 0, 1, 19, 0, 100, 1, 27983, 0, 0, 0, 0, 28, 88291, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Quest Accepted - Remove Summon Lunk Aura'),
(47332, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Quest Accepted - Despawn'),
(47333, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - Store Target'),
(47333, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - State Defensive'),
(47333, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - Set Run'),
(47333, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 29, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Summon - Follow'),
(47333, 0, 4, 0, 38, 0, 100, 0, 1, 0, 0, 0, 0, 33, 47381, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 'Lunk - On Data Set 1 - Killcredit'),
(47333, 0, 5, 0, 20, 0, 100, 0, 27983, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lunk - On Quest Reward - Despawn');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 5840 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5840, 0, 0, 0, 6, 0, 50, 0, 0, 0, 0, 0, 0, 86, 88291, 2, 7, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On Death - Cross Cast Summon Lunk'),
(5840, 0, 1, 2, 2, 0, 100, 1, 0, 50, 0, 0, 0, 101, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On 0-50% HP - Set Home'),
(5840, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 86, 46598, 2, 19, 47333, 50, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On 0-50% HP - Cross Cast Ride Vehicle Hardcoded'),
(5840, 0, 3, 4, 27, 0, 100, 1, 0, 0, 0, 0, 0, 80, 5840000, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On Passenger Boarded - Run Script'),
(5840, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 18, 768, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On Passenger Boarded - Set Immune Flags'),
(5840, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On Passenger Boarded - Evade'),
(5840, 0, 6, 7, 28, 0, 100, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 47333, 50, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On Passenger Removed - Say Line 0'),
(5840, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - On Passenger Removed - Despawn'),
(5840, 0, 8, 0, 36, 0, 100, 0, 0, 0, 0, 0, 0, 19, 768, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - Corpse Removed - Remove Immune Flags'),
(5840, 0, 9, 0, 0, 0, 100, 0, 7000, 7000, 12000, 15000, 0, 11, 11983, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dark Iron Steamsmith - In Combat - Cast Steam Jet');

DELETE FROM `creature_text` WHERE `entry` IN (47281, 47333);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(47281, 0, 0, 'Lunk will ride you now!', 14, 0, 100, 0, 0, 0, ''),
(47281, 0, 1, 'Look out spider!  Here come Lunk!', 14, 0, 100, 0, 0, 0, ''),
(47281, 0, 2, 'Lunk ride spider now!', 14, 0, 100, 0, 0, 0, ''),
(47281, 0, 3, 'You hold still, spider!', 14, 0, 100, 0, 0, 0, ''),
(47281, 0, 4, 'Spider tummy time!', 14, 0, 100, 0, 0, 0, ''),
(47281, 1, 0, 'Spider left some venom on Lunk''s tummy.  You want?', 12, 0, 100, 0, 0, 0, ''),
(47281, 1, 1, 'I got some venom for you.', 12, 0, 100, 0, 0, 0, ''),
(47281, 1, 2, 'Lunk got you some venom with his tummy.', 12, 0, 100, 0, 0, 0, ''),
(47333, 0, 0, 'Here, I stealed this from little dwarf.', 12, 0, 100, 0, 0, 0, ''),
(47333, 0, 1, 'He will be sleepy for a while.  Lunk know.  Lunk do before.', 12, 0, 100, 0, 0, 0, ''),
(47333, 0, 2, 'Here, you can have dwarf''s things.', 12, 0, 100, 0, 0, 0, ''),
(47333, 0, 3, 'You take dwarf''s things.  No need to kill.', 12, 0, 100, 0, 0, 0, ''),
(47333, 0, 4, 'Sitting easier than killing.', 12, 0, 100, 0, 0, 0, ''),
(47333, 0, 5, 'Here you go.', 12, 0, 100, 0, 0, 0, '');
