-- Give city residents the purge transformation.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_culling_citizen' WHERE `entry` IN (28167, 28169, 31126, 31127);
