-- Same immunity (unit_flags 0x100 and 0x200) as Koltira Deathweaver.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 768 WHERE `entry` = 44453;
