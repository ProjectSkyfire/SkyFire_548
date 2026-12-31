-- SmartAI rows with a difficulty bit are only loaded inside a dungeon or raid map (SmartScript::FillScript). Riverblade
-- Chieftain, Mogujia Soul-Caller, Farraki Sand-Stormer and Shan'ze Stonebender only spawn on map 870, so these casts
-- never ran. Clear the difficulty bit and keep the no-repeat bit.
UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `entryorguid` = 59715 AND `id` IN (0, 1) AND `event_flags` = 2;
UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `entryorguid` = 59797 AND `id` IN (0, 1) AND `event_flags` = 2;
UPDATE `smart_scripts` SET `event_flags` = 1 WHERE `source_type` = 0 AND `entryorguid` = 63673 AND `id` = 0 AND `event_flags` = 3;
UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `entryorguid` = 63673 AND `id` = 1 AND `event_flags` = 2;
UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `entryorguid` = 66315 AND `id` = 0 AND `event_flags` = 2;
