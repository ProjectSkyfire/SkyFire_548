-- Restore the paid battle-pet healing service at stable masters.
-- Keep hunter stabling and existing gossip options.
INSERT INTO `gossip_menu_option`
 (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionType`,`OptionNpcflag`,`BoxMoney`,`BoxText`,`VerifiedBuild`)
SELECT m.menu, COALESCE(o.last_option+1,0), 0, 'I would like to heal and revive my battle pets.',
 21,4194304,1000,'Heal and revive your battle pets for 10 silver?',18414
FROM (SELECT DISTINCT `gossip_menu_id` AS menu FROM `creature_template` WHERE `npcflag` & 4194304) m
LEFT JOIN (SELECT `MenuID`,MAX(`OptionID`) AS last_option FROM `gossip_menu_option` GROUP BY `MenuID`) o ON o.MenuID=m.menu
WHERE NOT EXISTS (SELECT 1 FROM `gossip_menu_option` e WHERE e.MenuID=m.menu AND e.OptionType=21);

-- Only players who learned Battle Pet Training can see the service.
INSERT INTO `conditions`
 (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionValue1`,`Comment`)
SELECT 15,o.MenuID,o.OptionID,25,119467,'Stable master battle-pet healing requires Battle Pet Training'
FROM `gossip_menu_option` o
WHERE o.OptionType=21 AND o.OptionNpcflag=4194304
 AND NOT EXISTS (SELECT 1 FROM `conditions` c WHERE c.SourceTypeOrReferenceId=15
  AND c.SourceGroup=o.MenuID AND c.SourceEntry=o.OptionID AND c.ConditionTypeOrReference=25 AND c.ConditionValue1=119467);
