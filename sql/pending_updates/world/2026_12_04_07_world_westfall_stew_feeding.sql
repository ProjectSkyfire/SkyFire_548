-- Implement quest 26271's summoned stew and citizen feeding sequence.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_westfall_stew' WHERE `entry`=42617;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_westfall_stew_drifter' WHERE `entry`=42400;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_transient' WHERE `entry` IN(42383,42384,42386,42391);
-- Keep feeding dialogue separate from existing investigation and ambient dialogue.
DELETE FROM `creature_text` WHERE `entry` IN(42383,42384,42386,42391,42400) AND `groupid`=100;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42383,100,0,'Thank you, kind and gentle stranger.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42383,100,1,'Westfall stew? I\'ll never forget this moment!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42383,100,2,'I\'d know that smell anywhere! Salma\'s famous stew!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42383,100,3,'Maybe... maybe life is worth living.',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42383,100,4,'Bless you, friend.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42384,100,0,'Thank you, kind and gentle stranger.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42384,100,1,'Westfall stew? I\'ll never forget this moment!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42384,100,2,'I\'d know that smell anywhere! Salma\'s famous stew!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42384,100,3,'Maybe... maybe life is worth living.',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42384,100,4,'Bless you, friend.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42386,100,0,'Thank you, kind and gentle stranger.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42386,100,1,'Westfall stew? I\'ll never forget this moment!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42386,100,2,'I\'d know that smell anywhere! Salma\'s famous stew!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42386,100,3,'Maybe... maybe life is worth living.',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42386,100,4,'Bless you, friend.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42391,100,0,'Thank you, kind and gentle stranger.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42391,100,1,'Westfall stew? I\'ll never forget this moment!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42391,100,2,'I\'d know that smell anywhere! Salma\'s famous stew!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42391,100,3,'Maybe... maybe life is worth living.',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42391,100,4,'Bless you, friend.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42400,100,0,'Thank you, kind and gentle stranger.',12,7,100,1,0,0,'Westfall stew - fed citizen'),
(42400,100,1,'Westfall stew? I\'ll never forget this moment!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42400,100,2,'I\'d know that smell anywhere! Salma\'s famous stew!',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42400,100,3,'Maybe... maybe life is worth living.',12,7,100,5,0,0,'Westfall stew - fed citizen'),
(42400,100,4,'Bless you, friend.',12,7,100,1,0,0,'Westfall stew - fed citizen');
