-- Implement Liberate the Kaja'mite bomb/deposit interaction from retail data.
-- https://www.wowhead.com/mop-classic/quest=14124/liberate-the-kajamite
-- Use retail quest deposit 195488 at the existing Kezan mine positions.
-- Native bomb targeting/range, item loot and the 12-chunk quest objective are preserved.
START TRANSACTION;
UPDATE `gameobject` SET `id`=195488 WHERE `map`=648 AND `position_x` < -5000 AND `id`=195489;
UPDATE `gameobject_template` SET `ScriptName`='go_kezan_kajamite_deposit' WHERE `entry`=195488;
UPDATE `gameobject_template` SET `ScriptName`='go_kezan_kajamite_chunk' WHERE `entry`=195492;
DELETE FROM `spell_script_names` WHERE `spell_id`=67682 AND `ScriptName`='spell_kezan_kablooey_bombs';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (67682,'spell_kezan_kablooey_bombs');
COMMIT;
