-- Enable short-range ground roaming for Tunneling Worms in the Kaja'mine.
-- https://www.wowhead.com/mop-classic/npc=34865/tunneling-worm
SET NAMES utf8mb4;
UPDATE `creature` SET MovementType=1,spawndist=3
WHERE id=34865 AND map=648 AND position_x < -5000 AND MovementType=0 AND spawndist=0;
