-- Creatures that offered the quest they are the target of.
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((3098, 25126), (3101, 25131), (3102, 25132), (39317, 25172),
    (16483, 9283), (16516, 10302), (16521, 10303), (16522, 9311), (15271, 8334), (15294, 8334), (15273, 8335),
    (15298, 8335), (15468, 8346));
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (3098, 3101, 3102, 39317, 16483, 16516, 16521,
    16522, 15271, 15294, 15273, 15298, 15468);
UPDATE `creature_template` SET `minlevel` = 90, `maxlevel` = 90 WHERE `entry` = 15371;
