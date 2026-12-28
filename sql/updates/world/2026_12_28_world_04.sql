-- Keep the medical crates on the intact Skyseeker, before its destruction.
-- Original 18019 capture: 209793 is present before packet 313859 and absent
-- throughout the wound and healed terrain phases.
UPDATE `gameobject` SET `phaseId`=543, `phaseGroup`=0
WHERE `map`=860 AND `id`=209793;

-- Preserve the native self-targeted channels without their self-stun
-- cancelling the channel. The script only handles the two wound healers.
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (117784,117932) AND `ScriptName`='spell_pei_wu_healing_channel';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(117784,'spell_pei_wu_healing_channel'),
(117932,'spell_pei_wu_healing_channel');

-- The captured turn-in blackout expires after two seconds and starts the
-- healed-wound client scene (original packet 340952).
DELETE FROM `spell_script_names`
WHERE (`spell_id`=118202 AND `ScriptName`='spell_pei_wu_healing_blackout')
   OR (`spell_id`=117790 AND `ScriptName`='spell_pei_wu_healing_scene');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(118202,'spell_pei_wu_healing_blackout'),
(117790,'spell_pei_wu_healing_scene');
DELETE FROM `scene_template` WHERE `SceneId`=102;
INSERT INTO `scene_template` (`SceneId`,`Flags`,`ScriptPackageID`,`ScriptName`)
VALUES (102,9,26,'');
