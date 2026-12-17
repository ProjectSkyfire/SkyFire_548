-- Increase Scaring Shaky quest-item availability on Elder Mistvale Gorillas.
-- https://www.wowhead.com/mop-classic/quest=26593/scaring-shaky
-- https://www.wowhead.com/mop-classic/item=3919/mistvale-giblets
-- Realm tuning requested during testing: 40% -> 80%, quest-only, one item per drop.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`=-80
WHERE `entry`=1557 AND `item`=3919;
