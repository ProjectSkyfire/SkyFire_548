-- spell_proc_event.Cooldown is in seconds (it is added to time(NULL)), but these rows carry the millisecond values of
-- the client data, so each proc was blocked for 8 to 17 hours after it fired once.
UPDATE `spell_proc_event` SET `Cooldown` = 30 WHERE `entry` = 37173 AND `Cooldown` = 30000; -- Armor Penetration
UPDATE `spell_proc_event` SET `Cooldown` = 60 WHERE `entry` = 37189 AND `Cooldown` = 60000; -- Reduced Holy Light Cast Time
UPDATE `spell_proc_event` SET `Cooldown` = 45 WHERE `entry` = 67115 AND `Cooldown` = 45000; -- Death Knight T9 Melee 2P
