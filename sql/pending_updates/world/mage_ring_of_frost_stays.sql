-- Ring of Frost is summoned as a guardian, and SummonGuardian puts every guardian in evade mode, which makes a creature
-- with a regular AI follow its owner, so a second ring walked with the mage. The null AI keeps the ring where it was cast.
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI' WHERE `entry` = 44199;
