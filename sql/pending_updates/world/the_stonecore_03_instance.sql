-- The Stonecore: the instance script keeps the four boss states, summons Corborus and Slabhide, opens and closes the rock walls and turns
-- the two teleporters on once Slabhide is dead.
UPDATE `instance_template` SET `script` = 'instance_the_stonecore' WHERE `map` = 725;
