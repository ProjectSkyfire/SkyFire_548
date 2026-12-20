-- Enable client pitch and aim-angle controls on the Necessary Roughness Buccaneer.
-- https://www.wowhead.com/mop-classic/quest=24502/necessary-roughness
-- Layout 452 has a controlling driver seat and adjustable aim angle/power.
START TRANSACTION;
UPDATE `creature_template` SET `VehicleId`=452 WHERE `entry`=37179;
COMMIT;
