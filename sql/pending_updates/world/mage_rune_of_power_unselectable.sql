-- Rune of Power (mage talent 116011): its ground creature (60199) was selectable and attackable, so creatures near the
-- spot attacked the rune and woke packs the group had not pulled. It stays unselectable. Based on Legends of Azeroth 5.4.8.
UPDATE `creature_template` SET `unit_flags` = 33555200, `unit_flags2` = 2048 WHERE `entry` = 60199 AND `unit_flags` = 0;
