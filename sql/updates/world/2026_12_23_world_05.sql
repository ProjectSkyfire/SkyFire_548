-- Complete delayed Stolen Loot delivery before releasing or consuming its collision victim.
-- Apply captured Kezan collision dialogue to Hired Looters as requested.
-- https://www.wowhead.com/quest=14121/robbing-hoods
START TRANSACTION;
DELETE FROM `spell_script_names` WHERE spell_id=67041 AND ScriptName='spell_kezan_stolen_loot';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(67041,'spell_kezan_stolen_loot');
DELETE FROM `creature_text` WHERE entry=35234 AND groupid=0;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(35234,0,0,'My neck! I''m gonna sue!',14,0,100,0,0,0,'Hired Looter - Hot Rod collision reaction; captured Kezan collision dialogue'),
(35234,0,1,'You''re a public nuisance, $n!',14,0,100,0,0,0,'Hired Looter - Hot Rod collision reaction; captured Kezan collision dialogue'),
(35234,0,2,'You''re gonna hear from my lawyer!',14,0,100,0,0,0,'Hired Looter - Hot Rod collision reaction; captured Kezan collision dialogue');
COMMIT;
