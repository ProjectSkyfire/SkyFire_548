-- Implement the lit brazier objects for The Challenger's Fires (29664).
-- Retail build 18019 creates violet/red/blue entries 209372/209374/209373 in
-- active state at packets 96884/97296/97465. Existing copies in phases 631/632
-- serve the following duel; preserve those placements and phase assignments.
-- The script selects lit/unlit copies per viewer using existing objective
-- counters. Credit spells, quest progress and the torch remain unchanged.
UPDATE `gameobject_template` SET `ScriptName`='go_challenger_brazier_visibility'
WHERE `entry` IN(209372,209373,209374,209801,209802,209803);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 9004600 AND 9004602;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,
`position_x`,`position_y`,`position_z`,`orientation`,
`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(9004600,209374,860,1,0,0,1367.34375,3937.729248046875,110.26658630371094,0.244346,0,0,0.121869,0.992546,120,255,0),
(9004601,209373,860,1,0,0,1333.314208984375,3932.5166015625,110.38868713378906,6.143560,0,0,0.069756,-0.997564,120,255,0),
(9004602,209372,860,1,0,0,1343.032958984375,3957.44189453125,110.40596008300781,1.431170,0,0,0.656059,0.754710,120,255,0);
