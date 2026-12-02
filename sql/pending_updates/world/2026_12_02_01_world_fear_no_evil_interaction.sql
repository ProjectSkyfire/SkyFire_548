-- Injured Stormwind Infantry are rescue targets, not quest givers.
-- Existing spell-click conditions require an incomplete Fear No Evil quest.
-- Remove the unrelated questgiver cursor while preserving spell-click for
-- players who still need rescue credit and all existing rescue SmartAI.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` = 50047;
UPDATE `creature` SET `npcflag` = `npcflag` & ~2 WHERE `id` = 50047 AND `npcflag` <> 0;
