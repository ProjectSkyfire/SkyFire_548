-- Blackrock Caverns: Corla, Karsh Steelbender, Beauty and Ascendant Lord Obsidius were listed as the starters of the quests 28737, 28738, 28740 and 28741, but
-- they are no quest givers (npcflag 0), so the server logged an error for each of them at every start. The 4.3.4 data has no such rows and the heroic copies
-- have npcflag 0 there too; the quests are started and handed in by Finkle Einhorn (49476), whose rows stay. Only the heroic copies carry npcflag 2 here, and
-- nothing else asked for it (no starter row, no gossip menu, no script on the heroic copies).
DELETE FROM `creature_queststarter` WHERE `id` IN (39679, 39698, 39700, 39705, 39680, 39699, 39701, 39706) AND `quest` IN (28737, 28738, 28740, 28741);
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` IN (39680, 39699, 39701, 39706) AND `npcflag` = 2;
