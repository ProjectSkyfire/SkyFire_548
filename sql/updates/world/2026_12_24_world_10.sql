-- Implement Living Air engagement after its opening summon channel.
-- The build 18019 capture shows Summon Lightning (109062) channeling for
-- one second. Begin the encounter after that opening instead of waiting
-- for the player to pull the summon.
-- Retain the actual summoner as the invoker; do not select a nearby player.
UPDATE `smart_scripts` SET `link`=3 WHERE `entryorguid`=54631 AND `source_type`=0 AND `id`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=54631 AND `source_type`=0 AND `id` IN(3,4);
INSERT INTO `smart_scripts` (`id`,`link`,`comment`,`target_o`,`target_x`,`target_y`,`target_z`,`event_type`,`action_type`,`entryorguid`,`event_flags`,`source_type`,`target_type`,`event_chance`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_param1`,`target_param2`,`target_param3`,`event_phase_mask`) VALUES
(3,0,'Living Air - summon link - engage after the one-second opening channel',0,0,0,0,61,67,54631,0,0,1,100,0,0,0,0,0,5463101,1000,1000,0,0,0,0,0,0,0),
(4,0,'Living Air - opening channel ended - attack the summoning player',0,0,0,0,59,49,54631,1,0,7,100,5463101,0,0,0,0,0,0,0,0,0,0,0,0,0,0);
