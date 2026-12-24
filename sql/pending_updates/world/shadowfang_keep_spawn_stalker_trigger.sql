-- Springvale Spawn Stalker (50611), the unselectable spawn marker in Shadowfang Keep, still joined fights after it
-- got IMMUNE_TO_PC and NON_ATTACKABLE (shadowfang_spawn_stalker.sql): without the trigger flag the core creates it
-- aggressive, so groups were attacked by an enemy they could not see or target. A trigger is created passive
-- (flags_extra was 0, so 128 sets only the trigger flag).
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 50611;
