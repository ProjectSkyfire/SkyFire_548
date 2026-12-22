-- Implement the missing Kezan vendor and stable master from retail data.
-- https://www.wowhead.com/mop-classic/npc=37500/vinny-slapchop
-- https://www.wowhead.com/npc=68989/beastblast-babblesnaff
-- Vinny: after A Bazillion Macaroons?!, until 447 / Life Savings.
-- Babblesnaff: Kezan-only gossip flags; existing Lost Isles placements are unchanged.
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_vinny_slapchop' WHERE `entry`=37500;
DELETE FROM `creature` WHERE (`guid`=9003710 AND `id`=37500) OR (`guid`=9003711 AND `id`=68989);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(9003710,37500,648,1,0,0,0,0,-8311.1142578125,1733.420166015625,51.54176712036133,5.602506637573242,120,0.0,0,0,0,0,0,0,0),
(9003711,68989,648,1,0,0,0,0,-8385.01953125,1363.217041015625,102.11360931396484,3.004709243774414,120,0.0,0,0,0,0,4194433,0,0);
DELETE FROM `conditions` WHERE (SourceTypeOrReferenceId=15 AND SourceGroup=10903 AND SourceEntry=0) OR (SourceTypeOrReferenceId=23 AND SourceGroup=37500 AND SourceEntry IN(67280,67281,67289,67323));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,10903,0,0,0,8,0,14120,0,0,0,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(15,10903,0,0,0,8,0,14125,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(15,10903,0,0,0,8,0,14126,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67280,0,0,8,0,14120,0,0,0,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67280,0,0,8,0,14125,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67280,0,0,8,0,14126,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67281,0,0,8,0,14120,0,0,0,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67281,0,0,8,0,14125,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67281,0,0,8,0,14126,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67289,0,0,8,0,14120,0,0,0,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67289,0,0,8,0,14125,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67289,0,0,8,0,14126,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67323,0,0,8,0,14120,0,0,0,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67323,0,0,8,0,14125,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation'),
(23,37500,67323,0,0,8,0,14126,0,0,1,0,0,'','Vinny - souvenir sales during wealth gathering before evacuation');
COMMIT;
