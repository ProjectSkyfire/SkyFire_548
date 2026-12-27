-- Monkey Advisory Warning: each stolen bundle depletes after its single
-- quest item is looted, then returns on the existing two-minute timer.
UPDATE `gameobject_template` SET `data3`=1 WHERE `entry`=209669 AND `type`=3;
-- Remove audited identical copies, retaining distinct positions and phases.
DELETE FROM `gameobject` WHERE `map`=860 AND `id`=209669
AND `phaseId`=0 AND `phaseGroup`=0 AND `guid` IN(88713,88714,88715,88716,88717,88718);
