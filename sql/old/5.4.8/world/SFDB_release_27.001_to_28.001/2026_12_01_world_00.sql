-- Restore Traitor's Bait (26830): peon interrogation, Sauranok's reveal and encounter.

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_twilight_suspicious_peon',
    `gossip_menu_id`=11804,`npcflag`=`npcflag`|1 WHERE `entry`=44160;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_twilight_sauranok',
    `spell1`=82531,`spell2`=82548,`spell3`=82611 WHERE `entry`=44120;

-- The witness must return promptly when the encounter is lost or abandoned.
UPDATE `creature` SET `spawntimesecs`=30 WHERE `id`=44160;

UPDATE `gossip_menu_option` SET `OptionType`=1,`OptionNpcflag`=1
WHERE `MenuID` BETWEEN 11804 AND 11807 AND `OptionID`=0;

DELETE FROM `creature_text` WHERE (`entry`=44120 AND `groupid` BETWEEN 0 AND 5) OR (`entry`=44160 AND `groupid`=0);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(44160,0,0,'Wait, uh - you put words in my mouth! Not fair!',12,0,100,0,0,0,'Suspicious Peon - interrogation'),
(44120,0,0,'Silence, idiot.',12,0,100,0,0,0,'Sauranok - silence witness'),
(44120,1,0,'Hear anything interesting, $n? Your little revelation about me is about to cost you your life.',12,0,100,1,0,0,'Sauranok - reveal'),
(44120,2,0,'The Twilight''s Hammer has agents everywhere! Kill me and a dozen take my place!',12,0,100,0,0,0,'Sauranok - combat'),
(44120,3,0,'My powers of sight... I beheld the future... I have seen what is to come...',12,0,100,0,0,0,'Sauranok - defeat'),
(44120,4,0,'This world unravels. If you could see the horrors I have seen...',12,0,100,0,0,0,'Sauranok - defeat'),
(44120,5,0,'To serve is madness, but defiance ... impossible!',12,0,100,0,0,0,'Sauranok - defeat');
