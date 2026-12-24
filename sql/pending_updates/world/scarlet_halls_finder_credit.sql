-- Herod (448, classic Scarlet Monastery) was also marked as the last encounter of dungeon 163, the Scarlet Halls.
-- The loader accepts one per dungeon, so Flameweaver Koegler was skipped.
UPDATE `instance_encounters` SET `lastEncounterDungeon`=0 WHERE `entry`=448;
