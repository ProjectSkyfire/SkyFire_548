-- Implement Living Air combat for Fanning the Flames (29523).
-- Original build 18019: spawn 73825 channels 109062; combat casts
-- Lightning Bolt 73212 and Lightning 108693. Keep normal quest-item loot.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=54631;
DELETE FROM `smart_scripts` WHERE `entryorguid`=54631 AND `source_type`=0;
INSERT INTO `smart_scripts` (`id`,`link`,`comment`,`target_o`,`target_x`,`target_y`,`target_z`,`event_type`,`action_type`,`entryorguid`,`event_flags`,`source_type`,`target_type`,`event_chance`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_param1`,`target_param2`,`target_param3`,`event_phase_mask`) VALUES
(0,0,'Living Air - summoned - channel lightning at shrine (retail 18019)',0,0,0,0,54,11,54631,0,0,19,100,0,0,0,0,0,109062,0,0,0,0,0,41200,30,0,0),
(1,0,'Living Air - combat - Lightning Bolt (retail 18019)',0,0,0,0,0,11,54631,0,0,2,100,3000,3000,4000,5000,0,73212,0,0,0,0,0,0,0,0,0),
(2,0,'Living Air - combat - Lightning (retail 18019)',0,0,0,0,0,11,54631,0,0,2,100,7000,7000,8000,10000,0,108693,0,0,0,0,0,0,0,0,0);
-- Keep one root at each existing map/phase/position; remove duplicated
-- capture imports, preserving the original placement and quest loot.
DELETE FROM `gameobject` WHERE `id`=209326 AND `map`=860 AND `guid` IN (88274,88286,88293,88294,88295,88317,88320,88321,88322);
-- Bind the Wind Stone dummy effect to the shrine trigger, independent of
-- the player's selected target.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=106299;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,106299,0,0,31,0,3,41200,0,0,0,0,'','Wind Stone - target the shrine trigger');
