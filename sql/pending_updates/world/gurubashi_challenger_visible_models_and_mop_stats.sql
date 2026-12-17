-- Restore a visible, level-scaled Gurubashi Arena Challenger.
-- https://www.wowhead.com/mop-classic/npc=43110/gurubashi-arena-challenger
-- https://www.wowhead.com/mop-classic/quest=26452/gurubashi-challenge

-- Both flags summon 43110. Its old display 11686 is an invisible stalker.
-- Use the visible appearances already assigned to challenger variants
-- 43117 and 43118; the creature display selector chooses between them.
UPDATE `creature_template` SET `modelid1`=23672, `modelid2`=23661
WHERE `entry`=43110;

-- The encounter script selects the summoner's level. Use MoP base stats at
-- that level, rather than the classic expansion's empty level-90 row.
UPDATE `creature_template` SET `exp`=4
WHERE `entry` IN (43110,43117,43118);
