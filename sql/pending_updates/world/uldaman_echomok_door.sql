-- Uldaman: the Echomok Door (124370) just inside the entrance spawned closed, and nothing in the instance opens it, so
-- every group was stopped at the start of the dungeon. It spawns open (state 0) as in Legends of Azeroth 5.4.8.
UPDATE `gameobject` SET `state` = 0 WHERE `guid` = 33223 AND `id` = 124370 AND `state` = 1;
