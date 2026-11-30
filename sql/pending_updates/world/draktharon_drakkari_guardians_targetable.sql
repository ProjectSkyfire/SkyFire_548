-- Drak'Tharon Keep: the Drakkari Guardians (26620) are hostile elites, but their template and spawns carried
-- NOT_SELECTABLE (and the spawns NON_ATTACKABLE) without PACIFIED, so they could fight a group that could not target
-- them. LoA 5.4.8 has them selectable; other flag bits are kept. Spawn flags override the template when not zero.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~33554432 WHERE `entry` = 26620;
UPDATE `creature` SET `unit_flags` = `unit_flags` & ~33554434 WHERE `id` = 26620 AND `map` = 600;
