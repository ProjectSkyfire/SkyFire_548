-- Add the banker npc flag.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 131072 WHERE `entry` = 36613;
