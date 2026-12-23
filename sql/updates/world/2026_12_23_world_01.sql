-- Give passive villa patrols perception callbacks for their conditioned SmartAI events.
-- Preserve native SmartAI movement, formations, quest conditions and detection ranges.
START TRANSACTION;
UPDATE `creature_template` SET `ScriptName`='npc_kezan_villa_patrol' WHERE `entry` IN(35609,35613);
COMMIT;
