-- Restore Watcher Keller's short-range movement around his Darkshire guard post.
-- https://www.wowhead.com/mop-classic/npc=885/watcher-keller
UPDATE `creature` SET `MovementType`=1,`spawndist`=3,`currentwaypoint`=0 WHERE `guid`=5771 AND `id`=885;
