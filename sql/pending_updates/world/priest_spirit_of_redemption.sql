-- Spirit of Redemption (20711) is a 10 million absorb in the 5.4.8 data, so a Holy priest never took damage
-- and never became the Spirit of Redemption. The script makes the passive absorb nothing.
DELETE FROM `spell_script_names` WHERE `spell_id` = 20711 AND `ScriptName` = 'spell_pri_spirit_of_redemption';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(20711, 'spell_pri_spirit_of_redemption');
