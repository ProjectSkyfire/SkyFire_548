-- Median damage of their level and class.
UPDATE `creature_template` SET `mindmg` = 85, `maxdmg` = 112, `attackpower` = 196 WHERE `entry` = 6505;   -- Ravasaur, 48
UPDATE `creature_template` SET `mindmg` = 85, `maxdmg` = 112, `attackpower` = 206 WHERE `entry` = 38214;  -- Pack of Juvenile Bloodpetals, 50
UPDATE `creature_template` SET `mindmg` = 92, `maxdmg` = 122, `attackpower` = 224 WHERE `entry` = 38254;  -- Steaming Fury, 53
UPDATE `creature_template` SET `mindmg` = 96, `maxdmg` = 127, `attackpower` = 228 WHERE `entry` IN (38307, 38708);  -- Gormashh, Devilsaur Queen, 54
UPDATE `creature_template` SET `mindmg` = 94, `maxdmg` = 125, `attackpower` = 228 WHERE `entry` IN (38329, 38346);  -- Durrin Direshovel, Devilsaur Queen, 55

-- Gorishi Fledgling Colossus: the damage of the Gorishi Stinger.
UPDATE `creature_template` SET `mindmg` = 89, `maxdmg` = 119, `attackpower` = 218 WHERE `entry` = 38305;
