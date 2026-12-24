-- Encounters of the MoP dungeons (DungeonEncounter.dbc) that had no instance_encounters row.
DELETE FROM `instance_encounters` WHERE `entry` IN (1397, 1405, 1406, 1412, 1413, 1416, 1417, 1418, 1421, 1422, 1442);
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(1397, 0, 56906, 0, 'Saboteur Kip''tilak'),
(1405, 0, 56589, 0, 'Striker Ga''dok'),
(1406, 0, 56636, 0, 'Commander Ri''mok'),
(1412, 0, 56637, 0, 'Ook-Ook'),
(1413, 0, 56717, 0, 'Hoptallus'),
(1416, 0, 56732, 0, 'Liu Flameheart'),
(1417, 0, 56843, 0, 'Lorewalker Stonestep'),
(1418, 0, 56448, 0, 'Wise Mari'),
(1421, 0, 58632, 0, 'Armsmaster Harlan'),
(1422, 0, 59303, 0, 'Houndmaster Braun'),
(1442, 0, 61442, 0, 'Trial of the King');
