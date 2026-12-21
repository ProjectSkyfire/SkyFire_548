-- Implement personal Life of the Party guests and their five requested activities.
-- https://www.wowhead.com/mop-classic/quest=14113/life-of-the-party
-- https://www.wowhead.com/mop-classic/quest=14153/life-of-the-party
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_party_guest' WHERE `entry` IN(35175,35186);
COMMIT;
