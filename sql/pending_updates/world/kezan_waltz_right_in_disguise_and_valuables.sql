-- Implement Waltz Right In disguise effects and lootable valuables from retail data.
-- https://www.wowhead.com/mop-classic/quest=14123/waltz-right-in
START TRANSACTION;
DELETE FROM `spell_script_names` WHERE `spell_id`=67435 AND `ScriptName`='spell_kezan_mook_cap';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (67435,'spell_kezan_mook_cap');
UPDATE `gameobject` SET `id`=195515 WHERE `guid`=164678 AND `map`=648 AND `id` IN(195522,195515);
UPDATE `gameobject` SET `id`=195516 WHERE `guid`=164681 AND `map`=648 AND `id` IN(195523,195516);
UPDATE `gameobject` SET `id`=195518 WHERE `guid`=164674 AND `map`=648 AND `id` IN(195524,195518);
COMMIT;
