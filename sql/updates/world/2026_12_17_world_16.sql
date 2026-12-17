-- Restore Gurubashi Arena treasure runs and MoP challenge quests.
-- https://www.wowhead.com/mop-classic/object=179697/arena-treasure-chest
-- https://www.wowhead.com/mop-classic/quest=7838/arena-grandmaster
-- https://www.wowhead.com/mop-classic/quest=26451/gurubashi-challenge-free-for-all-arena-combat
-- https://www.wowhead.com/mop-classic/quest=26452/gurubashi-challenge

-- The recurrence starts at midnight and runs every three hours. Keep the
-- existing two-hour active window, without forcing the event on for testing.
UPDATE `game_event` SET `start_time`='2008-01-01 00:00:00',
    `end_time`='2037-01-01 00:00:00', `occurence`=180, `length`=120
WHERE `eventEntry`=16;

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_gurubashi_short_john'
WHERE `entry`=14508;
UPDATE `gameobject_template` SET `AIName`='', `ScriptName`='go_gurubashi_arena_treasure'
WHERE `entry`=179697;
-- The script scales each wild summon to its challenger, not the shared template.
UPDATE `creature_template` SET `faction_A`=14, `faction_H`=14,
    `baseattacktime`=2000, `AIName`='', `ScriptName`='npc_gurubashi_arena_challenger'
WHERE `entry` IN (43110,43117,43118);

-- Keep the repeatable delivery quest's Method=0. Item objectives enforce
-- possession and consumption during reward processing.
DELETE FROM `quest_objective` WHERE `questId`=7838;
INSERT INTO `quest_objective` (`questId`,`id`,`index`,`type`,`objectId`,`amount`,`flags`,`description`)
VALUES (7838,9004300,0,1,18706,12,0,'');

UPDATE `quest_template` SET `PrevQuestId`=26451 WHERE `Id`=26452;
UPDATE `quest_template` SET `OfferRewardText`='You have earned your place in the arena, $N. Return each day if you want another challenge.'
WHERE `Id`=26451;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (80598,82594)
    AND `ScriptName`='spell_gurubashi_challenge';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(80598,'spell_gurubashi_challenge'),(82594,'spell_gurubashi_challenge');
