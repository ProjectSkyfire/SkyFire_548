-- Use the recorded launcher ping instead of attempting to board a vehicle.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=64507 AND `spell_id`=46598;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`)
VALUES (64507,125961,1,0)
ON DUPLICATE KEY UPDATE `cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
UPDATE `creature_template` SET `AIName`='',`ScriptName`='boss_skies_zhao_ren' WHERE `entry`=55786;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_skies_launcher',`npcflag`=`npcflag`|16777216,`unit_flags`=295680 WHERE `entry`=64507;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_skies_helper',`unit_flags`=32768 WHERE `entry` IN(64505,64506);
UPDATE `creature_template` SET `ScriptName`='npc_skies_corpse' WHERE `entry`=55874;
UPDATE `creature_template` SET `ScriptName`='npc_skies_ambient' WHERE `entry`=64554;
UPDATE `creature_template` SET `ScriptName`='npc_skies_master',`npcflag`=`npcflag`|2 WHERE `entry`=64530;
UPDATE `creature_template` SET `ScriptName`='npc_skies_buddy' WHERE `entry` IN(64532,64543);
-- Keep the encounter and its persistent pools in the recorded fight phase.
UPDATE `creature` SET `phaseId`=524 WHERE `map`=860 AND `phaseGroup`=0 AND
((`guid`=225854 AND `id`=55786) OR (`guid`=225855 AND `id`=64505) OR (`guid`=225857 AND `id`=64506));
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(125970,'spell_skies_launcher_response'),
(104855,'spell_skies_firework'),
(132020,'spell_skies_pool_guard');
INSERT INTO `spell_areatrigger_template` (`Entry`,`Flags`,`CollisionType`,`Radius`,`ScaleX`,`ScaleY`,`ScriptName`)
VALUES (423,0,0,1,0,0,'sat_skies_healing_sphere')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);
-- The recorded handoff uses the personal master, not every shared Shang Xi.
DELETE FROM `creature_questender` WHERE `id`=55586 AND `quest`=29786;
DELETE FROM `creature_queststarter` WHERE `id`=55586 AND `quest`=29787;
INSERT IGNORE INTO `creature_questender` (`id`,`quest`) VALUES (64530,29786);
INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`) VALUES (64530,29787);
