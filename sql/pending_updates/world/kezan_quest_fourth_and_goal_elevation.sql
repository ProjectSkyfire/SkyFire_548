-- Use the retail goal vehicle layout with its 30-to-45-degree kick elevation limits.
-- https://www.wowhead.com/mop-classic/quest=28414/fourth-and-goal
-- Layout 579 and driver seat 6806 match the captured Fourth and Goal vehicle.
START TRANSACTION;
UPDATE `creature_template` SET `VehicleId`=579 WHERE `entry`=37213;
COMMIT;
