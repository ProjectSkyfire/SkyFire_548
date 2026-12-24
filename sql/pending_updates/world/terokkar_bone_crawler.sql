-- Not selectable and civilian flags, and burrowed spawns that nothing stands up in combat.
UPDATE `creature_template` SET `unit_flags` = 0, `flags_extra` = 0 WHERE `entry` = 21849;
UPDATE `creature_template_addon` SET `bytes1` = 0, `auras` = NULL WHERE `entry` = 21849;
UPDATE `creature_addon` SET `bytes1` = 0, `auras` = NULL WHERE `guid` = 76451;
