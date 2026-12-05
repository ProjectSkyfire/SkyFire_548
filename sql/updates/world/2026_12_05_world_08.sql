-- Implement A Vision of the Past (26320) using the native spectator vehicle.
UPDATE `creature_template` SET `VehicleId`=765,`AIName`='',`ScriptName`='npc_westfall_vision_of_the_past',
`unit_flags`=`unit_flags`|770 WHERE `entry`=42693;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_westfall_vision_actor'
WHERE `entry` IN(42371,42697,42698,42699,42700,42701,42702,42703);

-- The existing incense focus was excluded from normal dungeon difficulty.
UPDATE `gameobject` SET `spawnMask`=`spawnMask`|1 WHERE `id`=204039 AND `map`=36;
DELETE FROM `spell_script_names` WHERE `spell_id`=79586 AND `ScriptName`='spell_westfall_vision_of_the_past';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (79586,'spell_westfall_vision_of_the_past');

DELETE FROM `creature_text` WHERE `entry` IN(42693,42697,42698,42699,42371);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(42693,0,0,'Five years ago, in the heart of the Deadmines...',41,0,100,0,0,0,'Vision of the Past - introduction'),
(42699,0,0,'There''s nowhere left to hide, VanCleef! The Defias are THROUGH!',14,0,100,0,0,0,'Alliance Warrior - challenge'),
(42699,1,0,'We''re here to finish this! Face us, coward!',14,0,100,0,0,0,'Alliance Warrior - challenge'),
(42699,2,0,'Victory for the Alliance! Glory to Stormwind!',14,0,100,4,0,0,'Alliance Warrior - victory'),
(42699,3,0,'Let us return to Sentinel Hill, allies, and inform Gryan of VanCleef''s demise!',12,0,100,1,0,0,'Alliance Warrior - departure'),
(42697,0,0,'None may challenge the Brotherhood!',14,0,100,0,0,0,'Edwin VanCleef - challenge'),
(42697,1,0,'Lapdogs, all of you!',14,0,100,0,0,0,'Edwin VanCleef - 75 percent'),
(42697,2,0,'%s calls more of his allies out of the shadows.',16,0,100,0,0,0,'Edwin VanCleef - reinforcements'),
(42697,3,0,'Fools! Our cause is righteous!',14,0,100,0,0,0,'Edwin VanCleef - 25 percent'),
(42697,4,0,'The Brotherhood shall prevail!',14,0,100,0,0,0,'Edwin VanCleef - 10 percent'),
(42698,0,0,'%s jumps out of the shadows!',16,0,100,0,0,0,'Defias Blackguard - entrance'),
(42371,0,0,'Daddy...',12,0,100,18,0,0,'Vanessa VanCleef - revelation');
