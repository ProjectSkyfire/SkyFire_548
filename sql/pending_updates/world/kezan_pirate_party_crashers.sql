-- Implement Pirate Party Crashers at the captured Kezan encounter locations.
-- https://www.wowhead.com/mop-classic/quest=14115/pirate-party-crashers
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_pirate_party_crasher',`npcflag`=`npcflag`&~2 WHERE `entry`=35200;
DELETE FROM `creature_queststarter` WHERE `id`=35200 AND `quest`=14115;
COMMIT;
