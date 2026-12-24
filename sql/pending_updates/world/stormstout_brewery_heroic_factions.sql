-- The heroic and challenge mode rows were friendly (35); use the faction of the normal mode rows.
UPDATE `creature_template` SET `faction_A`=16, `faction_H`=16 WHERE `entry` IN (900039, 900040, 900041, 900042, 900060, 900061, 900062, 900063, 900064, 900065);
UPDATE `creature_template` SET `faction_A`=190, `faction_H`=190 WHERE `entry` IN (900043, 900050, 900051, 900058, 900059);
