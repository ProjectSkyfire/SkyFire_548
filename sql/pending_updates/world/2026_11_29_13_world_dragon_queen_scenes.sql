-- Restore the private Dragon Queen challenge and escape scenes, including replay and cleanup.
-- Voice lines and displays use client-era records; scene staging is reconstructed.
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene' WHERE entry=51186;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_launcher' WHERE entry=49417;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene_actor' WHERE entry=51354;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene_actor' WHERE entry=51355;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene_actor' WHERE entry=51356;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene_actor' WHERE entry=51159;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene_actor' WHERE entry=51171;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_scene_actor' WHERE entry=49820;
UPDATE `creature_template` SET modelid1=11686,modelid2=0 WHERE entry=51186;
UPDATE `creature_template` SET modelid1=27569,modelid2=0 WHERE entry=51354;
UPDATE `creature_template` SET modelid1=33791,modelid2=0 WHERE entry=51355;
UPDATE `creature_template` SET modelid1=36496,modelid2=0 WHERE entry=51356;
UPDATE `creature_template` SET modelid1=36496,modelid2=0 WHERE entry=51159;
UPDATE `creature_template` SET modelid1=28227,modelid2=0 WHERE entry=51171;
UPDATE `creature_template` SET modelid1=33791,modelid2=0 WHERE entry=49820;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(49820,0,0,'Just as all life ends in death ... all order must end in chaos ... Come! Embrace the inevitable, as I have!',12,0,100.0,0,12756,20278,'Dragon Queen story'),
(49820,1,0,'The sun has set on this mortal world, fools. Make peace with your end, for the hour of Twilight falls.',12,0,100.0,0,5610,0,'Dragon Queen story'),
(51140,0,0,'Don''t let them out of sight! Quickly - come with me!',12,0,100.0,0,3190,21513,'Dragon Queen story'),
(51140,1,0,'The battle is about to begin!',42,0,100.0,0,3000,0,'Dragon Queen story'),
(51140,2,0,'|TInterface\\Icons\\spell_fire_flamebolt.blp:32|t  Use Your Fire Blast to incinerate Twilight Shadowdrakes.',42,0,100.0,0,5775,0,'Dragon Queen story'),
(51140,3,0,'|TInterface\\Icons\\ability_druid_ravage.blp:32|t  When your enemies are weak, tear them from the sky with your Finishing Strike!',42,0,100.0,0,6985,0,'Dragon Queen story'),
(51140,4,0,'|TInterface\\Icons\\spell_nature_healingway.blp:32|t  Your Lifebinder Boon will heal others while restoring your health and mana.',42,0,100.0,0,6985,0,'Dragon Queen story'),
(51159,0,0,'There - they''ve fallen!',12,0,100.0,5,1682,21514,'Dragon Queen story'),
(51159,1,0,'Mother, stay still. Your wounds are great.',12,0,100.0,1,4185,21515,'Dragon Queen story'),
(51159,2,0,'Deathwing - he lives!',12,0,100.0,0,3000,0,'Dragon Queen story'),
(51159,3,0,'Mortal, take the dragon queen. Carry her to safety. Now! RUN! Get her away from here!',12,0,100.0,5,2509,21520,'Dragon Queen story'),
(51159,4,0,'I will delay the Aspect of Death. Take her to safety. GO!',12,0,100.0,25,7656,21521,'Dragon Queen story'),
(51171,0,0,'Calen, no!',12,0,100.0,0,3000,0,'Dragon Queen story'),
(51186,0,0,'The black aspect''s blood is cursed. Wherever it was shed - nothing will grow for ten thousand years.',12,0,100.0,0,3783,21050,'Dragon Queen story'),
(51186,1,0,'The Earth Warder... he is dead.',12,0,100.0,0,8844,21049,'Dragon Queen story'),
(51186,2,0,'But it is over. We can work now to bottle up the horrors he has unleashed.',12,0,100.0,0,18441,21051,'Dragon Queen story'),
(51186,3,0,'Impossible!',12,0,100.0,0,1464,21052,'Dragon Queen story'),
(51354,0,0,'Mortal, I want you to bear witness to this, but for your own safety stay back. Calen, you too.',12,0,100.0,1,8134,21045,'Dragon Queen story'),
(51354,1,0,'Your life isn''t yours to throw away, Calen. Should I fail, the fate of this world may rest on your shoulders.',12,0,100.0,5,9141,21046,'Dragon Queen story'),
(51354,2,0,'It pains me, Neltharion - but I must end you, as I have ended Malygos.',12,0,100.0,1,6636,21047,'Dragon Queen story'),
(51354,3,0,'I see the hollow metal shell of a once great ally, and the precious gift of the Titans wasted.',12,0,100.0,274,7026,21048,'Dragon Queen story'),
(51355,0,0,'Lifebinder! Do you presume that I am at your beck and call? I have a world to unmake.',12,0,100.0,1,11226,20275,'Dragon Queen story'),
(51355,1,0,'"End" me? Lifebinder, you think life is yours to take away? Life is weak, mortal, fleeting ... fragile. Death is final. Death is eternal. Death is ... my realm. Look upon me and you see death incarnate, the unmaker of worlds.',12,0,100.0,11,41354,20276,'Dragon Queen story'),
(51355,2,0,'Life is weak, mortal, fleeting ... fragile.',12,0,100.0,274,3000,0,'Dragon Queen story'),
(51355,3,0,'Death is final. Death is eternal. Death is ... my realm.',12,0,100.0,5,3080,0,'Dragon Queen story'),
(51355,4,0,'Look upon me and you see death incarnate, the unmaker of worlds.',12,0,100.0,6,3520,0,'Dragon Queen story'),
(51355,5,0,'Then witness my new gifts, bestowed by this world''s true masters.',12,0,100.0,5,10635,20277,'Dragon Queen story'),
(51356,0,0,'I will not leave your side.',12,0,100.0,274,1618,21510,'Dragon Queen story'),
(51356,1,0,'Yes, mother.',12,0,100.0,2,1068,21512,'Dragon Queen story')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
