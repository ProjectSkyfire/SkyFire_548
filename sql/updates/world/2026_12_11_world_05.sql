-- Restore the missing key drop for The Dark Tower.
-- https://www.wowhead.com/mop-classic/quest=26693/the-dark-tower
DELETE FROM `creature_loot_template` WHERE `entry` = 703 AND `item` = 59522;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
VALUES (703,59522,-100,1,0,1,1);

-- Playable, personal siege-tank encounter and the native Ram ability.
-- Vehicle 25 is the matching steam-tank model's controllable driver layout.
-- https://www.wowhead.com/mop-classic/quest=26708/ahhhhhhhhhhhh-ahhhhhhhhh
UPDATE `creature_template`
SET `AIName` = '', `ScriptName` = 'npc_redridge_siege_tank', `VehicleId` = 25,
    `npcflag` = 0, `spell1` = 81888, `InhabitType` = 3, `minlevel` = 20, `maxlevel` = 20
WHERE `entry` = 43734;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_redridge_siege_invader', `npcflag` = 0,
    `faction_A` = 14, `faction_H` = 14, `flags_extra` = `flags_extra` | 0x40
WHERE `entry` = 43775;
-- Preserve direction after both of Keeshan's later remote turn-ins.
UPDATE `quest_template` SET `NextQuestIdChain` = 26571 WHERE `Id` = 26568 AND `NextQuestIdChain` = 0;
UPDATE `quest_template` SET `NextQuestIdChain` = 26616 WHERE `Id` = 26607 AND `NextQuestIdChain` = 0;
UPDATE `quest_template` SET `NextQuestIdChain` = 26708 WHERE `Id` = 26694 AND `NextQuestIdChain` = 0;
UPDATE `quest_template`
SET `Flags` = `Flags` | 0x00180000,
    `Objectives` = 'Use the Bravo Company Siege Tank at Shalewind Canyon to kill 200 Blackrock soldiers.'
WHERE `Id` = 26708;

-- Five personal companions support Showdown and the Darkblaze encounter.
UPDATE `creature_template`
SET `AIName` = '', `ScriptName` = 'npc_redridge_finale_companion', `minlevel` = 20, `maxlevel` = 20, `Health_mod` = 10
WHERE `entry` IN (43812,43826,43827,43828,43829);

-- Restore both missing Stonewatch commanders at their quest objective locations.
-- https://www.wowhead.com/mop-classic/quest=26713/showdown-at-stonewatch
SET @RedridgeFinaleGuid := (SELECT COALESCE(MAX(`guid`),0) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@RedridgeFinaleGuid := @RedridgeFinaleGuid + 1),486,0,1,0,0,-9326,-3028,133.2,3.1,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id` = 486 AND `map` = 0);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@RedridgeFinaleGuid := @RedridgeFinaleGuid + 1),334,0,1,0,0,-9479,-2963,89.98,1.5,120,0
WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id` = 334 AND `map` = 0);

-- Match Troteman's later placement to Keeshan's Post and its quest turn-in markers.
UPDATE `creature` SET `position_x` = -9142, `position_y` = -3037, `position_z` = 108.55
WHERE `id` = 43733 AND `map` = 0 AND `position_x` > -9400;
UPDATE `quest_poi_points` SET `x` = -9142, `y` = -3037 WHERE `questId` = 26708 AND `id` = 1 AND `idx` = 0;
DELETE FROM `quest_poi_points` WHERE `questId` = 26692 AND `id` = 2;
DELETE FROM `quest_poi` WHERE `questId` = 26692 AND `id` = 2;

-- The horn is a world object, not an inventory item. One personal encounter per player.
-- https://www.wowhead.com/mop-classic/quest=26714/darkblaze-brood-of-the-worldbreaker
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_redridge_darkblaze', `npcflag` = 0,
    `faction_A` = 14, `faction_H` = 14, `minlevel` = 21, `maxlevel` = 21
WHERE `entry` = 43496;
INSERT IGNORE INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`size`,`data1`,`ScriptName`)
VALUES (9026714,10,9690,'Horn of Summoning',1.5,26714,'go_redridge_darkblaze_horn');
SET @RedridgeHornGuid := (SELECT COALESCE(MAX(`guid`),0) + 1 FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`)
SELECT @RedridgeHornGuid,9026714,0,1,0,0,-9477.5,-2963,89.98,0,0,0,0,1,120,255,1
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `id` = 9026714 AND `map` = 0);
UPDATE `quest_poi_points` SET `x` = -9478, `y` = -2963 WHERE `questId` = 26714 AND `id` = 1 AND `idx` = 0;

-- These hostile bosses and invisible credit markers do not offer the quests.
-- Keep the existing Solomon, Keeshan and Troteman starter relations.
DELETE FROM `creature_queststarter`
WHERE (`id` = 518 AND `quest` = 26545)
   OR (`id` = 397 AND `quest` = 26694)
   OR (`id` = 43496 AND `quest` = 26714)
   OR (`id` IN (43589,43590) AND `quest` = 26651);
