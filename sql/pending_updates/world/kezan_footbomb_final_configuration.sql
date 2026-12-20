-- Keep the final Kezan footbomb settings after all earlier promoted updates.
-- https://www.wowhead.com/mop-classic/quest=24502/necessary-roughness
-- https://www.wowhead.com/mop-classic/quest=28414/fourth-and-goal
START TRANSACTION;
UPDATE `creature_template` SET `VehicleId`=452 WHERE `entry`=37179;
UPDATE `creature_template` SET `VehicleId`=579 WHERE `entry`=37213;
DELETE FROM `spell_target_position` WHERE `id`=70015 AND `effIndex`=0;
COMMIT;
