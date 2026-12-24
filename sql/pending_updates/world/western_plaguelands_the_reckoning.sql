-- Scripts and lines of the scene of The Reckoning.
UPDATE `creature_template` SET `ScriptName` = 'npc_reckoning_questgiver' WHERE `entry` = 44451;
UPDATE `creature_template` SET `ScriptName` = 'npc_reckoning_sylvanas' WHERE `entry` = 45111;
DELETE FROM `creature_text` WHERE `entry` IN (45111, 45112);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(45111, 0, 0, 'Koltira!  Your queen summons you!', 14, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45112, 0, 0, 'Your highness.  I deliver to you... Andorhal.', 12, 0, 100, 0, 0, 0, 'Koltira Deathweaver'),
(45111, 1, 0, 'Enough of this insolence.  Do you think that I''m blind to everything that goes on outside of the Undercity?', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45112, 1, 0, 'I... your majesty, we were victorious!', 12, 0, 100, 0, 0, 0, 'Koltira Deathweaver'),
(45111, 2, 0, 'No thanks to you.  Andorhal should have been ours days ago, when we defeated the Scourge.', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45111, 3, 0, 'I know your secret, Koltira.  I''m aware of your friendship with the Alliance death knight, Thassarian.', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45112, 2, 0, 'Y... your majesty...', 12, 0, 100, 0, 0, 0, 'Koltira Deathweaver'),
(45111, 4, 0, 'Arthas clearly failed when he created his death knights.  You are still weak.', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45111, 5, 0, 'Fortunately, I have agents that can help you... erase this weakness.  Beneath the Undercity you go.', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45112, 3, 0, 'No!', 14, 0, 100, 0, 0, 0, 'Koltira Deathweaver'),
(45111, 6, 0, 'Shh... quiet, death knight.  When I''m finished with you, your fear will be gone.', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(45111, 7, 0, 'You can thank me later.', 12, 0, 100, 0, 0, 0, 'Lady Sylvanas Windrunner');
