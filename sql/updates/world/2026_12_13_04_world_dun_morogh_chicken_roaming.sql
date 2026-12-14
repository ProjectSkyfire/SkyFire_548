-- Dun Morogh Chicken (53568): restore local ground roaming.
-- MoP reference uses random movement with a three-yard wander distance.
SET NAMES utf8mb4;
UPDATE `creature` SET `MovementType`=1,`spawndist`=3 WHERE `id`=53568 AND `map`=0 AND `MovementType`=0 AND `spawndist`=0;
