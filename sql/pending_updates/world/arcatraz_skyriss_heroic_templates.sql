-- Harbinger Skyriss pointed at the heroic template of his illusion (health modifier 8, normal loot) and the
-- 33% illusion at his own (health modifier 33, heroic loot).
UPDATE `creature_template` SET `difficulty_entry_1` = 21599 WHERE `entry` = 20912;
UPDATE `creature_template` SET `difficulty_entry_1` = 21601 WHERE `entry` = 21467;
UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` = 21601;

-- The boss' heroic money sat on the illusion's heroic template.
UPDATE `creature_template` SET `mingold` = 9588, `maxgold` = 12532 WHERE `entry` = 21599;
UPDATE `creature_template` SET `mingold` = 0, `maxgold` = 0 WHERE `entry` = 21601;
