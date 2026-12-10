-- Pool Pony Rescue: stranded laborers must be selectable for the targeted quest item.
-- Restore the base flags; water-rescue targets must be living NPCs.
-- Immunity to player assistance would also block the rescue spell.
UPDATE `creature_template` SET `unit_flags` = 33280, `unit_flags2` = 2048, `dynamicflags` = 0 WHERE `entry` = 49548;

-- Permanent Feign Death makes the client reject the targeted rescue item.
-- Remove it only from the low-lying rescue spawns, preserving platform actors.
UPDATE `creature_addon` SET `auras` = TRIM(REPLACE(CONCAT(' ', `auras`, ' '), ' 29266 ', ' '))
WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 49548 AND `map` = 0 AND `position_z` < 10);
