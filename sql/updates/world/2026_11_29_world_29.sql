-- Restore complete faction squads and the Dragonmaw gate demolition.
-- Closed barriers are phased per quest state; other players keep their own encounter.
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_squad',`minlevel`=84,`maxlevel`=84,`Health_mod`=3.5,`mindmg`=3097.0,`maxdmg`=5266.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35725,`modelid2`=0 WHERE entry=47611;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_squad',`minlevel`=85,`maxlevel`=85,`Health_mod`=3.5,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=55.0,`baseattacktime`=2000,`modelid1`=30315,`modelid2`=0 WHERE entry=47374;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_commander' WHERE entry=47592;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_commander' WHERE entry=47493;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_attacker' WHERE entry=47406;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=84,`maxlevel`=84,`Health_mod`=3.5,`mindmg`=3097.0,`maxdmg`=5266.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=35729,`modelid2`=0 WHERE entry=47612;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=1,`maxlevel`=1,`Health_mod`=3.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=35727,`modelid2`=0 WHERE entry=47613;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=1,`maxlevel`=1,`Health_mod`=3.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=35726,`modelid2`=0 WHERE entry=47614;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=1,`maxlevel`=1,`Health_mod`=5.0,`mindmg`=8.0,`maxdmg`=15.0,`dmg_multiplier`=1.0,`baseattacktime`=2000,`modelid1`=35728,`modelid2`=0 WHERE entry=47615;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=85,`maxlevel`=85,`Health_mod`=3.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=30312,`modelid2`=0 WHERE entry=47495;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=85,`maxlevel`=85,`Health_mod`=2.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=30316,`modelid2`=0 WHERE entry=47496;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=85,`maxlevel`=85,`Health_mod`=2.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=30314,`modelid2`=0 WHERE entry=47497;
UPDATE `creature_template` SET AIName='',ScriptName='npc_grim_batol_member',`minlevel`=85,`maxlevel`=85,`Health_mod`=2.0,`mindmg`=4328.0,`maxdmg`=7359.0,`dmg_multiplier`=7.0,`baseattacktime`=2000,`modelid1`=30313,`modelid2`=0 WHERE entry=47498;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=47611;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=47374;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=47592;
UPDATE `creature_template` SET npcflag=npcflag | 3 WHERE entry=47493;
UPDATE `quest_template` SET SourceSpellId=0 WHERE Id=28108;
UPDATE `quest_template` SET SourceSpellId=0 WHERE Id=28109;
UPDATE `quest_template` SET SourceSpellId=0 WHERE Id=28092;
UPDATE `quest_template` SET SourceSpellId=0 WHERE Id=28093;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(88649,'spell_grim_batol_gate_explosion')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(47592,0,0,'They''re already assembled. I''m trusting you to secure the route to Grim Batol. Don''t let me down.',12,0,100.0,1,0,0,'Grim Batol squad orders'),
(47611,0,0,'Lead the way.',12,0,100.0,0,0,0,'Grim Batol squad orders'),
(47374,0,0,'Lead the way.',12,0,100.0,0,0,0,'Grim Batol squad orders'),
(47611,1,0,'Break out the gatestone. Open this thing up.',12,0,100.0,22,0,0,'Grim Batol squad orders'),
(47374,1,0,'Break out the gatestone. Open this thing up.',12,0,100.0,22,0,0,'Grim Batol squad orders'),
(47611,2,0,'It''s never easy, is it? That''s alright, we came prepared.',12,0,100.0,1,0,0,'Grim Batol squad orders'),
(47374,2,0,'It''s never easy, is it? That''s alright, we came prepared.',12,0,100.0,1,0,0,'Grim Batol squad orders'),
(47611,3,0,'Blow it open. There isn''t a problem that some explosives can''t solve.',12,0,100.0,22,0,0,'Grim Batol squad orders'),
(47374,3,0,'Blow it open. There isn''t a problem that some explosives can''t solve.',12,0,100.0,22,0,0,'Grim Batol squad orders'),
(47611,4,0,'Awaiting your orders.',12,0,100.0,0,0,0,'Grim Batol squad orders'),
(47374,4,0,'Awaiting your orders.',12,0,100.0,0,0,0,'Grim Batol squad orders'),
(47611,5,0,'Good working with you.',12,0,100.0,22,0,0,'Grim Batol squad orders'),
(47374,5,0,'Good working with you.',12,0,100.0,22,0,0,'Grim Batol squad orders'),
(47612,0,0,'On it.',12,0,100.0,5,0,0,'Grim Batol squad orders'),
(47612,1,0,'Almost done.',12,0,100.0,0,0,0,'Grim Batol squad orders'),
(47612,2,0,'See you around!',12,0,100.0,22,0,0,'Grim Batol squad orders')
ON DUPLICATE KEY UPDATE `groupid`=VALUES(`groupid`),`id`=VALUES(`id`),`text`=VALUES(`text`),`type`=VALUES(`type`),`language`=VALUES(`language`),`probability`=VALUES(`probability`),`emote`=VALUES(`emote`),`duration`=VALUES(`duration`),`sound`=VALUES(`sound`),`comment`=VALUES(`comment`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(1134300,206657,0,1,316,0,-3970.159912,-3970.199951,176.871994,-0.698131,0.0,0.0,-0.34202,0.939693,300,255,1),
(1134301,206657,0,1,316,0,-3987.379883,-4002.610107,174.962006,2.51327,0.0,0.0,0.951056,0.309017,300,255,1)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`),`map`=VALUES(`map`),`spawnMask`=VALUES(`spawnMask`),`phaseId`=VALUES(`phaseId`),`phaseGroup`=VALUES(`phaseGroup`),`position_x`=VALUES(`position_x`),`position_y`=VALUES(`position_y`),`position_z`=VALUES(`position_z`),`orientation`=VALUES(`orientation`),`rotation0`=VALUES(`rotation0`),`rotation1`=VALUES(`rotation1`),`rotation2`=VALUES(`rotation2`),`rotation3`=VALUES(`rotation3`),`spawntimesecs`=VALUES(`spawntimesecs`),`animprogress`=VALUES(`animprogress`),`state`=VALUES(`state`);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(4922,169,'Normal world'),
(4922,316,'Dragonmaw gate before demolition'),
(5462,169,'Normal world'),
(5462,316,'Dragonmaw gate before demolition'),
(1037,169,'Normal world'),
(1037,316,'Dragonmaw gate before demolition')
ON DUPLICATE KEY UPDATE `PhaseId`=VALUES(`PhaseId`),`Comment`=VALUES(`Comment`);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=26 AND SourceGroup=316 AND SourceEntry IN(4922,5462,1037);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,316,4922,0,0,6,0,469,0,0,0,0,'','Dragonmaw gate stage'),
(26,316,4922,0,0,28,0,28108,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,4922,0,0,8,0,28108,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,4922,0,1,6,0,67,0,0,0,0,'','Dragonmaw gate stage'),
(26,316,4922,0,1,28,0,28092,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,4922,0,1,8,0,28092,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,5462,0,0,6,0,469,0,0,0,0,'','Dragonmaw gate stage'),
(26,316,5462,0,0,28,0,28108,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,5462,0,0,8,0,28108,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,5462,0,1,6,0,67,0,0,0,0,'','Dragonmaw gate stage'),
(26,316,5462,0,1,28,0,28092,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,5462,0,1,8,0,28092,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,1037,0,0,6,0,469,0,0,0,0,'','Dragonmaw gate stage'),
(26,316,1037,0,0,28,0,28108,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,1037,0,0,8,0,28108,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,1037,0,1,6,0,67,0,0,0,0,'','Dragonmaw gate stage'),
(26,316,1037,0,1,28,0,28092,0,0,1,0,'','Dragonmaw gate stage'),
(26,316,1037,0,1,8,0,28092,0,0,1,0,'','Dragonmaw gate stage')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`),`SourceEntry`=VALUES(`SourceEntry`),`SourceId`=VALUES(`SourceId`),`ElseGroup`=VALUES(`ElseGroup`),`ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`),`ConditionTarget`=VALUES(`ConditionTarget`),`ConditionValue1`=VALUES(`ConditionValue1`),`ConditionValue2`=VALUES(`ConditionValue2`),`ConditionValue3`=VALUES(`ConditionValue3`),`NegativeCondition`=VALUES(`NegativeCondition`),`ErrorTextId`=VALUES(`ErrorTextId`),`ScriptName`=VALUES(`ScriptName`),`Comment`=VALUES(`Comment`);
