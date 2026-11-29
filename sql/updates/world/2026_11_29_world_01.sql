-- Supply the quest's water bucket when accepting The Only Homes We Have.
UPDATE `quest_template` SET `SourceItemId`=62508 WHERE `Id`=27804;

-- Keep the bucket reusable and remove it when the quest is rewarded.
UPDATE `item_template` SET `spellcharges_1`=0 WHERE `entry`=62508;
UPDATE `quest_template` SET `RequiredSourceItemId1`=62508, `RequiredSourceItemCount1`=1 WHERE `Id`=27804;

-- Villagers replenish used buckets while the player is fighting the village fires.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_firebeard_bucket_supplier' WHERE `entry` IN (46807,46922);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (87250,'spell_firebeard_douse_fire')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);

-- The destination-area effect may only select village fire targets.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=87250 AND `SourceGroup`=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`Comment`) VALUES
(13,1,87250,31,3,46849,'Douse Fire - village fire targets');
