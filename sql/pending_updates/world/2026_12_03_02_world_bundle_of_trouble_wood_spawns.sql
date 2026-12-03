-- A Bundle of Trouble (5545): restore six missing Bundle of Wood locations.
-- Add verified placements north of Eastvale without moving existing bundles.
-- Preserve the existing 120-second respawn time and quest-only loot.

INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002501,176793,0,1,0,0,-9425.35,-1126.99,58.4709,-2.426,0,0,-0.936671,0.35021,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=176793 AND `map`=0
AND POW(`position_x`-(-9425.35),2)+POW(`position_y`-(-1126.99),2)+POW(`position_z`-(58.4709),2)<4);

INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002502,176793,0,1,0,0,-9383.15,-1101.23,62.5236,-2.40855,0,0,-0.93358,0.358368,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=176793 AND `map`=0
AND POW(`position_x`-(-9383.15),2)+POW(`position_y`-(-1101.23),2)+POW(`position_z`-(62.5236),2)<4);

INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002503,176793,0,1,0,0,-9369.15,-1128.57,63.9992,-1.71042,0,0,-0.754709,0.656059,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=176793 AND `map`=0
AND POW(`position_x`-(-9369.15),2)+POW(`position_y`-(-1128.57),2)+POW(`position_z`-(63.9992),2)<4);

INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002504,176793,0,1,0,0,-9339.49,-1375.02,64.6252,1.71042,0,0,0.754709,0.656059,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=176793 AND `map`=0
AND POW(`position_x`-(-9339.49),2)+POW(`position_y`-(-1375.02),2)+POW(`position_z`-(64.6252),2)<4);

INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002505,176793,0,1,0,0,-9309.43,-1362.21,69.9119,0.38397,0,0,0.190808,0.981627,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=176793 AND `map`=0
AND POW(`position_x`-(-9309.43),2)+POW(`position_y`-(-1362.21),2)+POW(`position_z`-(69.9119),2)<4);

INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT 9002506,176793,0,1,0,0,-9354.37,-1354.66,61.4834,-0.558505,0,0,-0.275637,0.961262,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id`=176793 AND `map`=0
AND POW(`position_x`-(-9354.37),2)+POW(`position_y`-(-1354.66),2)+POW(`position_z`-(61.4834),2)<4);

-- Require the active, incomplete quest in addition to the existing quest-loot flag.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=4 AND `SourceGroup`=14105
AND `SourceEntry`=13872 AND `SourceId`=0 AND `ElseGroup`=0
AND `ConditionTypeOrReference`=9 AND `ConditionTarget`=0 AND `ConditionValue1`=5545;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(4,14105,13872,0,0,9,0,5545,0,0,0,0,0,'','Bundle of Wood: require active A Bundle of Trouble');
