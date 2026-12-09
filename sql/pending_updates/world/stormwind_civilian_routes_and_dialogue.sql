-- Restore Stormwind civilian movement and ambient conversations.

-- NPC references: https://www.wowhead.com/mop-classic/npc=3520/ol-emma

-- https://www.wowhead.com/mop-classic/npc=44773/anastasia

-- https://www.wowhead.com/mop-classic/npc=1402/topper-mcnabb

SET @EmmaGuid := (SELECT MIN(guid) FROM creature WHERE id=3520 AND map=0);

SET @EmmaPath := @EmmaGuid * 10;

UPDATE creature SET position_x=-8656.26,position_y=676.767,position_z=108.141,orientation=2.33112,MovementType=2,spawndist=0 WHERE guid=@EmmaGuid AND id=3520;

INSERT INTO creature_addon (guid,path_id) VALUES (@EmmaGuid,@EmmaPath) ON DUPLICATE KEY UPDATE path_id=VALUES(path_id);

DELETE FROM waypoint_data WHERE id=@EmmaPath;

INSERT INTO waypoint_data (id,point,position_x,position_y,position_z,orientation,delay,move_flag,action,action_chance) VALUES

(@EmmaPath,1,-8656.26,676.767,108.141,0,0,0,0,100),
(@EmmaPath,2,-8649.91,669.81,108.141,0,0,0,0,100),
(@EmmaPath,3,-8641.32,676.229,101.764,0,0,0,0,100),
(@EmmaPath,4,-8642.45,678.351,101.76,0,0,0,0,100),
(@EmmaPath,5,-8655.09,675.354,101.76,0,0,0,0,100),
(@EmmaPath,6,-8663.31,670.409,100.292,0,0,0,0,100),
(@EmmaPath,7,-8710.6,730.799,97.773,0,0,0,0,100),
(@EmmaPath,8,-8718.69,731.995,98.2811,0,0,0,0,100),
(@EmmaPath,9,-8741.77,714.176,98.7699,0,0,0,0,100),
(@EmmaPath,10,-8740.77,698.927,98.7911,0,0,0,0,100),
(@EmmaPath,11,-8773.39,670.521,103.092,0,0,0,0,100),
(@EmmaPath,12,-8761.98,646.34,103.787,0,0,0,0,100),
(@EmmaPath,13,-8759.56,621.624,100.321,0,0,0,0,100),
(@EmmaPath,14,-8819.63,566.066,94.5446,0,45000,0,0,100),
(@EmmaPath,15,-8775.21,605.129,97.234,0,0,0,0,100),
(@EmmaPath,16,-8766.61,605.44,96.8626,0,0,0,0,100),
(@EmmaPath,17,-8740.5,578.351,97.4971,0,0,0,0,100),
(@EmmaPath,18,-8733.57,578.081,97.4637,0,0,0,0,100),
(@EmmaPath,19,-8709.55,598.572,99.0118,0,0,0,0,100),
(@EmmaPath,20,-8704.19,616.688,100.197,0,0,0,0,100),
(@EmmaPath,21,-8710.95,652.227,99.5027,0,0,0,0,100),
(@EmmaPath,22,-8740.63,704.979,98.6152,0,0,0,0,100),
(@EmmaPath,23,-8740.72,713.793,98.9495,0,0,0,0,100),
(@EmmaPath,24,-8720.05,731.013,98.7682,0,0,0,0,100),
(@EmmaPath,25,-8711.05,730.063,97.749,0,0,0,0,100),
(@EmmaPath,26,-8664.42,671.503,100.213,0,0,0,0,100),
(@EmmaPath,27,-8661.28,670.777,100.805,0,0,0,0,100),
(@EmmaPath,28,-8651.67,678.114,101.762,0,0,0,0,100),
(@EmmaPath,29,-8641.54,678.207,101.762,0,0,0,0,100),
(@EmmaPath,30,-8641.53,675.551,101.784,0,0,0,0,100),
(@EmmaPath,31,-8648.81,669.812,108.141,0,0,0,0,100),
(@EmmaPath,32,-8650.91,670.417,108.141,0,0,0,0,100),
(@EmmaPath,33,-8656.26,676.767,108.141,0,180000,0,0,100);

-- Keep Anastasia on the street outside the salon, away from walls and the canal.
-- Topper begs from a fixed spot.

SET @AnastasiaGuid := (SELECT MIN(guid) FROM creature WHERE id=44773 AND map=0);
SET @AnastasiaPath := @AnastasiaGuid * 10;
UPDATE creature SET MovementType=2,spawndist=0 WHERE guid=@AnastasiaGuid AND id=44773;
INSERT INTO creature_addon (guid,path_id) VALUES (@AnastasiaGuid,@AnastasiaPath)
 ON DUPLICATE KEY UPDATE path_id=VALUES(path_id);
DELETE FROM waypoint_data WHERE id=@AnastasiaPath;
INSERT INTO waypoint_data (id,point,position_x,position_y,position_z,orientation,delay,move_flag,action,action_chance) VALUES
(@AnastasiaPath,1,-8765.24,653.877,103.72,0,0,0,0,100),
(@AnastasiaPath,2,-8761.98,646.34,103.787,0,3000,0,0,100),
(@AnastasiaPath,3,-8765.24,653.877,103.72,0,0,0,0,100),
(@AnastasiaPath,4,-8773.39,670.521,103.092,0,3000,0,0,100);

UPDATE creature SET MovementType=0,spawndist=0 WHERE map=0 AND id=1402;

UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (3520,1402,44773,44774) AND ScriptName='';

DELETE FROM creature_text WHERE entry=3520 AND groupid IN (0,1);

INSERT INTO creature_text (entry,groupid,id,text,type,language,probability,emote,duration,sound,comment) VALUES

(3520,0,0,'Seems like a hundred times a day I walk all the way to the well to get more water. No respect for their elders I tell ya.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,0,1,'Jack and Jill my wrinkled patoot! I do all the water luggin'' ''round here.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,0,2,'Think I''m starting to wear a rut in the paving stones.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,0,3,'One of these days I''m gonna drown him in that blue robe. And all his brooms too.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,1,0,'O''course I''m talkin to myself. Only way to get decent conversation in this city.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,1,1,'As if I don''t have better things to do in my old age than carry buckets of water.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,1,2,'Where''s the water, Emma? Get the water, Emma? If''n it weren''t fer me, that lot wouldn''t know what water looks like.',12,0,100,0,0,0,'Ol'' Emma'),
(3520,1,3,'Deja vu. For a moment, I thought I was back home... before the plague...',12,0,100,0,0,0,'Ol'' Emma');

DELETE FROM creature_text WHERE entry=1402 AND groupid=0;

INSERT INTO creature_text (entry,groupid,id,text,type,language,probability,emote,duration,sound,comment) VALUES

(1402,0,0,'Could ye spare some coin?',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,1,'Help a poor bloke out?',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,2,'Shine yer armor for a copper.',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,3,'It''s all their fault, stupid orcs. Had to burn my farm to the ground.',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,4,'Spare some change for a poor blind man? ...What do you mean I''m not blind? ...I''M NOT BLIND! I CAN SEE!! It''s a miracle!',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,5,'Alms for the poor?',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,6,'I will gladly pay you Tuesday for a hamburger today.',12,0,100,0,0,0,'Topper McNabb'),
(1402,0,7,'It''s all their fault, stupid Alliance army. Just had to build their towers right behind my farm.',12,0,100,0,0,0,'Topper McNabb');

DELETE FROM creature_text WHERE entry=44773 AND groupid=0;

INSERT INTO creature_text (entry,groupid,id,text,type,language,probability,emote,duration,sound,comment) VALUES

(44773,0,0,'Yes!',12,0,100,0,0,0,'Anastasia'),
(44773,0,1,'Cool.',12,0,100,0,0,0,'Anastasia'),
(44773,0,2,'No way.',12,0,100,0,0,0,'Anastasia'),
(44773,0,3,'Whatever.',12,0,100,0,0,0,'Anastasia'),
(44773,0,4,'Awesome!',12,0,100,0,0,0,'Anastasia'),
(44773,0,5,'''Kay.',12,0,100,0,0,0,'Anastasia'),
(44773,0,6,'Oh yah, uh huh.',12,0,100,0,0,0,'Anastasia'),
(44773,0,7,'Yah, mom... woooo!',12,0,100,0,0,0,'Anastasia');

DELETE FROM creature_text WHERE entry=44774 AND groupid=0;

INSERT INTO creature_text (entry,groupid,id,text,type,language,probability,emote,duration,sound,comment) VALUES

(44774,0,0,'You''re going to have a play date with William and Donna later. How does that sound?',12,0,100,0,0,0,'Genevieve'),
(44774,0,1,'Anastasia, stay close please. We''ll go do something fun soon.',12,0,100,0,0,0,'Genevieve'),
(44774,0,2,'We''ll go ice skating as soon as the lake freezes over, honey.',12,0,100,0,0,0,'Genevieve'),
(44774,0,3,'I saw Little Timmy the other day, Ana. Would you like a kitten?',12,0,100,0,0,0,'Genevieve'),
(44774,0,4,'Ana, ten more minutes, then you need to wash up. We''re having your favorite. Mac and cheese.',12,0,100,0,0,0,'Genevieve'),
(44774,0,5,'We''re going to do little Andi''s braids soon. Would you like your''s done too, sweetie?',12,0,100,0,0,0,'Genevieve');

-- Genevieve speaks first; Anastasia replies only after her mother finishes.

DELETE FROM smart_scripts WHERE source_type=0 AND entryorguid IN (44773,44774);

INSERT INTO smart_scripts (entryorguid,source_type,id,link,event_type,event_phase_mask,event_chance,event_flags,event_param1,event_param2,event_param3,event_param4,event_param5,action_type,action_param1,action_param2,action_param3,action_param4,action_param5,action_param6,target_type,target_param1,target_param2,target_param3,comment) VALUES

(44774,0,0,0,1,0,100,0,15000,30000,45000,90000,0,1,0,3000,0,0,0,0,1,0,0,0,'Genevieve - Out of combat - Talk to Anastasia'),
(44774,0,1,0,52,0,100,0,0,44774,0,0,0,45,1,1,0,0,0,0,19,44773,25,0,'Genevieve - Text finished - Ask Anastasia to reply'),
(44773,0,0,0,38,0,100,0,1,1,0,0,0,1,0,0,0,0,0,0,1,0,0,0,'Anastasia - Mother finished speaking - Reply');
