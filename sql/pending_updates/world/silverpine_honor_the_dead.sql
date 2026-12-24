-- The Veteran Forsaken Trooper corpses hand out the Forsaken Insignia when clicked.
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 45197;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 45197;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(45197, 84177, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 45197 AND `SourceEntry` = 84177;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 45197, 84177, 0, 0, 9, 0, 27180, 0, 0, 0, 0, 0, '', 'Spellclick allow only if quest objective is not complete');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45197 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(45197, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 56, 60862, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'q27180 - additem'),
(45197, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'q27180 - despawn');
