-- Aura on the template hides every spawn.
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (6196, 34160, 38534, 38535);
