-- Restore the quest 26228 crate, its mine focus, and the original conversation.
UPDATE `creature_template` SET `VehicleId`=899, `AIName`='', `ScriptName`='npc_two_shoed_lous_old_house' WHERE `entry`=42500;
DELETE FROM `spell_script_names` WHERE `spell_id`=79262 AND `ScriptName`='spell_two_shoed_lous_old_house';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (79262,'spell_two_shoed_lous_old_house');
-- This imported template was incorrectly classified as a door.
UPDATE `gameobject_template` SET `type`=8, `name`='Jangolode Mine Spell Focus', `data0`=1672, `data1`=20 WHERE `entry`=301065;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002510,301065,0,1,-9848.62,1390.5,38.0731,3.92641,0.92388,-0.382683,300,100,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=301065 AND `map`=0 AND `position_x` BETWEEN -9850 AND -9847 AND `position_y` BETWEEN 1389 AND 1392);
DELETE FROM `creature_text` WHERE `entry` IN (42492,42515) AND `groupid` BETWEEN 0 AND 5;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42492,0,0,'What little humie want? Why you call Glubtok?',12,0,100,396,0,0,'Glubtok to Player'),
(42492,1,0,'Glubtok crush you!',12,0,100,15,0,0,'Glubtok to Player'),
(42492,2,0,'What option two?',12,0,100,396,0,0,'Glubtok to Player'),
(42492,3,0,'So Glubtok have two choices: die or be rich and powerful?',12,0,100,396,0,0,'Glubtok to Player'),
(42492,4,0,'Glubtok take choice two.',12,0,100,396,0,0,'Glubtok to Player'),
(42515,0,0,'Sad... Is this the life that you had hoped for, Glubtok? Running two-bit extortion operations out of a cave?',12,0,100,0,0,0,'Shadowy Figure to Player'),
(42515,1,0,'Oh will you? Do you dare cross that line and risk your life?',12,0,100,0,0,0,'Shadowy Figure to Player'),
(42515,2,0,'You may attempt to kill me - and fail - or you may take option two.',12,0,100,0,0,0,'Shadowy Figure to Player'),
(42515,3,0,'You join me and I shower wealth and power upon you.',12,0,100,396,0,0,'Shadowy Figure to Player'),
(42515,4,0,'I thought you\'d see it my way.',12,0,100,153,0,0,'Shadowy Figure to Player'),
(42515,5,0,'I will call for you when the dawning is upon us.',12,0,100,397,0,0,'Shadowy Figure to Player');
