-- Restore the captured chamber wind cycle, personal guide and arrival credit.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_dafeng_winds' WHERE `entry`=55665;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_dafeng_personal_aysa' WHERE `entry`=55744;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_dafeng_arrival' WHERE `entry`=55592;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_dafeng_aysa_giver' WHERE `entry`=55595;
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`)
VALUES (104332,'spell_dafeng_wind_targets');
