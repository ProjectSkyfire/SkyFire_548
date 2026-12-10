-- Tied Up roots its target for the lifetime of the binding aura.
DELETE FROM `spell_script_names` WHERE `spell_id`=79724 AND `ScriptName`='spell_westfall_tied_up';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (79724,'spell_westfall_tied_up');
