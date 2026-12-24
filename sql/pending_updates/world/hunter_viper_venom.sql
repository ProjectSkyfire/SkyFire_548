-- Viper Venom (118976) can only give focus every 3 seconds (the cooldown column counts seconds)
UPDATE `spell_proc_event` SET `Cooldown` = 3 WHERE `entry` = 118976;
