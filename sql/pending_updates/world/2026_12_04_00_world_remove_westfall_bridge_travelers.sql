-- Remove only the Transient and cart-pushing drifter at the Elwynn/Westfall bridge.
-- The other Westfall travelers and all Stormwind guards remain unchanged.
DELETE FROM `creature_formations` WHERE `leaderGUID`=167847 OR `memberGUID` IN (167847,167848);
DELETE a FROM `creature_addon` a JOIN `creature` c ON c.`guid`=a.`guid`
WHERE c.`map`=0 AND ((c.`guid`=167847 AND c.`id`=42383) OR (c.`guid`=167848 AND c.`id`=42400));
DELETE FROM `creature` WHERE `map`=0
AND ((`guid`=167847 AND `id`=42383) OR (`guid`=167848 AND `id`=42400));
-- Delete the removed pair's route only after its final addon reference is gone.
DELETE FROM `waypoint_data` WHERE `id`=1678470
AND NOT EXISTS (SELECT 1 FROM `creature_addon` WHERE `path_id`=1678470);
