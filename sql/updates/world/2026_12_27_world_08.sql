-- Distinguish the burnable scrolls from ordinary, non-interactive decorations.
-- The four defaced variants already have the native quest, lock and burn spell.
UPDATE `gameobject_template` SET `name`='Defaced Scroll of Wisdom',`flags`=36,`ScriptName`='go_defaced_wisdom_scroll'
WHERE `entry` IN (209656,209660,209661,209663) AND `type`=10;
UPDATE `gameobject_template` SET `name`='Scroll of Wisdom'
WHERE `entry` IN (209657,209658,209659) AND `type`=5;

-- Imported respawn instances stack on top of the same scroll and conceal
-- its burn animation. Retain one audited copy per position and phase.
DELETE FROM `gameobject` WHERE `map`=860 AND `id` IN(209656,209660,209661,209663)
AND `phaseId`=0 AND `phaseGroup`=0 AND `guid` IN(88626,88648,88649,88650,88699,88700,88720,88721,88722,88802,88803,88804,88806,88808,88809,88810,88911,88913,88919,88947,88948,88949,88950,88951,88952,88953);
