-- The script class bound to Doom does not exist, a critical Doom tick is handled in the periodic damage code
DELETE FROM `spell_script_names` WHERE `spell_id` = 603 AND `ScriptName` = 'spell_warl_bane_of_doom';
