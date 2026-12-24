-- Grim Batol: the instance script keeps the four boss states, the state of the drakes at the entrance, the Faceless Portal of Erudax's
-- fight and the Alexstrasza's Eggs, and hands the summons of the boss spells to their boss.
UPDATE `instance_template` SET `script` = 'instance_grim_batol' WHERE `map` = 670;

-- The portal at Erudax's platform only burns during his fight (the script casts its visual)
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 44314 AND `auras` = '82847';
