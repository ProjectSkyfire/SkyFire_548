-- Restore Steam Pressure and separate roof seats for Keeshan and his gun.
UPDATE `creature_template` SET `unit_class` = 4, `VehicleId` = 435 WHERE `entry` = 43734;
UPDATE `creature_template` SET `VehicleId` = 0, `AIName` = '', `ScriptName` = 'npc_redridge_tank_passenger' WHERE `entry` = 43745;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_redridge_tank_passenger' WHERE `entry` = 43744;
