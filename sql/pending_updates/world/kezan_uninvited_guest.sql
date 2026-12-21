-- Implement the quest-scoped upstairs Gallywix encounter from retail data.
-- https://www.wowhead.com/mop-classic/quest=14116/the-uninvited-guest
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_upstairs_gallywix' WHERE `entry`=35222;
COMMIT;
