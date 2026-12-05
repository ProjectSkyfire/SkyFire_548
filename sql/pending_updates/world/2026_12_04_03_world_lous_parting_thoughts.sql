-- Implement quest 26232: the farmhouse trigger owns the conversation and four combatants.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_lous_parting_thoughts_trigger', `flags_extra`=`flags_extra` | 128 WHERE `entry`=42562;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_lous_parting_thoughts_thug' WHERE `entry`=42387;
DELETE FROM `areatrigger_scripts` WHERE `entry`=5988;
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES (5988,'at_lous_parting_thoughts');
-- Replace the captured permanent actors with encounter-managed summons at the same positions.
DELETE FROM `creature` WHERE `map`=0 AND `id`=42387 AND `guid` IN(171890,171891,171895,171896);
DELETE FROM `creature_text` WHERE (`entry`=42387 AND `groupid` BETWEEN 0 AND 6) OR (`entry`=42562 AND `groupid`=0);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42387,0,0,'Did you... Did you meet her?',12,7,100,6,0,0,'Thug to Player'),
(42387,1,0,'Yep. She\'s for real.',12,7,100,396,0,0,'Thug to Player'),
(42387,2,0,'She wanted me to tell you lugs that she appreciates the job that we did for her on the Furlbrows. Gave me a pile o\' gold to split with you all.',12,7,100,396,0,0,'Thug to Player'),
(42387,3,0,'See her face? Is it really...',12,0,100,6,0,0,'Thug to Player'),
(42387,4,0,'Whoa, what do we have here? Looks like we have ourselves an eavesdropper, boys.',12,0,100,5,0,0,'Thug to Player'),
(42387,5,0,'Only one thing to do with a lousy, good-for-nothin eavesdropper.',12,0,100,397,0,0,'Thug to Player'),
(42387,6,0,'DIE!',12,0,100,53,0,0,'Thug to Player'),
(42562,0,0,'Hurry back to the Furlbrow\'s Cottage!',42,0,100,0,0,0,'Lou\'s Parting Thoughts Trigger to Player');
