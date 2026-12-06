-- Deadmines: heroic encounter actors and missing helper bindings.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_foereaper_molten_slag',`minlevel`=85,`maxlevel`=85,`exp`=3 WHERE `entry`=49229;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_vanessa_rope',`npcflag`=`npcflag`|16777216 WHERE `entry`=49550;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_vanessa_magma_trap' WHERE `entry`=49454;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_vanessa_steam_valve',`npcflag`=`npcflag`|16777216 WHERE `entry`=49457;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_vanessa_lightning_platter' WHERE `entry`=49520;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_vanessa_nightmare_actor'
WHERE `entry` IN(49670,49674,49681,49493,49494,49495,49532,49539);
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`exp`=3 WHERE `entry` IN(49535,49536,49539);
-- The valves belong to the trap event; static copies would overlap the summons.
UPDATE `creature` SET `spawnMask`=0 WHERE `map`=36 AND `id`=49457;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN(49550,49520) AND `spell_id`=46598;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES (49550,46598,1,0),(49520,46598,1,0);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=49457 AND `spell_id`=92399;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES (49457,92399,1,0);

DELETE FROM `creature_template_addon` WHERE `entry`=51594;
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES (51594,0,0,0,1,0,'92169');
UPDATE `creature_template` SET `flags_extra`=`flags_extra`|128 WHERE `entry` IN(51594,49552);

-- Vanessa's reinforcements use the same abilities as their dungeon counterparts.
-- Copy the complete SAI records, including the blood wizard's movement phases.
DROP TEMPORARY TABLE IF EXISTS `dm_vanessa_reinforcement_sai`;
CREATE TEMPORARY TABLE `dm_vanessa_reinforcement_sai` LIKE `smart_scripts`;
INSERT INTO `dm_vanessa_reinforcement_sai` SELECT * FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN(48502,48505,48417);
UPDATE `dm_vanessa_reinforcement_sai` SET `entryorguid`=CASE `entryorguid` WHEN 48502 THEN 49850 WHEN 48505 THEN 49852 WHEN 48417 THEN 49854 END;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN(49850,49852,49854);
INSERT INTO `smart_scripts` SELECT * FROM `dm_vanessa_reinforcement_sai`;
DROP TEMPORARY TABLE `dm_vanessa_reinforcement_sai`;
UPDATE `creature_template` SET `AIName`='SmartAI',`ScriptName`='' WHERE `entry` IN(49850,49852,49854);

DELETE FROM `creature_text` WHERE `entry`=49429 AND `groupid` BETWEEN 20 AND 27;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(49429,20,0,'Quickly! Activate the steam valves!',42,0,100,0,0,0,'Vanessa nightmare - magma trap'),
(49429,21,0,'You have entered Glubtok''s nightmare!',42,0,100,0,0,0,'Vanessa nightmare - Glubtok'),
(49429,22,0,'You have entered Helix''s nightmare!',42,0,100,0,0,0,'Vanessa nightmare - Helix'),
(49429,23,0,'You have entered the mechanical nightmare!',42,0,100,0,0,0,'Vanessa nightmare - Foe Reaper'),
(49429,24,0,'Save Emme Harrington!',42,0,100,0,0,0,'Vanessa nightmare - Emme'),
(49429,25,0,'Save Erik Harrington!',42,0,100,0,0,0,'Vanessa nightmare - Erik'),
(49429,26,0,'Save Calissa Harrington!',42,0,100,0,0,0,'Vanessa nightmare - Calissa'),
(49429,27,0,'The Nightmare Elixir wears off. Return to the ship!',42,0,100,0,0,0,'Vanessa nightmare - complete');

-- Bloodbath ticks against the current enemy rather than the aura's owner.
DELETE FROM `spell_script_names` WHERE `spell_id`=90925 AND `ScriptName`='spell_deadmines_bloodbath';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (90925,'spell_deadmines_bloodbath');
