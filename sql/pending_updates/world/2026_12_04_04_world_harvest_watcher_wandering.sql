-- Implement local random wandering for stationary Harvest Watchers in Westfall's fields.
-- A three-yard radius matches the reference random movers and keeps them near their spawn points.
UPDATE `creature` SET `MovementType`=1, `spawndist`=3, `currentwaypoint`=0
WHERE `id`=114 AND `map`=0 AND `MovementType`=0 AND `spawndist`=0
AND `guid` IN (172141,172146,172155,172195,172259,172260,172261,172264,172265,172266,172268,172281,172282,172284,172287,172317,172320,172321,172322,172323,172324);
