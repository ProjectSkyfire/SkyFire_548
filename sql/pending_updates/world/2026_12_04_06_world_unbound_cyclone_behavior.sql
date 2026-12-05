-- Implement ambient Unbound Cyclones instead of the obsolete Dust Devil combat behavior.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='',
`unit_flags`=`unit_flags` | 2 | 256 | 512 WHERE `entry`=832;
DELETE FROM `smart_scripts` WHERE `entryorguid`=832 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`event_type`,`event_chance`,`action_type`,`action_param1`,`target_type`,`comment`)
VALUES (832,0,0,25,100,8,0,1,'Unbound Cyclone - On Reset - Set Passive');
-- 76080 pulses the native launch spell 76081 every two seconds.
-- 79229 detects players using Westfall's quest-invisibility channel.
INSERT INTO `creature_template_addon` (`entry`,`auras`) VALUES (832,'76080 79229')
ON DUPLICATE KEY UPDATE `auras`='76080 79229';
UPDATE `creature` c SET c.`MovementType`=1,c.`spawndist`=7,c.`currentwaypoint`=0
WHERE c.`id`=832 AND c.`map`=0 AND c.`MovementType`=0 AND c.`spawndist`=0
AND NOT EXISTS (SELECT 1 FROM `creature_addon` a WHERE a.`guid`=c.`guid` AND a.`path_id`<>0);
