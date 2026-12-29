-- Black Temple: the Shade of Akama summons Akama and the Ashtongue Channelers, but they stood here as static spawns and the summon group was empty.
DELETE FROM `creature_summon_groups` WHERE `summonerId` IN (22841);
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`) VALUES
(22841, 0, 1, 23191, 547.186, 400.534, 112.867, 3.12414, 8, 0),
(22841, 0, 1, 23421, 438.279, 401.258, 118.621, 0.017453, 6, 6000),
(22841, 0, 1, 23421, 443.495, 413.973, 118.621, 5.13127, 6, 6000),
(22841, 0, 1, 23421, 444.153, 389.214, 118.621, 1.0821, 6, 6000),
(22841, 0, 1, 23421, 456.694, 414.117, 118.621, 4.2586, 6, 6000),
(22841, 0, 1, 23421, 457.763, 390.117, 118.621, 2.25148, 6, 6000),
(22841, 0, 1, 23421, 463.186, 401.64, 118.621, 3.19395, 6, 6000);
DELETE FROM `creature_addon` WHERE `guid` IN (84716);
DELETE FROM `creature` WHERE `guid` IN (52466, 52467, 52468, 52469, 52470, 52478, 84716);
