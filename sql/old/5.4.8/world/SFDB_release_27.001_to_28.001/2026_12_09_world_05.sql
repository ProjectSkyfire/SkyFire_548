-- Escort the Canals prisoner into the Stockade with his existing two guards.
-- https://www.wowhead.com/mop-classic/npc=53527/prisoner
-- Road and bridge coordinates checked with the server's native pathfinder.
SET @PrisonerGuid := 31097;
SET @EscortPath := @PrisonerGuid * 10;
UPDATE creature_template SET AIName='SmartAI' WHERE entry=53527 AND ScriptName='';
UPDATE creature SET MovementType=2,spawndist=0,spawntimesecs=300 WHERE guid=@PrisonerGuid AND id=53527;
UPDATE creature SET MovementType=0,spawndist=0,spawntimesecs=300 WHERE guid IN (31096,31098) AND id=68;
INSERT INTO creature_addon (guid,path_id) VALUES (@PrisonerGuid,@EscortPath)
 ON DUPLICATE KEY UPDATE path_id=VALUES(path_id);
DELETE FROM waypoint_data WHERE id=@EscortPath;
INSERT INTO waypoint_data (id,point,position_x,position_y,position_z,orientation,delay,move_flag,action,action_chance) VALUES
(@EscortPath,1,-8750.62,719.264,98.2635,0,0,0,0,100),
(@EscortPath,2,-8762.87402,728.05609,98.81168,0,0,0,0,100),
(@EscortPath,3,-8775.30469,734.73602,99.83897,0,0,0,0,100),
(@EscortPath,4,-8793.07422,738.42688,99.25587,0,0,0,0,100),
(@EscortPath,5,-8810.62012,735.89398,98.02158,0,0,0,0,100),
(@EscortPath,6,-8824.46484,732.04852,98.37228,0,0,0,0,100),
(@EscortPath,7,-8841.56348,727.29907,97.52801,0,0,0,0,100),
(@EscortPath,8,-8852.84277,735.38611,100.32793,0,0,0,0,100),
(@EscortPath,9,-8859.51562,748.06586,99.98382,0,0,0,0,100),
(@EscortPath,10,-8863.99609,762.57031,97.00887,0,0,0,0,100),
(@EscortPath,11,-8847.17578,767.40594,96.73685,0,0,0,0,100),
(@EscortPath,12,-8835.41211,780.43414,96.30476,0,0,0,0,100),
(@EscortPath,13,-8826.00293,790.85431,96.92128,0,0,0,0,100),
(@EscortPath,14,-8814.23145,803.89008,98.61496,0,0,0,0,100),
(@EscortPath,15,-8801.28418,816.55219,97.63463,0,0,0,0,100),
(@EscortPath,16,-8789.26855,824.09882,97.63925,0,0,0,0,100),
(@EscortPath,17,-8776.44922,835.56714,93.37421,0,0,0,0,100),
(@EscortPath,18,-8763.84473,846.84515,87.01646,0,0,0,0,100),
(@EscortPath,19,-8761.8496,848.557,87.8052,0,5000,0,0,100);

-- Keep the guards beside the prisoner for the entire walk.
DELETE FROM creature_formations WHERE memberGUID IN (31096,31097,31098);
INSERT INTO creature_formations (leaderGUID,memberGUID,dist,angle,groupAI,point_1,point_2) VALUES
(31097,31097,0,0,2,0,0),(31097,31096,3.4,90,2,0,0),(31097,31098,3.4,270,2,0,0);

-- Waypoint MovementInform uses zero-based node indexes.
-- Despawn the whole escort at the entrance; normal respawn restarts the scene.
DELETE FROM smart_scripts WHERE entryorguid=-31097 AND source_type=0;
INSERT INTO smart_scripts
(entryorguid,source_type,id,link,event_type,event_chance,event_flags,event_param1,event_param2,action_type,action_param1,target_type,target_param1,target_param2,comment) VALUES
(-31097,0,0,1,34,100,1,2,18,41,500,10,31096,68,'Canals prisoner - Stockade entrance - Despawn first escort guard'),
(-31097,0,1,2,61,100,0,0,0,41,500,10,31098,68,'Canals prisoner - Linked - Despawn second escort guard'),
(-31097,0,2,0,61,100,0,0,0,41,1000,1,0,0,'Canals prisoner - Linked - Enter Stockade');
