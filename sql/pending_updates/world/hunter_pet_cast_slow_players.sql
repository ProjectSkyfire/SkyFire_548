-- Tailspin and Trample slow the cast speed of players by 10% instead of 50%, Lava Breath by 25%
DELETE FROM `spell_script_names` WHERE `spell_id` IN (58604, 90315, 126406) AND `ScriptName` = 'spell_hun_pet_cast_slow';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(58604, 'spell_hun_pet_cast_slow'),
(90315, 'spell_hun_pet_cast_slow'),
(126406, 'spell_hun_pet_cast_slow');
