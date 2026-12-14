-- Retail Winter Veil calendar: December 15 to January 2, gifts from December 25.
-- 10:00 Pacific = 12:00 Central on this realm. Length is in minutes.
-- end_time is the annual scheduler's outer expiry, not this season's closing date.
SET NAMES utf8mb4;
UPDATE `game_event` SET `start_time`='2026-12-15 12:00:00',`end_time`='2037-12-31 23:59:59',`occurence`=525600,`length`=25920 WHERE `eventEntry`=2;
UPDATE `game_event` SET `start_time`='2026-12-25 12:00:00',`end_time`='2037-12-31 23:59:59',`occurence`=525600,`length`=11520 WHERE `eventEntry`=52;

-- Align Greatfather with the actual single-slot chair seat.
UPDATE `creature` SET `position_x`=-4914.35986328125,`position_y`=-976.1099853515625,`position_z`=501.4530029296875,`orientation`=1.937309980392456 WHERE guid=9003176 AND id=13444;
