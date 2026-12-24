-- Always drop for players on the quest.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = -100 WHERE `entry` = 39072 AND `item` = 50018;
