-- These native summon spells use implicit destination type 46. The target-
-- position table loader only accepts type 17, so bind an effect destination
-- hook instead. Preserve the previously applied route migration's bytes.
DELETE FROM `spell_target_position` WHERE `id` IN(107783,107784,114453,114454) AND `effIndex`=0;
DELETE FROM `spell_script_names` WHERE `spell_id` IN(107783,107784,114453,114454) AND `ScriptName`='spell_wandering_isle_delivery_destination';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(107783,'spell_wandering_isle_delivery_destination'),
(107784,'spell_wandering_isle_delivery_destination'),
(114453,'spell_wandering_isle_delivery_destination'),
(114454,'spell_wandering_isle_delivery_destination');
