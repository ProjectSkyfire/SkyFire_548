-- Binds the gossip script of the two ferry officers.
UPDATE `creature_template` SET `ScriptName` = 'npc_icecrown_gunship_ferry' WHERE `entry` IN (31081, 31085);
