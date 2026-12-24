-- Ruins of Taurajo: Krulmoo Fullmoon, Yonada, Dranh and Omusa Thunderhorn lie dead in the ruined camp, but still
-- trained, sold goods and offered flights. Keep only the gossip of the two bodies that have a menu text.
UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` IN (3703, 10378);
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` IN (5944, 6387);
