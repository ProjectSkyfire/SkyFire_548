-- Still Good!: each quest crop is consumed after its loot is taken.
-- Preserve the existing map-860 spawns and their 120-second respawn timers.
UPDATE `gameobject_template` SET `data3`=1
WHERE `entry` IN(209639,209640,209641,209642,209643,209644,209645) AND `type`=3;

-- Both uprooted-turnip models yield the existing quest-only turnip loot.
UPDATE `gameobject_template` SET `data1`=209639
WHERE `entry`=209640 AND `type`=3 AND `data1`=0;
