-- The Way of the Tushui: captured build 18019 cave phase and actor roles.
UPDATE `creature_template` SET `ScriptName`='npc_tushui_aysa_guide' WHERE `entry`=59652;
UPDATE `creature_template` SET `ScriptName`='npc_tushui_master_shang_xi' WHERE `entry`=54608;
UPDATE `creature_template` SET `ScriptName`='npc_tushui_troublemaker' WHERE `entry` IN (59637,61801);
UPDATE `creature_template` SET `ScriptName`='npc_tushui_cave_monk' WHERE `entry`=59649;

-- Aysa's second ordinary placement belongs inside the cave after meditation,
-- rather than down the hillside beside the initial quest giver.
UPDATE `creature` SET `position_x`=1135.158,`position_y`=3432.9878,`position_z`=105.61555,
    `orientation`=3.389939 WHERE `guid`=224522 AND `id`=54567 AND `map`=860;
UPDATE `creature` SET `phaseId`=838 WHERE `guid`=224599 AND `id`=59642 AND `map`=860;

DELETE FROM `phase_area` WHERE `AreaId`=5848 AND `PhaseId`=838;
INSERT INTO `phase_area` (`AreaId`,`PhaseId`) VALUES (5848,838);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=838 AND `SourceEntry`=5848;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,
    `ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,
    `NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,838,5848,0,0,9,0,29414,0,0,0,0,0,'','Tushui cave attack phase while quest 29414 is incomplete'),
(26,838,5848,0,0,36,0,0,0,0,0,0,0,'','Tushui cave attack phase while alive');

-- Preserve the existing Lorvo introduction (54567 group 0).
DELETE FROM `creature_text` WHERE (`entry` IN (59652,54856)) OR (`entry`=54567 AND `groupid`=1);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(59652,0,0,'Meet me up in the cave if you would, friend.',12,0,100,0,0,27397,'Tushui approach - retail 18019'),
(54567,1,0,'And so our path lays before us. Speak to Master Shang Xi, he will tell you what comes next.',12,0,100,0,0,27399,'Tushui completed cave Aysa - retail 18019'),
(54856,0,0,'Master Li Fei''s voice echoes, "The way of the Tushui... enlightenment through patience and meditation... the principled life."',16,0,100,0,0,0,'Tushui spirit - retail 18019'),
(54856,1,0,'Master Li Fei''s voice echoes, "It is good to see you again, Aysa. You''ve come with respect, and so I shall give you the answers you seek."',16,0,100,0,0,0,'Tushui spirit - retail 18019'),
(54856,2,0,'Master Li Fei''s voice echoes, "Huo, the spirit of fire, is known for his hunger. He wants for tinder to eat. He needs the caress of the wind to rouse him."',16,0,100,0,0,0,'Tushui spirit - retail 18019'),
(54856,3,0,'Master Li Fei''s voice echoes, "If you find these things and bring them to his cave, on the far side of Wu-Song Village, you will face a challenge within."',16,0,100,0,0,0,'Tushui spirit - retail 18019'),
(54856,4,0,'Master Li Fei''s voice echoes, "Overcome that challenge, and you shall be graced by Huo''s presence. Rekindle his flame, and if your spirit is pure, he shall follow you."',16,0,100,0,0,0,'Tushui spirit - retail 18019'),
(54856,5,0,'Master Li Fei''s voice echoes, "Go, children. We shall meet again very soon."',16,0,100,0,0,0,'Tushui spirit - retail 18019'),
(54856,6,0,'Master Li Fei fades away.',16,0,100,0,0,0,'Tushui spirit - retail 18019');
