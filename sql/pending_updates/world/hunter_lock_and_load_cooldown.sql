-- Lock and Load (56343) can occur once every 10 seconds, the cooldown column counts seconds
UPDATE `spell_proc_event` SET `Cooldown` = 10 WHERE `entry` = 56343;
