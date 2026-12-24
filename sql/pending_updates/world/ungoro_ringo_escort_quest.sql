-- Script and event flag of the Ringo escort.
UPDATE `creature_template` SET `ScriptName` = 'npc_ringo' WHERE `entry` = 9999;
UPDATE `quest_template` SET `SpecialFlags` = `SpecialFlags` | 2 WHERE `Id` = 24735;
