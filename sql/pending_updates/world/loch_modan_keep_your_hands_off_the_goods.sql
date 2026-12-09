-- Quest 13650: Keep Your Hands Off The Goods! (issue #1507).
-- The artifact markers grant inspection credit when approached; no click is required.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`=''
WHERE `entry` IN (33485,33486,33487);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (33485,33486,33487);
INSERT INTO `smart_scripts`
(`entryorguid`,`source_type`,`id`,`link`,
 `event_type`,`event_phase_mask`,`event_chance`,`event_flags`,
 `event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,
 `action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,
 `target_type`,`target_param1`,`target_param2`,`target_param3`,
 `target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES
(33485,0,0,0,10,0,100,0,1,5,2000,2000,1,33,33485,0,0,0,0,0,7,0,0,0,0,0,0,0,
 'Ironband Sandal Artifact Bunny - Player within 5 yards - Grant Upturned Giant inspection credit'),
(33486,0,0,0,10,0,100,0,1,5,2000,2000,1,33,33486,0,0,0,0,0,7,0,0,0,0,0,0,0,
 'Ironband Liberty Artifact Bunny - Player within 5 yards - Grant Overdressed Woman inspection credit'),
(33487,0,0,0,10,0,100,0,1,5,2000,2000,1,33,33487,0,0,0,0,0,7,0,0,0,0,0,0,0,
 'Ironband Tablet Artifact Bunny - Player within 5 yards - Grant Broken Tablet inspection credit');
