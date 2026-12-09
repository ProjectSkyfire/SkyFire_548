-- Restore battle pet trainer placements, training menus, and battle-stone exchanges.
-- Marcus Jensen, Narzak, Naleen, Ansel Fincap, Grady Bannson, Lehna, Jarson Everlong, and Matty.
-- Existing placements, starter-pet offers, and unrelated quests/vendor stock are preserved.

SET @BattlePetTrainerGuid := (SELECT COALESCE(MAX(`guid`),0) FROM `creature`);
INSERT INTO `creature`
(`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`MovementType`)
SELECT (@BattlePetTrainerGuid := @BattlePetTrainerGuid + 1), p.entry, p.map, 1, 0, 0, p.x, p.y, p.z, p.o, 300, 0
FROM (
SELECT 63014 AS entry, 0 AS map, -9467.815430 AS x, 136.104919 AS y, 58.191597 AS z, 3.159136 AS o
UNION ALL
SELECT 63061 AS entry, 1 AS map, 348.9833 AS x, -4743.7247 AS y, 10.4225 AS z, 3.14 AS o
UNION ALL
SELECT 63067 AS entry, 1 AS map, -2203.4166 AS x, -477.2334 AS y, -9.1158 AS z, 2.49 AS o
UNION ALL
SELECT 63073 AS entry, 0 AS map, 2204.7249 AS x, 276.8958 AS y, 36.5018 AS z, 5.47 AS o
UNION ALL
SELECT 63075 AS entry, 0 AS map, -5573.958 AS x, -497.5791 AS y, 402.9997 AS z, 3.23 AS o
UNION ALL
SELECT 63077 AS entry, 530 AS map, -4205.3332 AS x, -12502.8498 AS y, 44.6678 AS z, 1.27 AS o
UNION ALL
SELECT 63080 AS entry, 530 AS map, 9491.9328 AS x, -6812.1 AS y, 16.4936 AS z, 3.86 AS o
UNION ALL
SELECT 63086 AS entry, 1 AS map, 1570.5958 AS x, -4160.359 AS y, 51.7546 AS z, 3.06 AS o
) p WHERE NOT EXISTS (SELECT 1 FROM `creature` c WHERE c.`id`=p.entry);

-- Generic training services, rather than a class-trainer flag. Keep all other NPC flags.
UPDATE `creature_template`
SET `npcflag`=(`npcflag` & ~32) | 147, `trainer_type`=2, `trainer_class`=0, `gossip_menu_id`=14991
WHERE `entry` IN (63014,63061,63067,63070,63073,63075,63077,63080,63083,63086,63596,63626,64572,64582);

INSERT IGNORE INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES (14991,20326,18414);
INSERT INTO `gossip_menu_option`
(`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionType`,`OptionNpcflag`,`VerifiedBuild`)
VALUES (14991,0,3,'Train me in pet battles.',5,16,18414),
       (14991,1,1,'I would like to trade battle-stones.',3,128,18414)
ON DUPLICATE KEY UPDATE `OptionIcon`=VALUES(`OptionIcon`),`OptionText`=VALUES(`OptionText`),
 `OptionType`=VALUES(`OptionType`),`OptionNpcflag`=VALUES(`OptionNpcflag`);

-- Battle Pet Training: level 5, 100 gold before reputation discounts.
INSERT INTO `npc_trainer` (`entry`,`spell`,`spellcost`,`reqskill`,`reqskillvalue`,`reqlevel`) VALUES
(63014,119467,1000000,0,0,5),
(63061,119467,1000000,0,0,5),
(63067,119467,1000000,0,0,5),
(63070,119467,1000000,0,0,5),
(63073,119467,1000000,0,0,5),
(63075,119467,1000000,0,0,5),
(63077,119467,1000000,0,0,5),
(63080,119467,1000000,0,0,5),
(63083,119467,1000000,0,0,5),
(63086,119467,1000000,0,0,5),
(63596,119467,1000000,0,0,5),
(63626,119467,1000000,0,0,5),
(64572,119467,1000000,0,0,5),
(64582,119467,1000000,0,0,5)
ON DUPLICATE KEY UPDATE `spellcost`=VALUES(`spellcost`),`reqskill`=VALUES(`reqskill`),
 `reqskillvalue`=VALUES(`reqskillvalue`),`reqlevel`=VALUES(`reqlevel`);

-- Exchange three family-specific flawless stones for one marked flawless stone.
INSERT IGNORE INTO `npc_vendor` (`entry`,`slot`,`item`,`maxcount`,`incrtime`,`ExtendedCost`,`type`)
SELECT t.entry,c.cost-4291,98715,0,0,c.cost,1
FROM (SELECT 63014 AS entry UNION ALL SELECT 63061 AS entry UNION ALL SELECT 63067 AS entry UNION ALL SELECT 63070 AS entry UNION ALL SELECT 63073 AS entry UNION ALL SELECT 63075 AS entry UNION ALL SELECT 63077 AS entry UNION ALL SELECT 63080 AS entry UNION ALL SELECT 63083 AS entry UNION ALL SELECT 63086 AS entry UNION ALL SELECT 63596 AS entry UNION ALL SELECT 63626 AS entry UNION ALL SELECT 64572 AS entry UNION ALL SELECT 64582 AS entry) t
CROSS JOIN (SELECT 4292 AS cost UNION ALL SELECT 4293 AS cost UNION ALL SELECT 4294 AS cost UNION ALL SELECT 4295 AS cost UNION ALL SELECT 4296 AS cost UNION ALL SELECT 4297 AS cost UNION ALL SELECT 4298 AS cost UNION ALL SELECT 4299 AS cost UNION ALL SELECT 4300 AS cost UNION ALL SELECT 4301 AS cost) c;

-- Restore the tutorial quest starters already associated with these trainers as quest enders.
INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`) VALUES
(63014,31308),
(63014,31309),
(63014,31550),
(63014,31785),
(63061,31570),
(63061,31571),
(63061,31572),
(63061,31830),
(63067,31573),
(63067,31574),
(63067,31575),
(63067,31831),
(63070,31552),
(63070,31553),
(63070,31555),
(63070,31826),
(63073,31576),
(63073,31577),
(63073,31578),
(63073,31823),
(63075,31548),
(63075,31549),
(63075,31551),
(63075,31822),
(63077,31556),
(63077,31568),
(63077,31569),
(63077,31825),
(63080,31579),
(63080,31580),
(63080,31581),
(63080,31824),
(63083,31582),
(63083,31583),
(63083,31584),
(63083,31832),
(63086,31585),
(63086,31586),
(63086,31587),
(63086,31828);

-- Position Marcus Jensen between the pet crates, facing the road.
UPDATE `creature` SET `position_x`=-9467.815430, `position_y`=136.104919,
 `position_z`=58.191597, `orientation`=3.159136 WHERE `id`=63014 AND `map`=0;
