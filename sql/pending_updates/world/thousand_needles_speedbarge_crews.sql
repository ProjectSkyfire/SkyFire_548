-- Immune to NPCs (512), as in the 5.4.8 templates.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 512 WHERE `entry` IN (40776, 40777, 40778, 40779) AND (`unit_flags` & 512) = 0;
