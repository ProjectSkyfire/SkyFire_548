-- Give the dormant sentinels their wake and death behavior.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_arcatraz_sentinel', `unit_flags`=`unit_flags` & ~536870912 WHERE `entry`=20869;
DELETE FROM `smart_scripts` WHERE `entryorguid`=20869 AND `source_type`=0;

-- They wake damaged, so they must not regenerate while dormant.
UPDATE `creature_template` SET `RegenHealth`=0 WHERE `entry` IN (20869,21586);

-- Keep the dormant sentinels at their spawn positions.
UPDATE `creature` SET `MovementType`=0, `spawndist`=0 WHERE `id`=20869 AND `map`=552;

-- Restore the witch's combat abilities and the hellcaller's area attack.
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=20882 AND `id` IN (1,2,3)) OR (`entryorguid`=20902 AND `id`=3));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20882,0,1,0,0,0,100,0,4000,10000,10000,20000,0,11,36862,0,0,0,0,0,2,0,0,0,0,0,0,0,'Skulking Witch - In Combat - Cast Gouge'),
(20882,0,2,0,0,0,100,0,5000,8000,14000,21000,0,11,36863,0,0,0,0,0,2,0,0,0,0,0,0,0,'Skulking Witch - In Combat - Cast Chastise'),
(20882,0,3,0,0,0,100,0,8000,11000,14000,21000,0,11,36864,0,0,0,0,0,2,0,0,0,0,0,0,0,'Skulking Witch - In Combat - Cast Lash of Pain'),
(20902,0,3,0,0,0,100,0,7000,10000,13000,20000,0,11,36829,0,0,0,0,0,5,0,0,0,0,0,0,0,'Sargeron Hellcaller - In Combat - Cast Hell Rain');
