-- Recur yearly in February again.
UPDATE `game_event` SET `start_time` = '2020-02-07 23:01:00', `end_time` = '2030-12-31 05:00:00', `occurence` = 525600, `length` = 20160 WHERE `eventEntry` = 8;
