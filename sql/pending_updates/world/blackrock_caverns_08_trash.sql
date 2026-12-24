-- Blackrock Caverns trash: the abilities of the 5.4.8 data. The trash has Smart AI scripts (event flags 2 and 4: normal and heroic), the Mad Prisoner
-- enrages with a text, Finkle Einhorn completes the quests of the dungeon when a player walks by. The Twilight Flame Casters channel the fire
-- from the template addon, the portals of the forge and of the ledge take the party to the other one once Karsh is dead.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (39708, 39978, 39980, 39982, 39985, 39987, 39990, 39994, 40017, 40019, 40021, 40084, 49476) AND `ScriptName` = '';
UPDATE `creature_template` SET `ScriptName` = 'npc_brc_twilight_portal' WHERE `entry` = 51340 AND `AIName` = '' AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (39708, 39978, 39980, 39982, 39985, 39987, 39990, 39994, 40017, 40019, 40021, 40084, 49476);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(39708, 0, 0, 0, 9, 0, 100, 12, 0, 10, 13000, 14500, 0, 11, 76473, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Flame Caller - On Close - Cast Blast Wave on Close'),
(39708, 0, 1, 0, 0, 0, 100, 12, 5000, 8000, 15000, 18000, 0, 11, 76325, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Flame Caller - In Combat - Cast Call Flames'),
(39978, 0, 0, 0, 0, 0, 100, 12, 5000, 6000, 15000, 16000, 0, 11, 75590, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Torturer - In Combat - Cast Inflict Pain'),
(39978, 0, 1, 0, 0, 0, 100, 12, 3000, 4000, 12000, 13500, 0, 11, 76478, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Torturer - In Combat - Cast Red-Hot Poker'),
(39978, 0, 2, 0, 0, 0, 100, 12, 4000, 8000, 10000, 17000, 0, 11, 76484, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 'Twilight Torturer - In Combat - Cast Shackles'),
(39978, 0, 3, 0, 2, 0, 100, 13, 0, 20, 0, 0, 0, 11, 76487, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Torturer - At 20% HP - Cast Wild Beatdown'),
(39980, 0, 0, 0, 0, 0, 100, 12, 0, 0, 2300, 3900, 0, 11, 76572, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Sadist - In Combat - Cast Short Throw'),
(39980, 0, 1, 0, 9, 0, 100, 12, 5, 15, 7000, 9000, 0, 11, 76502, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Sadist - On Close - Cast Heart-seeker Blade'),
(39980, 0, 2, 0, 9, 0, 100, 12, 0, 10, 14000, 16000, 0, 11, 76497, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Sadist - On Close - Cast Inflict Pain'),
(39980, 0, 3, 0, 9, 0, 100, 12, 0, 5, 7000, 8000, 0, 11, 76500, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Sadist - On Close - Cast Sinister Strike'),
(39982, 0, 0, 0, 0, 0, 100, 12, 0, 0, 3400, 4700, 0, 11, 76508, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Crazed Mage - In Combat - Cast Frostbolt'),
(39982, 0, 1, 0, 9, 0, 100, 12, 0, 10, 15000, 16000, 0, 11, 76509, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Crazed Mage - On Close - Cast Frost Nova'),
(39982, 0, 2, 0, 2, 0, 100, 12, 0, 40, 20000, 21000, 0, 11, 54792, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Crazed Mage - At 40% HP - Cast Icy Veins'),
(39985, 0, 0, 1, 2, 0, 100, 13, 0, 30, 0, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Mad Prisoner - At 30% HP - Cast Enrage'),
(39985, 0, 1, 0, 61, 0, 100, 13, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Mad Prisoner - On Link - Say TextP'),
(39985, 0, 2, 0, 0, 0, 100, 12, 2000, 4500, 15000, 20000, 0, 11, 77568, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Mad Prisoner - In Combat - Cast Head Crack'),
(39985, 0, 3, 0, 0, 0, 100, 12, 5000, 5000, 12000, 16000, 0, 11, 76512, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Mad Prisoner - In Combat - Cast Infected Wound'),
(39987, 0, 0, 0, 0, 0, 100, 12, 8000, 9000, 15000, 18000, 0, 11, 76522, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Evolved Twilight Zealot - In Combat - Cast Force Blast'),
(39987, 0, 1, 0, 0, 0, 100, 12, 2000, 4000, 12000, 15000, 0, 11, 76561, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Evolved Twilight Zealot - In Combat - Cast Gravity Strike'),
(39987, 0, 2, 0, 9, 0, 100, 12, 0, 8, 17000, 22000, 0, 11, 76524, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Evolved Twilight Zealot - On Close - Cast Grievous Whirl'),
(39987, 0, 3, 0, 0, 0, 100, 12, 10000, 10000, 22000, 25000, 0, 11, 82362, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 'Evolved Twilight Zealot - In Combat - Cast Shadow Strike'),
(39987, 0, 4, 0, 4, 0, 100, 13, 0, 0, 0, 0, 0, 11, 76575, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Evolved Twilight Zealot - On Aggro - Cast Blood of the Evolved'),
(39990, 0, 0, 0, 11, 0, 100, 13, 0, 0, 0, 0, 0, 31, 1, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - On Spawn - Set Random Phase'),
(39990, 0, 1, 0, 0, 1, 100, 12, 4000, 4500, 12000, 13500, 0, 11, 76589, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - In Combat - Cast Arcane Barrage'),
(39990, 0, 2, 0, 0, 1, 100, 12, 5000, 6000, 15000, 18000, 0, 11, 76592, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - In Combat - Cast Arcane Haste'),
(39990, 0, 3, 0, 0, 1, 100, 12, 0, 0, 2700, 3200, 0, 11, 76612, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - In Combat - Cast Arcane Missiles'),
(39990, 0, 4, 0, 4, 1, 100, 13, 0, 0, 0, 0, 0, 11, 76591, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - On Aggro - Cast Aura of Arcane Haste'),
(39990, 0, 5, 0, 0, 2, 100, 12, 7000, 8000, 18000, 20000, 0, 11, 76582, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - In Combat - Cast Gouge'),
(39990, 0, 6, 0, 13, 2, 100, 12, 9000, 11000, 0, 0, 0, 11, 76583, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - On Player Spell Cast - Cast Kick'),
(39990, 0, 7, 0, 9, 2, 100, 12, 0, 5, 8000, 9000, 0, 11, 13737, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - On Close - Cast Mortal Strike'),
(39990, 0, 8, 0, 0, 2, 100, 12, 3500, 4500, 12000, 14000, 0, 11, 76594, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - In Combat - Cast Rend'),
(39990, 0, 9, 0, 0, 4, 100, 12, 0, 0, 3400, 4700, 0, 11, 76584, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - In Combat - Cast Shadow Bolt'),
(39990, 0, 10, 0, 9, 4, 100, 12, 0, 8, 13600, 14500, 0, 11, 76588, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Zealot - On Close - Cast Shadow Nova'),
(39994, 0, 0, 0, 0, 0, 100, 12, 2000, 4500, 12000, 14000, 0, 11, 76618, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Conflagration - In Combat - Cast Immolate'),
(39994, 0, 1, 0, 9, 0, 100, 12, 0, 20, 16000, 18000, 0, 11, 76617, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Conflagration - On Close - Cast Heat Exhaustion'),
(40017, 0, 0, 0, 0, 0, 100, 12, 4000, 5000, 12000, 13000, 0, 11, 76680, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 'Twilight Element Warden - In Combat - Cast Chain Lightning'),
(40017, 0, 1, 0, 9, 0, 100, 12, 0, 20, 9000, 10000, 0, 11, 76677, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Element Warden - On Close - Cast Fire Blast'),
(40017, 0, 2, 0, 0, 0, 100, 12, 3000, 4000, 10000, 15000, 0, 11, 58025, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Element Warden - In Combat - Cast Frost Buffet'),
(40017, 0, 3, 0, 9, 0, 100, 12, 0, 40, 15000, 18000, 0, 11, 76682, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Element Warden - On Close - Cast Frostbomb'),
(40019, 0, 0, 0, 0, 0, 100, 12, 5000, 5000, 18000, 20000, 0, 11, 76686, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 'Twilight Obsidian Borer - In Combat - Cast Shadow Prison'),
(40019, 0, 1, 0, 9, 0, 100, 12, 0, 20, 12000, 13000, 0, 11, 76688, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Twilight Obsidian Borer - On Close - Cast Bore on Close'),
(40021, 0, 0, 0, 0, 0, 100, 12, 0, 0, 3400, 4700, 0, 11, 76719, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Incendiary Spark - In Combat - Cast Fireball'),
(40021, 0, 1, 0, 0, 0, 100, 12, 5000, 7000, 12000, 15000, 0, 11, 76718, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Incendiary Spark - In Combat - Cast Final Volley'),
(40084, 0, 0, 0, 9, 0, 100, 12, 0, 5, 12000, 15000, 0, 11, 76622, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Bellows Slave - On Close - Cast Sunder Armor'),
(49476, 0, 0, 0, 10, 0, 100, 12, 0, 10, 1000, 1000, 0, 15, 28732, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Finkle Einhorn'),
(49476, 0, 1, 0, 10, 0, 100, 12, 1, 10, 1000, 1000, 0, 15, 28732, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Finkle Einhorn');

DELETE FROM `creature_text` WHERE `entry` = 39985;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39985, 0, 0, '%s becomes enraged!', 16, 0, 100, 0, 0, 0, 'Mad Prisoner - Enrage');

-- Clicking a Twilight Portal runs the dummy spell 75045, the script then teleports the party. The portal has no vehicle seat to click (the core
-- removes the click flag from a vehicle without a usable seat)
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 51340;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 51340;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(51340, 75045, 1, 0);
