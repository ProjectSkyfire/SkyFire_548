-- Erunak Stonespeaker and Mindbender Ghur'sha: the scripts, the Earth Shards and Mind Fog helpers, the texts and the loot.
-- Ghur'sha rides in Erunak's head until half of Erunak's health is gone (the vehicle seat is part of the base data).
UPDATE `creature_template` SET `ScriptName` = 'boss_erunak_stonespeaker' WHERE `entry` = 40825;
UPDATE `creature_template` SET `ScriptName` = 'boss_mindbender_ghursha' WHERE `entry` = 40788;
UPDATE `creature_template` SET `ScriptName` = 'npc_erunak_earth_shards' WHERE `entry` = 45469;
UPDATE `creature_template` SET `ScriptName` = 'npc_ghursha_mind_fog' WHERE `entry` = 40861;

DELETE FROM `creature_text` WHERE `entry` IN (40825, 40788);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40788, 0, 0, 'A new host must be found.', 14, 0, 100, 0, 0, 18860, 'Mindbender Ghur''sha to Erunak Stonespeaker'),
(40788, 1, 0, 'Is. This. Reality?', 14, 0, 100, 0, 0, 18867, 'Mindbender Ghur''sha'),
(40788, 2, 0, 'They are outside the cycle...', 14, 0, 100, 0, 0, 18863, 'Mindbender Ghur''sha to Player'),
(40788, 3, 0, 'There is only Ghur''sha.', 14, 0, 100, 0, 0, 18864, 'VO_TT_Mindbender_Event05'),
(40788, 3, 1, 'Give in...', 14, 0, 100, 0, 0, 18865, 'VO_TT_Mindbender_Event06'),
(40788, 3, 2, 'Who are your allies?', 14, 0, 100, 0, 0, 18866, 'VO_TT_Mindbender_Event07'),
(40788, 4, 0, 'Is. This. Reality?', 14, 0, 100, 0, 0, 18867, 'VO_TT_Mindbender_Event08'),
(40825, 0, 0, 'I thank you, my friends. Forgive me. I... I have grown too weak to be of any assistance.', 14, 0, 100, 0, 0, 18662, 'Erunak Stonespeaker'),
(40825, 1, 0, 'I am... weary. You must carry on without me. I shall take my leave once my strength has returned.', 14, 0, 100, 0, 0, 18664, 'Erunak Stonespeaker to Player');

DELETE FROM `creature_loot_template` WHERE `entry` IN (40788, 49082);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(40788, 55229, 0, 1, 1, 1, 1),
(40788, 55235, 0, 1, 1, 1, 1),
(40788, 55236, 0, 1, 1, 1, 1),
(40788, 55237, 0, 1, 1, 1, 1),
(49082, 56276, 0, 1, 1, 1, 1),
(49082, 56277, 0, 1, 1, 1, 1),
(49082, 56278, 0, 1, 1, 1, 1),
(49082, 56280, 0, 1, 1, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (40788, 49082);

-- Absorb Magic heals Ghur'sha with what it absorbs
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_ghursha_absorb_magic';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76307, 'spell_ghursha_absorb_magic');
