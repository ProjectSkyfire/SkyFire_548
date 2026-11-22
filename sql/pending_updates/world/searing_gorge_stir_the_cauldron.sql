-- Operation: Stir the Cauldron (28052) cannot be finished. The credit is given at the end of the flight of the
-- Brotherhood Flying Machine (47467), which Lanie Reed summons for the player (spell 88498, ridden at once) through the
-- second option of her menu (5967, "I'm ready to take the flight into the Cauldron!"). Her SmartAI did not handle that
-- option, the option was shown to everyone, and the machine was no vehicle (VehicleId 0), so the player could not ride it.
-- The option is shown only while the quest is taken. Script, vehicle id and speeds are as in Legends of Azeroth 5.4.8;
-- the source puts the quest condition on the first option, the taxi one, which is taken to be a shift by one.

UPDATE `creature_template` SET `VehicleId` = 1266, `speed_walk` = 4.8, `speed_run` = 4 WHERE `entry` = 47467;

UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcflag` = 1 WHERE `MenuID` = 5967 AND `OptionID` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2941 AND `source_type` = 0 AND `id` IN (3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2941, 0, 3, 4, 62, 0, 100, 0, 5967, 1, 0, 0, 0, 86, 88498, 0, 7, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lanie Reed - On Gossip Select - Cast Summon Brotherhood Flying Machine'),
(2941, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lanie Reed - On Gossip Select - Close Gossip');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 5967 AND `SourceEntry` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 5967, 1, 0, 0, 9, 0, 28052, 0, 0, 0, 0, 0, '', 'Lanie Reed - Flight into the Cauldron only with Operation: Stir the Cauldron');
