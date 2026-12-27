-- Bidden to Greatness (29792): build 18019 personal actors and gate sequence.
-- Keep both normal kill-credit objectives; no quest auto-completion changes.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_bidden_gate_actor'
WHERE `entry` IN(59986,59988,59989);
UPDATE `gameobject_template` SET `AIName`='',`ScriptName`='go_bidden_gate'
WHERE `entry` IN(210964,210965,211282,211283,211294,211298);
UPDATE `gameobject_template` SET `name`='Mandori Village Gate'
WHERE `entry` IN(210965,211282,211294);
UPDATE `gameobject_template` SET `name`='Pei-Wu Forest Gate'
WHERE `entry` IN(210964,211283,211298);
DELETE FROM `areatrigger_scripts` WHERE `entry` IN(7710,7709);
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES
(7710,'at_bidden_gate'),(7709,'at_bidden_gate');
