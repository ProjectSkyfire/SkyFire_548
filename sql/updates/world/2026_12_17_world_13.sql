-- Restore local roaming for the Cape parrots and Mistvale gorillas.
-- https://www.wowhead.com/mop-classic/npc=9600/parrot
-- https://www.wowhead.com/mop-classic/npc=1557/elder-mistvale-gorilla
-- https://www.wowhead.com/mop-classic/npc=1108/mistvale-gorilla
-- Parrots support ground and air movement. Spawn anchors and heights remain intact.
-- Only stationary, zero-radius Cape spawns identified by the client area data are changed.
UPDATE `creature_template` SET `InhabitType`=5 WHERE `entry`=9600;
UPDATE `creature` SET `MovementType`=1,`spawndist`=5 WHERE `id`=1557 AND `map`=0 AND `guid` IN(15516,15518,15519,15551,15555,15618,15619,15622,19499,19501,19503,19504,19507,19511,19512,19515,19516,19518,19520,19521,19568,19569,19570,19572,19573,19574,19575,19576,19577,19578,19628);
UPDATE `creature` SET `MovementType`=1,`spawndist`=5 WHERE `id`=9600 AND `map`=0 AND `guid` IN(15256,15258,15259,15260,15261,15265,15269,15271,15273,15384,15419,15421,15479,15480,15487,15491,15495,15496,15500,15549,15556,19517,19562,19566,19629,19630,19634,19723,19730,19807,20037,20040,20046,217986,218083,218186,218188);
