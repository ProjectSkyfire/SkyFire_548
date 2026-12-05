-- Implement the Moonbrook rally for The Dawning of a New Day (26297).
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_moonbrook_rally',`flags_extra`=`flags_extra`|128 WHERE `entry`=42679;
DELETE FROM `creature_text` WHERE `entry` IN(42679,42680);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42679,0,0,'The rally is about to begin!',41,0,100,0,0,0,'Moonbrook rally announcement'),
(42680,0,0,'Gather, brothers and sisters! Come, all, and listen!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 1'),
(42680,1,0,'Brothers. Sisters. We are ABANDONED - the orphaned children of Stormwind.',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 2'),
(42680,2,0,'Our ''king'' sits atop his throne made of gold and shrugs at our plight!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 3'),
(42680,3,0,'Meanwhile, our children die of starvation on these very streets!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 4'),
(42680,4,0,'HIS war, not ours, cost us our livelihood. WE paid for the Alliance''s victories with our blood and the blood of our loved ones!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 5'),
(42680,5,0,'The time has come, brothers and sisters, to stop this injustice!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 6'),
(42680,6,0,'The government of Stormwind, of the ALLIANCE, must be made accountable for what it has done to us!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 7'),
(42680,7,0,'Today, we are reborn! Today, we take a stand as men and women, not nameless, faceless numbers!',14,0,100,1,0,0,'Shadowy Figure - Moonbrook rally 8');
