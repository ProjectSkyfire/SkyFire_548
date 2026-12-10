-- Implement Secrets of the Tower (26290), including the potion-visible actors.
UPDATE `creature_template` SET `VehicleId`=911,`AIName`='',`ScriptName`='npc_mortwakes_tower_oaf',
`unit_flags`=`unit_flags`|770 WHERE `entry`=42654;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='',`unit_flags`=`unit_flags`|770 WHERE `entry` IN(42655,42662);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_mortwakes_tower_mercenary' WHERE `entry`=42656;

DELETE FROM `creature_template_addon` WHERE `entry` IN(42654,42655,42662);
INSERT INTO `creature_template_addon` (`entry`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(42654,0,0,65536,1,0,'79531'),
(42655,0,0,65536,1,0,'79531'),
(42662,0,0,65536,1,0,'79192 79531');
DELETE FROM `vehicle_template_accessory` WHERE `entry`=42654 AND `seat_id`=0;
INSERT INTO `vehicle_template_accessory` (`entry`,`accessory_entry`,`seat_id`,`minion`,`description`,`summontype`,`summontimer`) VALUES
(42654,42655,0,0,'Helix Gearbreaker riding his Lumbering Oaf - Secrets of the Tower',8,0);
-- The vehicle loader requires its boarding spell even for an NPC passenger.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=42654 AND `spell_id`=46598;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES (42654,46598,1,0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=42654 AND `SourceEntry`=46598;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`Comment`) VALUES
(18,42654,46598,31,0,3,42655,'Only Helix Gearbreaker can board the tower Oaf');

-- Reference positions on the tower's top floor. Helix is the Oaf's passenger.
DELETE FROM `creature` WHERE `guid` IN(9002511,9002512);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(9002511,42654,0,1,0,0,-11127.8,547.529,70.5027,3.40339,120,0,0),
(9002512,42662,0,1,0,0,-11131.8,546.74,70.4611,0.244346,120,0,0);

DELETE FROM `creature_text` WHERE `entry` IN(42655,42662) AND `groupid` BETWEEN 0 AND 4;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42655,0,0,'The gnolls have failed, mistress.',12,0,100,1,0,0,'Secrets of the Tower - Helix'),
(42655,1,0,'But mistress, the admiral is sti...',12,0,100,1,0,0,'Secrets of the Tower - Helix'),
(42655,2,0,'Yes, mistress.',12,0,100,1,0,0,'Secrets of the Tower - Helix'),
(42655,3,0,'Moonbrook, mistress?',12,0,100,6,0,0,'Secrets of the Tower - Helix'),
(42662,0,0,'They provided the distraction I required. We continue as planned.',12,0,100,1,0,0,'Secrets of the Tower - Shadowy Figure'),
(42662,1,0,'We will free the admiral during the dawning.',12,0,100,1,0,0,'Secrets of the Tower - Shadowy Figure'),
(42662,2,0,'Judgment day is soon upon us, Helix.',12,0,100,1,0,0,'Secrets of the Tower - Shadowy Figure'),
(42662,3,0,'Call for the people. I wish to speak to them one last time before the dawning.',12,0,100,1,0,0,'Secrets of the Tower - Shadowy Figure'),
(42662,4,0,'Aye. Tonight.',12,0,100,273,0,0,'Secrets of the Tower - Shadowy Figure');

-- Keep the hunter pet shrouded for the same duration as the player.
DELETE FROM `spell_script_names` WHERE `spell_id`=79528 AND `ScriptName`='spell_westfall_potion_of_shrouding';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (79528,'spell_westfall_potion_of_shrouding');
