-- The Slave Pens: the Wastewalker Captives (18206) are prisoners, but their template was hostile, unselectable and not
-- pacified, so a pull that touched them made them fight back while nobody could target them. They stay out of fights
-- as non-attackable, pacified prisoners. Based on Legends of Azeroth 5.4.8.
UPDATE `creature_template` SET `unit_flags` = 131138 WHERE `entry` = 18206 AND `unit_flags` = 33554496;
