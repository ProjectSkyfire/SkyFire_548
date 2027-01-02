-- Grim Batol trash: these creatures had no script or AI and only auto-attacked. The abilities and their timers are those of the 5.4.8 data; the creatures with
-- abilities that need scripts of their own (the summons of the Earthshaper, Firecatcher, Stormbreaker and Thundercaller, the auras of the Seers, the Meat Grinder,
-- Absorb Thunder and Absorb Water, the Wyrmcaller's drakes and the Shadow Weaver's Shadow Weave) are left for later.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (39415, 40272, 40273, 40306, 40167, 39390, 41095, 39870, 39954, 40268, 40270, 39392) AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (39415, 40272, 40273, 40306, 40167, 39390, 41095, 39870, 39954, 40268, 40270, 39392);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(39415, 0, 0, 0, 0, 0, 100, 12, 5000, 10000, 7000, 12000, 0, 11, 76514, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Ascended Flameseeker - In Combat - Cast Confounding Flames'),
(39415, 0, 1, 0, 0, 0, 100, 12, 7000, 12000, 9000, 15000, 0, 11, 76517, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Ascended Flameseeker - In Combat - Cast Erupting Fire'),
(40272, 0, 0, 0, 4, 0, 100, 12, 0, 0, 0, 0, 0, 11, 76086, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Ascended Rockbreaker - On Aggro - Cast Burning Fists on Aggro'),
(40272, 0, 1, 0, 0, 0, 100, 12, 45000, 45000, 45000, 45000, 0, 11, 76086, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Ascended Rockbreaker - In Combat - Cast Burning Fists'),
(40272, 0, 2, 0, 0, 0, 100, 12, 5000, 7000, 8000, 12000, 0, 11, 76792, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Ascended Rockbreaker - In Combat - Cast Petrified Skin'),
(40272, 0, 3, 0, 0, 0, 100, 12, 8000, 12000, 9000, 14000, 0, 11, 76779, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Ascended Rockbreaker - In Combat - Cast Rock Smash'),
(40273, 0, 0, 0, 0, 0, 100, 12, 5000, 9000, 15000, 20000, 0, 11, 76797, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Ascended Waterlasher - In Combat - Cast Focused Geyser'),
(40273, 0, 1, 0, 0, 0, 100, 12, 3000, 10000, 15000, 20000, 0, 11, 76794, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Ascended Waterlasher - In Combat - Cast Water Spout'),
(40306, 0, 0, 0, 0, 0, 100, 12, 3000, 4000, 6000, 8000, 0, 11, 76727, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Armsmaster - In Combat - Cast Mortal Strike'),
(40306, 0, 1, 0, 0, 0, 100, 12, 8000, 10000, 13000, 15000, 0, 11, 76729, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Armsmaster - In Combat - Cast Flurry of Blows'),
(40167, 0, 0, 0, 0, 0, 100, 12, 5000, 9000, 8000, 12000, 0, 11, 76711, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Twilight Beguiler - In Combat - Cast Chained Mind'),
(40167, 0, 1, 0, 0, 0, 100, 12, 2000, 4000, 2000, 3000, 0, 11, 76715, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Twilight Beguiler - In Combat - Cast Deceitful Blast'),
(39390, 0, 0, 0, 0, 0, 100, 12, 5000, 7000, 10000, 12000, 0, 11, 76817, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Drake - In Combat - Cast Twilight Breath'),
(41095, 0, 0, 0, 0, 0, 100, 12, 5000, 7000, 10000, 12000, 0, 11, 76817, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Drake - In Combat - Cast Twilight Breath'),
(39870, 0, 0, 0, 0, 0, 100, 12, 2000, 3000, 8000, 10000, 0, 11, 76765, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Firecatcher - In Combat - Cast Molten Blast'),
(39870, 0, 1, 0, 0, 0, 100, 12, 6000, 9000, 12000, 14000, 0, 11, 76766, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Twilight Firecatcher - In Combat - Cast Flame Conduit'),
(39954, 0, 0, 0, 0, 0, 100, 12, 1000, 2000, 2500, 3000, 0, 11, 76416, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Weaver - In Combat - Cast Shadow Bolt'),
(40268, 0, 0, 0, 0, 0, 100, 12, 5000, 7000, 10000, 15000, 0, 11, 76826, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Twilight War-Mage - In Combat - Cast Polymorph'),
(40270, 0, 0, 0, 0, 0, 100, 12, 2000, 3000, 5000, 7000, 0, 11, 76578, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thundercaller - In Combat - Cast Chain Lightning'),
(40270, 0, 1, 0, 0, 0, 100, 12, 9000, 12000, 10000, 12000, 0, 11, 76579, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thundercaller - In Combat - Cast Overcharge'),
(39392, 0, 0, 0, 0, 0, 100, 12, 5000, 7000, 7000, 10000, 0, 11, 75755, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Faceless Corruptor - In Combat - Cast Siphon Essence');
