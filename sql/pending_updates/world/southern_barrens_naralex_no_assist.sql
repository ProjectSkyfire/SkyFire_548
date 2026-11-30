-- The Nightmare Scar (24601): Naralex helped the player against the Nightmare Stalkers (type flag 0x1000, aid players),
-- then evaded at once because he is immune to creatures, and the evade reset his ritual phase and counters, so the
-- Nightmare Mass never came. He does not fight in this event. Based on Legends of Azeroth 5.4.8.
UPDATE `creature_template` SET `type_flags` = `type_flags` & ~4096 WHERE `entry` = 37570;
