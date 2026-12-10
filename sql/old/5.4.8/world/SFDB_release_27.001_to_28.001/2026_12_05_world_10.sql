-- Westfall: implement the Sentinel Hill finale and remove Thor's retired quest option.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_westfall_brotherhood' WHERE `entry`=42771;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_westfall_brotherhood_actor'
WHERE `entry` IN(42744,42745,42748,42749,42750,42751,42752,42753,42755,42769,42793);
-- Keep the ordinary gryphon map; the urgent option belonged to pre-Cataclysm quest 6281.
DELETE FROM `gossip_menu_option` WHERE `MenuID`=4106 AND `OptionID`=1;
-- One controller owns the complete temporary cast and watches for quest holders.
DELETE FROM `creature` WHERE `id`=42771 AND `map`=0 AND `position_x` BETWEEN -10510 AND -10507 AND `position_y` BETWEEN 1044 AND 1047;
SET @BROTHERHOOD_GUID := (SELECT MAX(`guid`)+1 FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`)
VALUES (@BROTHERHOOD_GUID,42771,0,1,0,0,-10508.8,1045.23,60.518,1.29,120,0,0);
DELETE FROM `creature_text` WHERE (`entry`=42749 AND `groupid` BETWEEN 0 AND 9) OR (`entry`=42750 AND `groupid` BETWEEN 0 AND 2) OR (`entry`=42744 AND `groupid` BETWEEN 0 AND 1) OR (`entry`=42748 AND `groupid`=0);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42750,0,0,'I don''t like this, $N. Stay alert!',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42750,1,0,'Hope! Wha..',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42750,2,0,'$N, get to Stormwind. Tell King Wrynn everything. EVERYTHING! GO NOW!',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,0,0,'You bastards will burn for what you did.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,1,0,'Hope? Is that what I was supposed to feel when I saw my father decapitated by your henchmen?',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,2,0,'Hope is a cruel joke, played upon us by a harsh and uncaring world. There is no Hope, there is only Vanessa. Vanessa VanCleef.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,3,0,'RISE UP BROTHERHOOD! THE DAWNING DAY IS UPON US!',14,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,4,0,'Tie them up.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,5,0,'Admiral, your hat.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,6,0,'And you, $N. I will spare your life. You have done much to help our cause, albeit unwittingly, but the next time we meet it will be as enemies.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,7,0,'I had no choice, lieutenant. They recognized me. The only people in the world who even knew I existed, recognized my face from when I was an infant.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,8,0,'I took no pleasure in their deaths.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42749,9,0,'Leave nothing but ashes in your wake, brothers! Burn Sentinel Hill to the ground!',14,0,100,0,0,0,'Rise of the Brotherhood'),
(42748,0,0,'Thank you, my dear.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42744,0,0,'Just tell me one thing, Vanessa.',12,0,100,0,0,0,'Rise of the Brotherhood'),
(42744,1,0,'Why''d you have the Furlbrows killed?',12,0,100,0,0,0,'Rise of the Brotherhood');
