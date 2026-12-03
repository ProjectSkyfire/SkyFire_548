-- Goldshire class abilities are learned automatically in 5.4.8.
-- Preserve generic trainer flags used by talent/spec resets; remove paid spells.
UPDATE `creature_template` SET `npcflag`=`npcflag` & ~32
WHERE `entry` IN (328,377,906,913,917,927,46983);
UPDATE `creature` SET `npcflag`=`npcflag` & ~32
WHERE `id` IN (328,377,906,913,917,927,46983) AND `npcflag`<>0;
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (381,4649,4661,4664,4666,4667,11817) AND `OptionType`=5;
DELETE FROM `npc_trainer` WHERE `entry` IN (328,377,906,913,917,927,46983);

-- Menu 11817 is shared by hunter trainers: greet hunters instead of rejecting them.
INSERT INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (11817,16570,0)
ON DUPLICATE KEY UPDATE `TextID`=VALUES(`TextID`);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=14 AND `SourceGroup`=11817
AND `SourceEntry` IN (16569,16570) AND `SourceId`=0 AND `ConditionTypeOrReference`=15 AND `ConditionTarget`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(14,11817,16570,0,0,15,0,4,0,0,0,0,0,'','Hunter trainer greeting: player is a hunter'),
(14,11817,16569,0,0,15,0,4,0,0,1,0,0,'','Hunter trainer rejection: player is not a hunter');

-- Keryn's letter choice must match the rogue trainer script's eligibility checks.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=381 AND `SourceEntry`=4 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,381,4,0,0,15,0,8,0,0,0,0,0,'','Keryn letter: rogue only'),
(15,381,4,0,0,27,0,24,3,0,0,0,0,'','Keryn letter: level 24 or higher'),
(15,381,4,0,0,2,0,17126,1,0,1,0,0,'','Keryn letter: no Elegant Letter in inventory'),
(15,381,4,0,0,8,0,6681,0,0,1,0,0,'','Keryn letter: quest 6681 has not been rewarded');
