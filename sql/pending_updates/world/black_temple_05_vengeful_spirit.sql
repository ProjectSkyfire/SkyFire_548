-- Black Temple: a player Teron Gorefiend kills becomes a Vengeful Spirit with Spirit Strike, Spirit Lance, Spirit Chains,
-- Spirit Volley and Spirit Shield on the possess bar; the spirit had no spells, so the bar was empty.
UPDATE `creature_template` SET `spell1` = 40325, `spell2` = 0, `spell3` = 40157, `spell4` = 40175, `spell5` = 40314, `spell6` = 0, `spell7` = 40322, `spell8` = 0 WHERE `entry` = 23109;
