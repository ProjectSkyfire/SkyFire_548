-- Restore the recorded Hozen combat spells, Ruk-Ruk rocket and Ji guardian.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_fe_feng_village_combat'
WHERE `entry` IN(55632,55633,55634,57465,57466);
-- The imported Ruffian template captured a stunned/feigning corpse; live
-- Ruffians in the capture use CanSwim and RegeneratePower instead.
UPDATE `creature_template` SET `unit_flags`=32768,`unit_flags2`=2048 WHERE `entry`=55632;
UPDATE `creature_template` SET `KillCredit1`=55632 WHERE `entry`=57465 AND `KillCredit1`=0;
UPDATE `creature_template` SET `ScriptName`='npc_ruk_ruk_rocket' WHERE `entry`=64322;
UPDATE `creature_template` SET `ScriptName`='npc_ji_fe_feng_guardian' WHERE `entry`=65558;
DELETE FROM `spell_script_names`
WHERE `spell_id`=109104 AND `ScriptName`='spell_fe_feng_fireworks_volley';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`)
VALUES (109104,'spell_fe_feng_fireworks_volley');
-- The rocket actor is invisible: spell 125613 supplies its flying visual.
INSERT INTO `spell_areatrigger_template`
(`Entry`,`Flags`,`CollisionType`,`Radius`,`ScaleX`,`ScaleY`,`ScriptName`)
VALUES (386,0,0,1.5,0,0,'sat_ruk_ruk_rocket')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
