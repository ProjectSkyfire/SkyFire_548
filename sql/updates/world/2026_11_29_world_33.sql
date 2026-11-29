-- Restore the Gullet quest stages, Torth encounter and Night Terrors spirit realm.
-- Keep the flight master, services and event ownership independent of private encounters.
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=5.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=35.0,`baseattacktime`=2000,`modelid1`=35772,`modelid2`=0,AIName='',ScriptName='npc_gullet_torth' WHERE entry=47669;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=33263,`modelid2`=0,AIName='',ScriptName='npc_gullet_zaela' WHERE entry=47671;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=33263,`modelid2`=0 WHERE entry=47691;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35792,`modelid2`=0 WHERE entry=47723;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35809,`modelid2`=0 WHERE entry=47751;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=0.01,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=10702,`modelid2`=0,AIName='',ScriptName='npc_gullet_spirit' WHERE entry=47823;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=0.01,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=146,`modelid2`=0,AIName='',ScriptName='npc_gullet_spirit' WHERE entry=47824;
UPDATE `creature_template` SET `minlevel`=85,`maxlevel`=85,`Health_mod`=1.1,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35852,`modelid2`=0,AIName='',ScriptName='npc_gullet_uchek' WHERE entry=47826;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.1,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=35809,`modelid2`=0,AIName='',ScriptName='npc_gullet_shrine' WHERE entry=47838;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.1,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=35809,`modelid2`=0,AIName='',ScriptName='npc_gullet_shrine' WHERE entry=47839;
UPDATE `creature_template` SET `minlevel`=1,`maxlevel`=1,`Health_mod`=1.1,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=35809,`modelid2`=0,AIName='',ScriptName='npc_gullet_shrine' WHERE entry=47840;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry IN(47671,47826,47723,47751);
UPDATE `creature_template` SET unit_flags=unit_flags | 768 WHERE entry IN(47838,47839,47840);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(88983,'spell_gullet_purifying_light'),
(37638,'spell_gullet_torth_breath')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`MovementType`) VALUES
(1134800,47417,0,1,0,0,33263,0,-3697.530029,-5302.330078,35.866798,5.74213,300,0,0),
(1134801,47671,0,1,318,0,33263,0,-3496.030029,-4357.029785,212.102997,4.32842,300,0,0),
(1134802,47826,0,1,319,0,35852,0,-3443.76001,-4284.720215,208.567001,4.7822,300,0,0),
(1134803,47691,0,1,319,0,33263,0,-3496.01001,-4357.009766,212.106995,4.46804,300,0,0),
(1134804,47751,0,1,319,0,35809,0,-3491.100098,-4355.569824,212.839005,3.71755,300,0,0),
(1134805,47723,0,1,319,0,35792,0,-3489.850098,-4373.720215,210.574997,2.44346,300,0,0),
(1134806,47728,0,1,0,0,34542,0,-3671.280029,-4599.470215,145.042007,2.08056,300,0,0),
(1134807,47823,0,1,395,0,10702,0,-3411.110107,-4283.740234,209.669998,2.75953,300,3,1),
(1134808,47824,0,1,395,0,146,0,-3427.850098,-4188.629883,212.763,0.230286,300,3,1),
(1134809,47823,0,1,395,0,10702,0,-3440.590088,-4209.310059,212.445999,3.68876,300,3,1),
(1134810,47824,0,1,395,0,146,0,-3399.0,-4209.549805,207.360001,1.4631,300,3,1),
(1134811,47824,0,1,395,0,146,0,-3398.189941,-4227.080078,205.921997,4.61467,300,3,1),
(1134812,47824,0,1,395,0,146,0,-3392.689941,-4263.720215,203.906998,3.64551,300,3,1),
(1134813,47824,0,1,395,0,146,0,-3441.23999,-4223.310059,212.623001,4.93239,300,3,1),
(1134814,47824,0,1,395,0,146,0,-3451.699951,-4249.27002,213.104004,3.64729,300,3,1),
(1134815,47823,0,1,395,0,10702,0,-3443.870117,-4246.060059,212.423996,6.07253,300,3,1),
(1134816,47728,0,1,0,0,34542,0,-3699.879883,-4635.459961,140.044998,3.6276,300,0,0),
(1134817,47824,0,1,395,0,146,0,-3391.060059,-4288.129883,214.246994,5.58084,300,3,1),
(1134818,47823,0,1,395,0,10702,0,-3359.800049,-4232.080078,221.423996,5.12163,300,3,1),
(1134819,47824,0,1,395,0,146,0,-3374.25,-4263.72998,219.865005,5.66018,300,3,1),
(1134820,47824,0,1,395,0,146,0,-3480.469971,-4264.22998,205.210007,2.61881,300,3,1),
(1134821,47823,0,1,395,0,10702,0,-3509.090088,-4272.689941,204.889008,3.24881,300,3,1),
(1134822,47823,0,1,395,0,10702,0,-3384.969971,-4282.339844,216.287003,1.92902,300,3,1),
(1134823,47824,0,1,395,0,146,0,-3346.409912,-4238.47998,221.281998,2.8094,300,3,1),
(1134824,47823,0,1,395,0,10702,0,-3530.23999,-4244.240234,209.692001,5.54315,300,3,1),
(1134825,47824,0,1,395,0,146,0,-3529.030029,-4256.589844,207.194,5.62588,300,3,1),
(1134826,47824,0,1,395,0,146,0,-3516.47998,-4237.52002,212.763,1.1224,300,3,1),
(1134827,47823,0,1,395,0,10702,0,-3391.629883,-4207.209961,221.742004,2.80401,300,3,1),
(1134828,47824,0,1,395,0,146,0,-3526.860107,-4285.200195,206.072998,4.78028,300,3,1),
(1134829,47823,0,1,395,0,10702,0,-3515.47998,-4251.089844,213.505005,5.69192,300,3,1),
(1134830,47823,0,1,395,0,10702,0,-3497.889893,-4258.540039,204.199997,1.27351,300,3,1),
(1134831,47823,0,1,395,0,10702,0,-3360.47998,-4251.279785,221.570007,0.819383,300,3,1),
(1134832,47824,0,1,395,0,146,0,-3374.919922,-4219.009766,221.457993,4.73227,300,3,1),
(1134833,47728,0,1,0,0,0,0,-3735.939941,-4606.810059,151.919006,1.85808,500,0,0),
(1134834,47728,0,1,0,0,0,0,-3742.600098,-4584.209961,157.727997,2.0348,500,0,0),
(1134835,47728,0,1,0,0,0,0,-3759.439941,-4571.52002,167.104004,3.70769,500,0,0),
(1134836,47728,0,1,0,0,0,0,-3744.679932,-4551.180176,158.841995,2.20366,500,0,0),
(1134837,47728,0,1,0,0,0,0,-3772.219971,-4538.919922,160.098007,3.11472,500,0,0),
(1134838,47728,0,1,0,0,0,0,-3839.75,-4558.580078,158.888,4.90542,500,0,0),
(1134839,47728,0,1,0,0,0,0,-3829.969971,-4587.470215,156.102997,4.45382,500,0,0),
(1134840,47728,0,1,0,0,0,0,-3874.870117,-4590.189941,152.554993,4.31244,500,0,0),
(1134841,47728,0,1,0,0,0,0,-3869.25,-4616.509766,151.755997,6.23274,500,0,0),
(1134842,47728,0,1,0,0,0,0,-3841.949951,-4628.640137,156.207993,5.99712,500,0,0),
(1134843,47728,0,1,0,0,0,0,-3813.889893,-4634.149902,150.317001,0.385447,500,0,0),
(1134844,47728,0,1,0,0,0,0,-3777.22998,-4632.009766,149.037994,0.660336,500,0,0),
(1134845,47728,0,1,0,0,0,0,-3765.040039,-4613.899902,156.813995,1.37112,500,0,0),
(1134846,47728,0,1,0,0,0,0,-3783.340088,-4607.950195,152.628006,1.61067,500,0,0),
(1134847,47728,0,1,0,0,0,0,-3824.969971,-4463.02002,179.701996,1.64208,500,0,0),
(1134848,47728,0,1,0,0,0,0,-3820.590088,-4505.629883,166.626999,4.83865,500,0,0),
(1134849,47728,0,1,0,0,0,0,-3822.75,-4556.109863,162.100006,4.95254,500,0,0),
(1134850,47839,0,1,395,0,0,0,-3457.649902,-4202.220215,212.585999,0.0,60,0,0),
(1134851,47838,0,1,395,0,0,0,-3411.649902,-4238.350098,221.276001,0.0,60,0,0),
(1134852,47840,0,1,395,0,0,0,-3486.649902,-4240.910156,214.416,0.0,60,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`modelid`=VALUES(`modelid`),`equipment_id`=VALUES(`equipment_id`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`spawntimesecs`=VALUES(`spawntimesecs`),`spawndist`=VALUES(`spawndist`),`MovementType`=VALUES(`MovementType`);
UPDATE `quest_template` SET PrevQuestId=28123,NextQuestId=0,ExclusiveGroup=0,SourceItemId=0,Details='Narkrall''s drake Torth survived the failed attack on Thundermar, and now the creature is free from his former master.$B$BTorth seeks vengeance against the Dragonmaw, and has already strafed Bloodgulch once. He will keep returning until we skewer him for good. It is time to put the Demon Chain to work.$B$BTorth''s old nest is a small cave in the hills west of here that we have turned into a small camp called "The Gullet."$B$BMeet me at the Gullet and we will finish Torth off.',Objectives='Travel to the Gullet and speak with Zaela. Kill Torth.',OfferRewardText='Once free of the chain, Torth died rather than submit again. I admire the creature. I will have his hide fashioned into a set of armor. This much is clear to me now: The Dragonmaw cannot stand alone if the Alliance backs the Wildhammer. Narkrall proved that. And you have proven the might of the Horde, again and again. I will rebuild our drake wings and take up position outside the Bastion of Twilight. You should continue to help out here in the Gullet and elsewhere in the Highlands. ' WHERE Id=28133;
UPDATE `quest_template` SET PrevQuestId=28133,NextQuestId=0,ExclusiveGroup=0,SourceItemId=0,Details='So far as I can tell, the Glopgut Ogres right outside the cave here have not yet joined up with the Twilight''s Hammer. If we''re clever, we can turn the two groups against each other.$B$BLet''s roll with a little trick I learned in Silithus. First we''ll need to put together a set of cultist robes for you.$B$BHead south of here and kill some Twilight Windwarpers in the Twilight Breach. Aside from disrupting whatever they''re up to, it''ll give you a chance to collect garment scraps.',Objectives='Gather up 8 Twilight Garment Scraps.',OfferRewardText='What did you manage to get? I suppose we can piece something together from this. After all, you''re not joining the cult. We just need to fool a few ogres. ' WHERE Id=28147;
UPDATE `quest_template` SET PrevQuestId=28133,NextQuestId=0,ExclusiveGroup=0,SourceItemId=0,Details='You hear dem, $c? De voices from de cave. Dey want to talk, but dey ain''t got no breath.$B$BLet''s find a way to listen. De Twilight''s Hammer, dey talk to de wind. Go to de Twilight Breach south of here, and grab de Windspeaker Charm from de camp. It''ll be atop a stone pillar.$B$BWe''ll need us de breath of the elementals, too! Slay de Storm Vortexes and take what joo need.',Objectives='Collect a Windspeaker charm and 5 Breath of the Vortex.',OfferRewardText='Dat''s de stuff, mon! Now can you hear dem? De spirits, dey be talkin'', but dey say nothing nice. Let us bring dem to de light. ' WHERE Id=28149;
UPDATE `quest_template` SET PrevQuestId=28147,NextQuestId=0,ExclusiveGroup=0,SourceItemId=0,Details='Your disguise is ready, $n. Whenever you go north into Glopgut''s Hollow now, your Twilight''s Hammer regalia will fool the ogres.$B$BThe rest of the plan is simple: you kill a bunch of Glopgut ogres, and they blame the cult. Are you ready to create some havoc in the ogre camp? I thought so.',Objectives='Kill 10 Glopgut Ogres. Your Twilight''s Hammer disguise will automatically apply while inside Glopgut''s Hollow. ',OfferRewardText='Hah! I''m sure Twilight''s Hammer wanted to number those ogres among their ranks. Now they''ll probably have to fight them off instead. This is good, $n. With one well-placed $c we managed to do the work of a small army. I''ll let Warlord Krogg know of your work here! ' WHERE Id=28151;
UPDATE `quest_template` SET PrevQuestId=28149,NextQuestId=0,ExclusiveGroup=0,SourceItemId=0,Details='To see de spirits, we need a special light. A light that lights up one''s insides. De light of souls.$B$BTwilight''s Hammer uses dem to root out traitors after what we did to dem in Hyjal. Dey just gave one to de Glopgut ogres as a gift.$B$BInside de Glopgut Hollow to de north, you''ll find de great big brute Thog. He''s got him a Light of Souls. At least, he will until you take it from him.',Objectives='Get the Light of Souls from Glopgut''s Hollow.',OfferRewardText='Ah, dis be it, mon. We be ready to bring dem spirits out de shadows now. ' WHERE Id=28166;
UPDATE `quest_template` SET PrevQuestId=28166,NextQuestId=0,ExclusiveGroup=0,SourceItemId=67537,Details='Me friend Uchek is in de cave already. We set up three shrines inside. All you gotta do is flush out de bad juju from each one, mon.$B$BGo inside de cave here and talk to Uchek. He put you in a trance, put you in de spirit realm. Tread carefully! If you see a ghostly beast, you don''t be panicking. Shine de Light of Souls on de beast for a moment or two, and de light will send ''em away for good. De light will keep you safe. Now go cleanse de three shrines!',Objectives='Talk to Uchek in The Gullet. From the spirit realm, use your Light of Souls to keep yourself safe while you visit the three shrines inside the cave.',OfferRewardText='You see! De dead be nothing to be scared of. You brought de light to de darkness, mon, and never flinched. We can use dis cave now as a base of operations in de northern Highlands. You''re de best, $n! ' WHERE Id=28170;
DELETE FROM `creature_queststarter` WHERE quest IN(28133,28147,28149,28151,28166,28170);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(47417,28133),
(47671,28133),
(47723,28147),
(47751,28149),
(47723,28151),
(47751,28166),
(47751,28170)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `creature_questender` WHERE quest IN(28133,28147,28149,28151,28166,28170);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(47671,28133),
(47723,28147),
(47751,28149),
(47723,28151),
(47751,28166),
(47751,28170)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(19,20) AND SourceEntry IN(28133,28147,28149,28151,28166,28170);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=26 AND SourceGroup IN(318,319) AND SourceEntry IN(4922,5139);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=26 AND SourceGroup=169 AND SourceEntry=5139 AND ConditionTypeOrReference=1 AND ConditionValue1=88981 AND NegativeCondition=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,28133,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(19,0,28133,0,0,8,0,28123,0,0,0,0,'','Gullet progression'),
(20,0,28133,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(20,0,28133,0,0,8,0,28123,0,0,0,0,'','Gullet progression'),
(19,0,28147,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(19,0,28147,0,0,8,0,28133,0,0,0,0,'','Gullet progression'),
(20,0,28147,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(20,0,28147,0,0,8,0,28133,0,0,0,0,'','Gullet progression'),
(19,0,28149,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(19,0,28149,0,0,8,0,28133,0,0,0,0,'','Gullet progression'),
(20,0,28149,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(20,0,28149,0,0,8,0,28133,0,0,0,0,'','Gullet progression'),
(19,0,28151,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(19,0,28151,0,0,8,0,28147,0,0,0,0,'','Gullet progression'),
(20,0,28151,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(20,0,28151,0,0,8,0,28147,0,0,0,0,'','Gullet progression'),
(19,0,28166,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(19,0,28166,0,0,8,0,28149,0,0,0,0,'','Gullet progression'),
(20,0,28166,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(20,0,28166,0,0,8,0,28149,0,0,0,0,'','Gullet progression'),
(19,0,28170,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(19,0,28170,0,0,8,0,28166,0,0,0,0,'','Gullet progression'),
(20,0,28170,0,0,6,0,67,0,0,0,0,'','Gullet progression'),
(20,0,28170,0,0,8,0,28166,0,0,0,0,'','Gullet progression'),
(26,318,4922,0,0,6,0,67,0,0,0,0,'','Gullet phase'),
(26,318,4922,0,0,8,0,28123,0,0,0,0,'','Gullet phase'),
(26,318,4922,0,0,8,0,28133,0,0,1,0,'','Gullet phase'),
(26,319,4922,0,0,6,0,67,0,0,0,0,'','Gullet phase'),
(26,319,4922,0,0,8,0,28133,0,0,0,0,'','Gullet phase'),
(26,319,4922,0,0,1,0,88981,0,0,1,0,'','Gullet phase'),
(26,318,5139,0,0,6,0,67,0,0,0,0,'','Gullet phase'),
(26,318,5139,0,0,8,0,28123,0,0,0,0,'','Gullet phase'),
(26,318,5139,0,0,8,0,28133,0,0,1,0,'','Gullet phase'),
(26,319,5139,0,0,6,0,67,0,0,0,0,'','Gullet phase'),
(26,319,5139,0,0,8,0,28133,0,0,0,0,'','Gullet phase'),
(26,319,5139,0,0,1,0,88981,0,0,1,0,'','Gullet phase'),
(26,169,5139,0,0,1,0,88981,0,0,1,0,'','Leave normal world during spirit trance')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4922,169,'Normal world'),
(4922,318,'Torth confrontation'),
(4922,319,'The Gullet established'),
(5139,169,'Normal world'),
(5139,318,'Torth confrontation'),
(5139,319,'The Gullet established')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
UPDATE `creature_template` SET lootid=47728,AIName='CombatAI',`minlevel`=84,`maxlevel`=84,`Health_mod`=0.8,`mindmg`=3097.0,`maxdmg`=5266.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=34542,`modelid2`=0,`InhabitType`=3,`spell1`=90046,`spell2`=0,`spell3`=0,`spell4`=0 WHERE entry=47728;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(47728,63089,-30,1,0,1,1),
(47728,60485,80,1,1,1,1),
(47728,60486,20,1,1,1,1),
(47728,52328,13,1,0,1,1)
ON DUPLICATE KEY UPDATE `item`=VALUES(`item`),`ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`),`lootmode`=VALUES(`lootmode`),`groupid`=VALUES(`groupid`),`mincountOrRef`=VALUES(`mincountOrRef`),`maxcount`=VALUES(`maxcount`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId IN(1,4) AND SourceEntry IN(63089,63107) AND SourceGroup IN(47728,35735);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(1,47728,63089,0,0,9,0,28149,0,0,0,0,'','Breath only during Whispers in the Wind'),
(4,35735,63107,0,0,9,0,28166,0,0,0,0,'','Nightlight only during Thog quest')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
