-- Abrogar Dusthoof (71483) and Mokimo the Strong (59959) are each spawned twice at the very same spot on map 870.
-- guid 8155726 repeats guid 1044, guid 8155706 repeats guid 1036 (same position, phase and spawn mask).
DELETE FROM `creature` WHERE `guid` = 8155726 AND `id` = 71483;
DELETE FROM `creature` WHERE `guid` = 8155706 AND `id` = 59959;
