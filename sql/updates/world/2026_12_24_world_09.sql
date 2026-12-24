-- Implement safe sequential Shrine of Inner-Light flame cycles.
-- Nested CREATE_TIMED_EVENT actions can reallocate SmartScript::mStoredEvents
-- while OnUpdate is iterating it. Use the supported sequential action list.
-- Keep the captured 2400 ms warning, five-second channel and native damage.
-- Existing monk dialogue, Li Fei gossip, phases, placements and loot are untouched.
DELETE FROM `smart_scripts` WHERE (`entryorguid`=59626 AND `source_type`=0) OR (`entryorguid`=5962600 AND `source_type`=9);
INSERT INTO `smart_scripts` (`id`,`link`,`comment`,`target_o`,`target_x`,`target_y`,`target_z`,`event_type`,`action_type`,`entryorguid`,`event_flags`,`source_type`,`target_type`,`event_chance`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_param1`,`target_param2`,`target_param3`,`event_phase_mask`) VALUES
(0,1,'Flame Spout - spawn - passive environmental hazard',0,0,0,0,11,8,59626,0,0,1,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0),
(1,0,'Flame Spout - spawn - captured shrink',0,0,0,0,61,11,59626,0,0,1,100,0,0,0,0,0,96112,2,0,0,0,0,0,0,0,0),
(2,0,'Flame Spout - independent cycle - run sequential action list',0,0,0,0,60,80,59626,0,0,1,100,2000,8000,9000,18000,0,5962600,2,0,0,0,0,0,0,0,0),
(0,0,'Flame Spout sequence - clear shrink',0,0,0,0,0,28,5962600,0,9,1,100,0,0,0,0,0,96112,0,0,0,0,0,0,0,0,0),
(1,0,'Flame Spout sequence - captured warning visual',0,0,0,0,0,11,5962600,0,9,1,100,0,0,0,0,0,114686,2,0,0,0,0,0,0,0,0),
(2,0,'Flame Spout sequence - 2400 ms warning then five-second fire channel',0,0,0,0,0,11,5962600,0,9,1,100,2400,2400,0,0,0,114684,0,0,0,0,0,0,0,0,0),
(3,0,'Flame Spout sequence - channel complete - clear warning',0,0,0,0,0,28,5962600,0,9,1,100,5000,5000,0,0,0,114686,0,0,0,0,0,0,0,0,0),
(4,0,'Flame Spout sequence - shrink and await next cycle',0,0,0,0,0,11,5962600,0,9,1,100,0,0,0,0,0,96112,2,0,0,0,0,0,0,0,0);
