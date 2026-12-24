-- Implement the original retail Fu's Pond rescue scene for quest 29419.
-- Credit 54855 starts private actor 56503; actor 54785 appears at the cart after the return.
-- Captured dialogue/movement is replayed for the rescuing player. Shared spawns stay put.
-- Supplies quest 29424 retains its existing quest-only loot and ordinary item credit.
UPDATE `creature_template` SET `ScriptName`='npc_fus_pond_min_cart' WHERE `entry`=54785;
UPDATE `creature_template` SET `ScriptName`='npc_fus_pond_min_return' WHERE `entry`=56503;
UPDATE `areatrigger_scripts` SET `ScriptName`='at_fus_pond_rescue' WHERE `entry`=6958;
DELETE FROM `smart_scripts` WHERE `entryorguid`=6958 AND `source_type`=2;
DELETE FROM `creature_text` WHERE `entry` IN(54130,56503) AND `groupid` BETWEEN 0 AND 4;
INSERT INTO `creature_text` (`id`,`text`,`type`,`emote`,`entry`,`sound`,`comment`,`groupid`,`duration`,`language`,`probability`) VALUES
(0,'Master Shang has trained you well. Thank you, friend!',12,0,56503,0,'Original retail build 18019 - Fu pond rescue',0,0,0,100.0),
(0,'I couldn''t have fought them off alone. Now, if you''ll excuse me, I should go find my cart.',12,0,56503,0,'Original retail build 18019 - Fu pond rescue',1,0,0,100.0),
(0,'Cart!',14,0,56503,0,'Original retail build 18019 - Fu pond rescue',2,0,0,100.0),
(0,'Cart!',14,0,56503,0,'Original retail build 18019 - Fu pond rescue',3,0,0,100.0),
(0,'Hello, cart. Still upside-downed, I see.',12,0,56503,0,'Original retail build 18019 - Fu pond rescue',4,0,0,100.0),
(0,'Look out! Its friendses are coming!',14,0,54130,0,'Original retail build 18019 - Fu pond rescue',0,0,0,100.0),
(0,'Run away!',14,0,54130,0,'Original retail build 18019 - Fu pond rescue',1,0,0,100.0);
