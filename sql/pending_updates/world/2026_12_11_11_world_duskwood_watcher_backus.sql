-- Restore Watcher Backus's walking patrol on the road north of Darkshire.
-- https://www.wowhead.com/mop-classic/npc=840/watcher-backus
SET @BACKUS_GUID := 5783;
SET @BACKUS_PATH := 57830;

DELETE FROM `waypoint_data` WHERE `id`=@BACKUS_PATH;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(@BACKUS_PATH,1,-10330.9,-1122.6,21.8575,0,0,0,0,100,0),
(@BACKUS_PATH,2,-10301.8,-1147.21,22.7721,0,0,0,0,100,0),
(@BACKUS_PATH,3,-10304.7,-1143.97,22.5881,0,0,0,0,100,0),
(@BACKUS_PATH,4,-10346.2,-1117.57,21.3499,0,0,0,0,100,0),
(@BACKUS_PATH,5,-10386.6,-1115.48,21.9835,0,0,0,0,100,0),
(@BACKUS_PATH,6,-10407.2,-1125.88,23.0746,0,0,0,0,100,0),
(@BACKUS_PATH,7,-10428.8,-1160.3,27.3439,0,0,0,0,100,0),
(@BACKUS_PATH,8,-10444.6,-1171.5,27.8846,0,0,0,0,100,0),
(@BACKUS_PATH,9,-10460.6,-1179.07,27.5147,0,0,0,0,100,0),
(@BACKUS_PATH,10,-10513.9,-1186.64,28.1049,0,0,0,0,100,0),
(@BACKUS_PATH,11,-10468.1,-1181.8,27.6681,0,0,0,0,100,0),
(@BACKUS_PATH,12,-10435.8,-1167.49,27.911,0,0,0,0,100,0),
(@BACKUS_PATH,13,-10426.4,-1155.93,26.9116,0,0,0,0,100,0),
(@BACKUS_PATH,14,-10406.2,-1124.49,22.9748,0,0,0,0,100,0),
(@BACKUS_PATH,15,-10388.2,-1116.7,22.1216,0,0,0,0,100,0),
(@BACKUS_PATH,16,-10359.4,-1109.54,20.1922,0,0,0,0,100,0),
(@BACKUS_PATH,17,-10358.8,-1111.36,20.9162,0,0,0,0,100,0),
(@BACKUS_PATH,18,-10359.2,-1107.81,19.4514,0,0,0,0,100,0);

INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`)
SELECT c.`guid`,@BACKUS_PATH,COALESCE(a.`mount`,0),COALESCE(a.`bytes1`,0),COALESCE(a.`bytes2`,0),COALESCE(a.`emote`,0),a.`auras`
FROM `creature` c LEFT JOIN `creature_template_addon` a ON a.`entry`=c.`id`
WHERE c.`guid`=@BACKUS_GUID AND c.`id`=840
ON DUPLICATE KEY UPDATE `path_id`=@BACKUS_PATH;

UPDATE `creature` SET `MovementType`=2,`spawndist`=0,`currentwaypoint`=0 WHERE `guid`=@BACKUS_GUID AND `id`=840;
