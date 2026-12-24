-- Throne of the Tides: the instance script, the event triggers, the defense system, Lady Naz'jar's event copy and the two teleporters.
UPDATE `instance_template` SET `script` = 'instance_throne_of_the_tides' WHERE `map` = 643;

DELETE FROM `areatrigger_scripts` WHERE `entry` IN (5806, 5834, 5873, 6017, 6018, 6646);
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5806, 'at_tott_first_invaders'),
(5834, 'at_tott_lady_nazjar_gauntlet'),
(5873, 'at_tott_commander_ulthok'),
(6017, 'at_tott_tentacle_knockback'),
(6018, 'at_tott_tentacle_knockback'),
(6646, 'at_tott_neptulon_intro');

UPDATE `gameobject_template` SET `ScriptName` = 'go_totd_defense_system' WHERE `entry` = 203199;
UPDATE `creature_template` SET `ScriptName` = 'npc_lady_nazjar_event' WHERE `entry` = 39959;
UPDATE `creature_template` SET `ScriptName` = 'npc_throne_of_the_tides_teleporter' WHERE `entry` IN (51391, 51395);

DELETE FROM `creature_text` WHERE `entry` = 39959;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39959, 0, 0, 'Armies of the depths, wash over our enemies as a tide of death!', 14, 0, 100, 0, 0, 18890, 'Lady Naz''jar to Player'),
(39959, 1, 0, 'Meddlesome gnats! You think us defeated so easily?', 14, 0, 100, 0, 0, 18891, 'Lady Naz''jar to Player');

-- The teleporters answer a click with a harmless dummy spell; the script moves the player once Lady Naz'jar is dead.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (51391, 51395);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(51391, 75045, 1, 0),
(51395, 75045, 1, 0);
