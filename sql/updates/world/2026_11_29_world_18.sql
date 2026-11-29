-- Restore the Iso'rath stomach, nightmare actors, captive shaman, and final brain encounter.
-- Creature GUIDs 1128100..1128199. Captive shaman are vehicle accessories, not duplicate world spawns.
-- Preserve events, rare pools, and locales.
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1128100,48059,0,1,290,0,32957,0,-2740.830078,-5004.540039,-127.061996,0.296706,300,0.0,0),
(1128101,47996,0,1,290,0,33020,0,-2604.139893,-4996.049805,-128.919998,0.997705,300,0.0,2),
(1128102,47991,0,1,285,0,32957,0,-2668.040039,-4988.629883,-128.731995,4.18879,300,0.0,0),
(1128103,47990,0,1,290,0,33046,0,-2699.98999,-4977.850098,-127.004997,2.77507,300,3.0,1),
(1128104,48816,0,1,290,0,35936,0,-2551.300049,-5050.339844,-125.212997,1.54725,300,3.0,1),
(1128105,48816,0,1,290,0,35936,0,-2742.530029,-4982.950195,-129.949005,4.86347,300,3.0,1),
(1128106,48816,0,1,290,0,35936,0,-2577.590088,-5015.680176,-130.862,5.57649,300,3.0,1),
(1128107,48816,0,1,290,0,35936,0,-2693.330078,-4999.790039,-128.809006,2.14766,300,3.0,1),
(1128108,48816,0,1,290,0,35936,0,-2602.5,-4940.709961,-131.164001,4.40539,300,3.0,1),
(1128109,48816,0,1,290,0,35936,0,-2693.580078,-4916.680176,-129.121994,0.856611,300,3.0,1),
(1128110,48816,0,1,290,0,35936,0,-2647.939941,-4946.810059,-126.161003,3.93006,300,3.0,1),
(1128111,48790,0,1,290,0,34432,0,-2707.570068,-5052.779785,-127.318001,0.0,60,3.0,1),
(1128112,48794,0,1,290,0,34432,0,-2616.540039,-5024.640137,-128.660995,0.0,60,3.0,1),
(1128113,48816,0,1,290,0,35936,0,-2692.659912,-4997.080078,-128.807007,-2.94572,300,3.0,1),
(1128114,48816,0,1,290,0,35936,0,-2638.51001,-5040.339844,-127.689003,3.87598,300,3.0,1),
(1128115,48739,0,1,290,0,36451,0,-2623.360107,-4919.009766,-127.467003,0.0,60,3.0,1),
(1128116,48796,0,1,290,0,34528,0,-2713.120117,-4932.669922,-128.744003,0.0,60,3.0,1),
(1128117,48816,0,1,290,0,35936,0,-2652.330078,-5038.52002,-127.598999,5.9375,300,3.0,1),
(1128118,48816,0,1,290,0,35936,0,-2608.610107,-4961.370117,-128.056,3.58435,300,3.0,1),
(1128119,48816,0,1,290,0,35936,0,-2607.02002,-4981.419922,-126.833,1.63986,300,3.0,1),
(1128120,48816,0,1,290,0,35936,0,-2673.310059,-5061.490234,-131.423004,1.12679,300,3.0,1),
(1128121,48816,0,1,290,0,35936,0,-2652.300049,-4884.910156,-131.059006,3.29669,300,3.0,1),
(1128122,48816,0,1,290,0,35936,0,-2702.040039,-4895.069824,-129.356995,2.27271,300,3.0,1),
(1128123,48816,0,1,290,0,35936,0,-2708.840088,-4957.899902,-128.755997,2.08853,300,3.0,1),
(1128124,48816,0,1,290,0,35936,0,-2677.580078,-4927.310059,-129.078003,3.79428,300,3.0,1),
(1128125,48816,0,1,290,0,35936,0,-2695.350098,-5024.77002,-129.757004,3.46602,300,3.0,1),
(1128126,48816,0,1,290,0,35936,0,-2624.350098,-5010.259766,-129.119003,1.10996,300,3.0,1),
(1128127,48816,0,1,290,0,35936,0,-2623.939941,-5050.689941,-130.451004,3.3147,300,3.0,1),
(1128128,48816,0,1,290,0,35936,0,-2743.530029,-4961.620117,-130.259995,5.41392,300,0.0,2),
(1128129,48816,0,1,290,0,35936,0,-2668.919922,-5040.470215,-128.367004,5.37983,300,3.0,1),
(1128130,48816,0,1,290,0,35936,0,-2615.199951,-4945.709961,-130.315002,2.36629,300,0.0,2),
(1128131,47960,0,1,287,0,0,0,-2664.590088,-4985.370117,-128.231003,6.03357,60,0.0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1128100,0,0,0,1,0,NULL),
(1128101,11281010,0,0,0,0,NULL),
(1128102,0,0,0,1,0,NULL),
(1128103,0,0,0,1,333,'83458'),
(1128104,0,0,0,1,0,NULL),
(1128105,0,0,0,1,0,NULL),
(1128106,0,0,0,1,0,NULL),
(1128107,0,0,0,1,0,NULL),
(1128108,0,0,0,1,0,NULL),
(1128109,0,0,0,1,0,NULL),
(1128110,0,0,0,1,0,NULL),
(1128111,0,0,65536,1,0,'80699 94524'),
(1128112,0,0,65536,1,0,'80815 94524'),
(1128113,0,0,0,1,0,NULL),
(1128114,0,0,0,1,0,NULL),
(1128115,0,0,65536,1,0,'90826 94524'),
(1128116,0,0,65536,1,0,'80816 94524'),
(1128117,0,0,0,1,0,NULL),
(1128118,0,0,0,1,0,NULL),
(1128119,0,0,0,1,0,NULL),
(1128120,0,0,0,1,0,NULL),
(1128121,0,0,0,1,0,NULL),
(1128122,0,0,0,1,0,NULL),
(1128123,0,0,0,1,0,NULL),
(1128124,0,0,0,1,0,NULL),
(1128125,0,0,0,1,0,NULL),
(1128126,0,0,0,1,0,NULL),
(1128127,0,0,0,1,0,NULL),
(1128128,11281280,0,0,1,0,NULL),
(1128129,0,0,0,1,0,NULL),
(1128130,11281300,0,0,1,0,NULL),
(1128131,0,0,0,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`),`mount`=VALUES(`mount`),`bytes1`=VALUES(`bytes1`),`bytes2`=VALUES(`bytes2`),`emote`=VALUES(`emote`),`auras`=VALUES(`auras`);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(11281010,1,-2610.199951,-5005.439941,-128.466003,0.0,0,0,0,100,0),
(11281010,2,-2609.649902,-5004.600098,-128.466003,0.0,0,0,0,100,0),
(11281010,3,-2609.189941,-5003.879883,-128.542007,0.0,0,0,0,100,0),
(11281010,4,-2607.330078,-5000.990234,-129.011993,0.0,0,0,0,100,0),
(11281010,5,-2604.100098,-4995.990234,-128.919006,0.0,0,0,0,100,0),
(11281010,6,-2604.669922,-4992.240234,-128.720993,0.0,0,0,0,100,0),
(11281010,7,-2605.649902,-4985.810059,-127.531998,0.0,0,0,0,100,0),
(11281010,8,-2606.209961,-4982.100098,-127.027,0.0,0,0,0,100,0),
(11281010,9,-2606.429932,-4980.649902,-126.718002,0.0,0,0,0,100,0),
(11281010,10,-2606.639893,-4979.279785,-126.528999,0.0,0,0,0,100,0),
(11281010,11,-2607.280029,-4975.029785,-126.629997,0.0,0,0,0,100,0),
(11281010,12,-2607.959961,-4970.609863,-127.169998,0.0,0,0,0,100,0),
(11281010,13,-2608.22998,-4968.830078,-127.084,0.0,0,0,0,100,0),
(11281010,14,-2608.51001,-4966.970215,-127.403999,0.0,0,0,0,100,0),
(11281010,15,-2608.719971,-4965.580078,-127.596001,0.0,0,0,0,100,0),
(11281010,16,-2608.719971,-4965.580078,-127.596001,0.0,0,0,0,100,0),
(11281280,1,-2742.659912,-4962.120117,-130.343994,0.0,0,0,0,100,0),
(11281280,2,-2743.530029,-4961.620117,-130.343994,0.0,0,0,0,100,0),
(11281280,3,-2739.169922,-4966.779785,-130.065002,0.0,0,0,0,100,0),
(11281280,4,-2737.290039,-4969.0,-129.843994,0.0,0,0,0,100,0),
(11281280,5,-2737.290039,-4969.0,-129.843994,0.0,0,0,0,100,0),
(11281300,1,-2611.389893,-4949.100098,-130.039993,0.0,0,0,0,100,0),
(11281300,2,-2612.25,-4948.600098,-130.039993,0.0,0,0,0,100,0),
(11281300,3,-2613.449951,-4947.430176,-130.473999,0.0,0,0,0,100,0),
(11281300,4,-2614.919922,-4945.97998,-130.322006,0.0,0,0,0,100,0),
(11281300,5,-2617.469971,-4943.490234,-130.251999,0.0,0,0,0,100,0),
(11281300,6,-2617.469971,-4943.490234,-130.251999,0.0,0,0,0,100,0)
ON DUPLICATE KEY UPDATE `point`=VALUES(`point`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`delay`=VALUES(`delay`),`move_flag`=VALUES(`move_flag`),`action`=VALUES(`action`),`action_chance`=VALUES(`action_chance`),`wpguid`=VALUES(`wpguid`);
UPDATE `creature_template` SET `spell1`=89918,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=4.0,Mana_mod=1.0,unit_flags=0,unit_flags2=2048,AIName='',ScriptName='npc_isorath_tentacle' WHERE entry=48739;
UPDATE `creature_template` SET `spell1`=78770,`spell2`=79797,`spell3`=79949,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=6.0,Mana_mod=6.0,unit_flags=32768,unit_flags2=33556480,AIName='',ScriptName='npc_isorath_shaman' WHERE entry=47996;
UPDATE `creature_template` SET `spell1`=54580,`spell2`=9459,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=1.0,Mana_mod=1.0,unit_flags=32768,unit_flags2=2048,AIName='',ScriptName='npc_isorath_blood' WHERE entry=48816;
UPDATE `creature_template` SET `spell1`=79797,`spell2`=79949,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=6.0,Mana_mod=6.0,unit_flags=32768,unit_flags2=33556480,AIName='',ScriptName='npc_isorath_shaman' WHERE entry=47990;
UPDATE `creature_template` SET `spell1`=0,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=6.0,Mana_mod=6.0,unit_flags=33536,unit_flags2=33556480,AIName='',ScriptName='npc_isorath_shaman' WHERE entry=47991;
UPDATE `creature_template` SET `spell1`=91100,`spell2`=91134,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=25.0,Mana_mod=1.0,unit_flags=0,unit_flags2=2048,AIName='',ScriptName='npc_isorath_brain' WHERE entry=47960;
UPDATE `creature_template` SET `spell1`=89918,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=2.0,Mana_mod=1.0,unit_flags=0,unit_flags2=2048,AIName='',ScriptName='npc_isorath_tentacle' WHERE entry=48790;
UPDATE `creature_template` SET `spell1`=89918,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=2.0,Mana_mod=1.0,unit_flags=0,unit_flags2=2048,AIName='',ScriptName='npc_isorath_tentacle' WHERE entry=48794;
UPDATE `creature_template` SET `spell1`=79949,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=6.0,Mana_mod=6.0,unit_flags=33536,unit_flags2=2048,AIName='',ScriptName='npc_isorath_shaman' WHERE entry=48059;
UPDATE `creature_template` SET `spell1`=89918,`spell2`=0,`spell3`=0,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=8.0,Mana_mod=1.0,unit_flags=0,unit_flags2=2048,AIName='',ScriptName='npc_isorath_tentacle' WHERE entry=48796;
UPDATE `creature_template` SET npcflag=3,unit_flags=768,unit_flags2=2048 WHERE entry=47991;
UPDATE `creature_template` SET npcflag=3,unit_flags=768,unit_flags2=2048 WHERE entry=48059;
UPDATE `creature_template` SET unit_flags=768,unit_flags2=2048 WHERE entry=47990;
UPDATE `creature_template` SET unit_flags=768,unit_flags2=2048 WHERE entry=47996;
UPDATE `creature_template` SET VehicleId=1347,KillCredit1=0,KillCredit2=0 WHERE entry=48739;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_captive',unit_flags=768,npcflag=0 WHERE entry=48743;
UPDATE `creature_template` SET VehicleId=1352,KillCredit1=0,KillCredit2=0 WHERE entry=48790;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_captive',unit_flags=768,npcflag=0 WHERE entry=48789;
UPDATE `creature_template` SET VehicleId=1353,KillCredit1=0,KillCredit2=0 WHERE entry=48794;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_captive',unit_flags=768,npcflag=0 WHERE entry=48793;
UPDATE `creature_template` SET VehicleId=1354,KillCredit1=0,KillCredit2=0 WHERE entry=48796;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_captive',unit_flags=768,npcflag=0 WHERE entry=48795;
INSERT INTO `vehicle_template_accessory` (`entry`,`accessory_entry`,`seat_id`,`minion`,`description`,`summontype`,`summontimer`) VALUES
(48739,48743,0,1,'Shaman held by the tentacle',6,0),
(48790,48789,0,1,'Shaman held by the tentacle',6,0),
(48794,48793,0,1,'Shaman held by the tentacle',6,0),
(48796,48795,0,1,'Shaman held by the tentacle',6,0)
ON DUPLICATE KEY UPDATE `accessory_entry`=VALUES(`accessory_entry`),`seat_id`=VALUES(`seat_id`),`minion`=VALUES(`minion`),`description`=VALUES(`description`),`summontype`=VALUES(`summontype`),`summontimer`=VALUES(`summontimer`);
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_guardian',unit_flags=768,npcflag=3 WHERE entry=48731;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_guardian',unit_flags=768,npcflag=3 WHERE entry=48732;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_guardian',unit_flags=768,npcflag=3 WHERE entry=48733;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_guardian',unit_flags=768,npcflag=3 WHERE entry=48734;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_devoured',unit_flags=33555200,npcflag=0 WHERE entry=48108;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_ward',unit_flags=33555200,npcflag=0 WHERE entry=48161;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_thrall',unit_flags=768,npcflag=3 WHERE entry=48051;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_nightmare_actor',unit_flags=768,npcflag=0 WHERE entry=48005;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_nightmare_actor',unit_flags=768,npcflag=0 WHERE entry=48076;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_nightmare_actor',unit_flags=768,npcflag=0 WHERE entry=48079;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_nightmare_actor',unit_flags=768,npcflag=0 WHERE entry=48084;
UPDATE `creature_template` SET AIName='',ScriptName='npc_isorath_blood',`spell1`=89228,`spell2`=54580,`spell3`=9459,`spell4`=0,`spell5`=0,`spell6`=0,`spell7`=0,`spell8`=0,Health_mod=1.0,unit_flags=32768,unit_flags2=33556480 WHERE entry=47994;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(48051,0,0,'I bring you back from the brink of death, $Gbrother:sister;. We are in need of your aid!',12,0,100.0,1,0,0,'Thrall to Player'),
(48051,1,0,'NOBUNDO! NOOO!',12,0,100.0,0,0,0,'Thrall to Player'),
(48051,2,0,'You will die this day, Earthwarder! $n will see to it!',14,0,100.0,0,0,0,'Thrall to Player'),
(48051,3,0,'Aggra... this can''t be... this has gone too far...',12,0,100.0,0,0,0,'Thrall to Player'),
(48051,4,0,'Do something, you useless $r. My allies are giving their lives for you!',12,0,100.0,0,0,0,'Thrall to Player'),
(48051,5,0,'Muln falls! And the Earthen Ring dies with him.',12,0,100.0,0,0,0,'Thrall to Player'),
(48051,6,0,'You''ve failed us all, $n. Deathwing has won. The world is doomed.',12,0,100.0,0,0,0,'Thrall to Player'),
(48051,7,0,'We''re surrounded! Its defenses are too great. $n! Wake up!',12,0,100.0,0,0,0,'Thrall to Player'),
(48059,0,0,'Wake up! We need you, $n!',12,0,100.0,0,0,0,'Earthcaller Yevaa to Player')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(89444,'spell_isorath_death_prevention'),
(89655,'spell_isorath_death_prevention'),
(91017,'spell_isorath_healing'),
(91018,'spell_isorath_healing')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(89471,0,730,847.207,1040.03,-5.66212,5.17286),
(89659,0,0,-2738.46,-5003.31,-127.314,6.17126)
ON DUPLICATE KEY UPDATE `effIndex`=VALUES(`effIndex`),`target_map`=VALUES(`target_map`),`target_position_x`=VALUES(`target_position_x`),`target_position_y`=VALUES(`target_position_y`),`target_position_z`=VALUES(`target_position_z`),`target_orientation`=VALUES(`target_orientation`);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(5664,169,'Normal world'),
(5664,285,'The initial stomach ritual'),
(5664,290,'Awakened from the nightmare'),
(5664,287,'The revealed brain')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=26 AND SourceGroup IN(285,287,290) AND SourceEntry=5664;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,285,5664,0,0,9,0,27376,0,0,0,0,'','Iso''rath encounter stage'),
(26,285,5664,0,0,8,0,27377,0,0,1,0,'','Iso''rath encounter stage'),
(26,285,5664,0,1,28,0,27376,0,0,0,0,'','Iso''rath encounter stage'),
(26,285,5664,0,1,8,0,27377,0,0,1,0,'','Iso''rath encounter stage'),
(26,285,5664,0,2,8,0,27376,0,0,0,0,'','Iso''rath encounter stage'),
(26,285,5664,0,2,8,0,27377,0,0,1,0,'','Iso''rath encounter stage'),
(26,290,5664,0,0,28,0,27378,0,0,0,0,'','Iso''rath encounter stage'),
(26,290,5664,0,1,8,0,27378,0,0,0,0,'','Iso''rath encounter stage'),
(26,287,5664,0,0,9,0,27380,0,0,0,0,'','Iso''rath encounter stage'),
(26,287,5664,0,0,8,0,27379,0,0,0,0,'','Iso''rath encounter stage')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
