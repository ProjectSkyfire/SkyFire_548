-- Keep the Gasbot template consistent with its existing quest-starter relation.
-- The personal Gasbot AI removes the questgiver flag from its summoned actor.
UPDATE `creature_template` SET `npcflag`=2 WHERE `entry`=37598;
