-- Implement the retail Bank Heist click target; apply after kezan_great_bank_heist.sql.
-- Retail uses spellcaster 195449 (67555); 195525 is the decorative vault.
START TRANSACTION;
UPDATE `gameobject_template` SET `type`=5,`data1`=0,`data10`=0,`ScriptName`='' WHERE `entry`=195525;
UPDATE `gameobject_template` SET `ScriptName`='go_kezan_bank_vault' WHERE `entry`=195449;
UPDATE `gameobject` SET `id`=195449 WHERE `guid` IN (164650,164652,164653,164654,164655,164656) AND `map`=648 AND `id`=195525;
COMMIT;
