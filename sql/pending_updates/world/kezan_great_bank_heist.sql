-- Implement The Great Bank Heist vehicle and belt-tool minigame from retail data.
-- https://www.wowhead.com/mop-classic/quest=14122/the-great-bank-heist
START TRANSACTION;
UPDATE `creature_template` SET `VehicleId`=476,`AIName`='',`ScriptName`='npc_kezan_bank_vault',`npcflag`=0,`unit_flags`=`unit_flags`|33555200,`unit_flags2`=`unit_flags2`&~2048 WHERE `entry`=35486;
UPDATE `gameobject_template` SET `type`=10,`data1`=14122,`data10`=67555,`ScriptName`='go_kezan_bank_vault' WHERE `entry`=195525;
DELETE FROM `spell_script_names` WHERE `spell_id` IN (67555,67526,67508,67524,67525,67522,67492) AND `ScriptName` IN ('spell_kezan_bank_interact','spell_kezan_bank_tool','spell_kezan_bank_reward');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (67555,'spell_kezan_bank_interact'),(67526,'spell_kezan_bank_tool'),(67508,'spell_kezan_bank_tool'),(67524,'spell_kezan_bank_tool'),(67525,'spell_kezan_bank_tool'),(67522,'spell_kezan_bank_tool'),(67492,'spell_kezan_bank_reward');
COMMIT;
