-- Keep the existing spawn positions and phases; enable bounded idle wandering.
UPDATE `creature` SET `MovementType` = 1, `spawndist` = 10
WHERE `map` = 860 AND `id` = 60411;
UPDATE `creature` SET `MovementType` = 1, `spawndist` = 5
WHERE `map` = 860 AND `id` = 54976;
