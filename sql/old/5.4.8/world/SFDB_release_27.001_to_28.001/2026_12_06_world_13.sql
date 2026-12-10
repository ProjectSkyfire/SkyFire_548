-- Darkmoon Faire mage travel: one usable, localized offer per faction.
-- The native script calculates the level-scaled fare and checks payment before travel.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_darkmoon_faire_mystic_mage', `npcflag`=`npcflag`|1 WHERE `entry` IN (54334,55382);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (54334,55382) AND `event_type`=62 AND `event_param1` IN (12992,13124);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (12992,13124) AND `OptionID`<>0;
UPDATE `gossip_menu_option` SET `OptionType`=1, `OptionNpcflag`=1, `BoxCoded`=0,
 `BoxMoney`=25, `BoxText`='Travel to the faire staging area will cost:'
 WHERE `MenuID` IN (12992,13124) AND `OptionID`=0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (12992,13124);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,12992,0,0,0,12,0,75,0,0,0,0,0,'','Darkmoon Faire mage travel requires active event'),
(15,13124,0,0,0,12,0,75,0,0,0,0,0,'','Darkmoon Faire mage travel requires active event');
