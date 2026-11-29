-- Restore the Vermillion Vanguard battle and subsequent Skyscreamer assault flight.
-- Vehicle abilities and shadowdrakes are restricted to their active quest.
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_mount',`minlevel`=88,`maxlevel`=88,`Health_mod`=1.0,`mindmg`=9001.0,`maxdmg`=15302.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=25710,`modelid2`=0 WHERE entry=49914;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_mount',`minlevel`=1,`maxlevel`=1,`Health_mod`=1.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=31463,`modelid2`=0 WHERE entry=47711;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_launcher',`minlevel`=85,`maxlevel`=85,`Health_mod`=1.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=31463,`modelid2`=0 WHERE entry=49910;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_dragon_launcher' WHERE entry=47605;
UPDATE `creature_template` SET AIName='',ScriptName='npc_twilight_shadowdrake',`minlevel`=85,`maxlevel`=85,`Health_mod`=1.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=34652,`modelid2`=0 WHERE entry=49873;
UPDATE `creature_template` SET VehicleId=1410,InhabitType=5,spell1=92915,spell2=92916,spell3=92918,faction_A=35,faction_H=35 WHERE entry=49914;
UPDATE `creature_template` SET VehicleId=1280,InhabitType=5,faction_A=35,faction_H=35 WHERE entry=47711;
UPDATE `creature_template` SET npcflag=npcflag | 1 WHERE entry IN(49910,47605);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(92915,'spell_twilight_vanguard_attack'),
(92916,'spell_twilight_vanguard_attack'),
(92918,'spell_twilight_vanguard_attack')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1134700,49873,0,1,317,0,34652,0,-3980.290039,-3450.149902,617.840027,4.33087,60,0,0),
(1134701,49873,0,1,317,0,34652,0,-3853.540039,-3554.340088,631.518005,3.51599,60,0,0),
(1134702,49873,0,1,317,0,34652,0,-3972.550049,-3452.120117,664.231018,4.38947,60,0,0),
(1134703,49873,0,1,317,0,34652,0,-3804.800049,-3540.310059,649.653992,4.45285,60,0,0),
(1134704,49873,0,1,317,0,34652,0,-3798.709961,-3525.159912,590.663025,1.03654,60,0,0),
(1134705,49873,0,1,317,0,34652,0,-3817.600098,-3427.149902,666.070007,5.26863,60,0,0),
(1134706,49873,0,1,317,0,34652,0,-3877.0,-3575.790039,667.153015,0.321167,60,0,0),
(1134707,49873,0,1,317,0,34652,0,-3798.939941,-3451.97998,687.505981,4.93938,60,0,0),
(1134708,49873,0,1,317,0,34652,0,-3800.540039,-3508.469971,653.65802,4.35475,60,0,0),
(1134709,49873,0,1,317,0,34652,0,-3896.27002,-3383.320068,638.992981,0.182921,60,0,0),
(1134710,49873,0,1,317,0,34652,0,-3810.209961,-3413.48999,638.992981,5.19347,60,0,0),
(1134711,49873,0,1,317,0,34652,0,-3855.73999,-3568.409912,687.505981,3.2424,60,0,0),
(1134712,49873,0,1,317,0,34652,0,-3976.909912,-3484.649902,664.231018,5.04791,60,0,0),
(1134713,49873,0,1,317,0,34652,0,-3906.76001,-3382.280029,666.070007,6.03672,60,0,0),
(1134714,49873,0,1,317,0,34652,0,-3937.310059,-3558.389893,590.663025,6.12739,60,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
UPDATE `creature` SET phaseId=313,phaseGroup=0 WHERE id=49910 AND guid IN(185197,185198,185200,185201);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4922,169,'Normal world'),
(4922,317,'Battle of Life and Death shadowdrakes'),
(5462,169,'Normal world'),
(5462,317,'Battle of Life and Death shadowdrakes'),
(1037,169,'Normal world'),
(1037,317,'Battle of Life and Death shadowdrakes'),
(5699,169,'Normal world'),
(5699,317,'Battle of Life and Death shadowdrakes')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=26 AND SourceGroup=317 AND SourceEntry IN(4922,5462,1037,5699);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,317,4922,0,0,9,0,28758,0,0,0,0,'','Active Vanguard battle'),
(26,317,5462,0,0,9,0,28758,0,0,0,0,'','Active Vanguard battle'),
(26,317,1037,0,0,9,0,28758,0,0,0,0,'','Active Vanguard battle'),
(26,317,5699,0,0,9,0,28758,0,0,0,0,'','Active Vanguard battle')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
