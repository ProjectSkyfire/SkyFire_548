-- Build 18019: touching the skunk pool applies 102939 on entry to either
-- trigger 6988 or 6989; the aura remains until both volumes have been left.
-- Bind the five cursed pools to the shared position-based entry/exit script.
DELETE FROM `areatrigger_scripts` WHERE `entry` IN (6987,6988,6989,6990,6991,7012);
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(6987,'at_wandering_isle_pool_curse'),
(6988,'at_wandering_isle_pool_curse'),
(6989,'at_wandering_isle_pool_curse'),
(6990,'at_wandering_isle_pool_curse'),
(6991,'at_wandering_isle_pool_curse'),
(7012,'at_wandering_isle_pool_curse');
