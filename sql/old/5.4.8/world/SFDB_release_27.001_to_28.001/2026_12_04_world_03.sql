-- Let the two travelers outside Furlbrow's barn wander near their home positions.
-- Use a small radius around the barn frontage; quest NPCs and guards are unchanged.
UPDATE `creature` SET `MovementType`=1,`spawndist`=3,`currentwaypoint`=0
WHERE `map`=0 AND ((`guid`=171901 AND `id`=42383) OR (`guid`=171918 AND `id`=42400));
