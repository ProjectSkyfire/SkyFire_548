-- Keep the native water-spout summon on the pool surface. Its channel-caster
-- implicit target discards caller-provided coordinates without this effect hook.
DELETE FROM `spell_script_names` WHERE `spell_id`=116810 AND `ScriptName`='spell_shu_water_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (116810,'spell_shu_water_destination');
