-- Zul'Aman trash: combat abilities and the two god quest credits, from Legends of Azeroth 5.4.8.
-- Based on Legends of Azeroth 5.4.8.
-- 22 trash entries had no AI here and only fought in melee; they get Legends of Azeroth's SmartAI. Amani'shi Warbringer
-- row 1 (action 90 writes another field in this engine) and Amani'shi Guardian rows 2 to 19 (its phase, movement and
-- dialogue sequence, which can change the timed event) are left out. The Dragonhawk God credit (23813) is heroic here
-- like the Eagle God credit: Zul'Aman is a heroic-only dungeon, and Legends of Azeroth's normal-only flag would never
-- give the credit of X Marks... Your Doom!. The Amani Lynx and the Amani'shi Tempest get their scripts.
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (23542,23580,23581,23582,23584,23596,23597,23774,23813,23814,23834,23889,24047,24059,24064,24065,24138,24179,24180,24374,52958,52962) AND `ScriptName`='';

-- Replace only the listed template rows.
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (23542,23580,23581,23582,23584,23596,23597,23774,23813,23814,23834,23889,24047,24059,24064,24065,24138,24179,24180,24374,52958,52962);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(23542,0,0,0,0,0,100,8,0,0,12000,12000,0,11,31566,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Axe Thrower - In Combat - Cast ''Raptor Strike'''),
(23542,0,1,0,0,0,100,8,0,0,7400,7400,0,11,35011,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Axe Thrower - In Combat - Cast ''Knockdown'''),
(23542,0,2,0,0,0,100,8,0,0,27000,27000,0,11,42359,0,0,0,0,0,5,0,0,0,0,0,0,0,'Amani''shi Axe Thrower - In Combat - Cast ''Axe Volley'''),
(23542,0,3,0,0,0,100,8,0,0,18000,18000,0,11,42332,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Axe Thrower - In Combat - Cast ''Throw Axe'''),
(23580,0,0,2,2,0,100,1,0,19,0,0,0,11,43274,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Warbringer - Between 0-19% Health - Cast ''Dismount Bear'' (No Repeat)'),
(23580,0,2,0,61,0,100,0,0,0,0,0,0,19,134217728,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Warbringer - Between 0-19% Health - Remove Flag Mounted (No Repeat)'),
(23580,0,3,0,0,0,100,8,0,0,12000,12000,0,11,43273,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Warbringer - In Combat - Cast ''Cleave'' (No Repeat)'),
(23580,0,4,0,0,0,100,8,5000,5000,20000,20000,0,11,42496,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Warbringer - In Combat - Cast ''Furious Roar'' (No Repeat)'),
(23580,0,5,0,2,0,100,9,0,30,0,0,0,11,40743,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Warbringer - Between 0-30% Health - Cast ''Frenzy'' (No Repeat)'),
(23581,0,0,0,2,0,100,8,0,30,30000,30000,0,11,42477,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Medicine Man - Between 0-30% Health - Cast ''Chain Heal'' (No Repeat)'),
(23581,0,1,0,2,0,100,8,0,40,50000,50000,0,11,42478,1,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Medicine Man - Between 0-40% Health - Cast ''Protective Ward'' (No Repeat)'),
(23581,0,2,0,0,0,100,8,7000,7000,25000,25000,0,11,42376,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Medicine Man - In Combat - Cast ''Healing Ward'' (No Repeat)'),
(23581,0,3,0,0,0,100,8,1000,1000,16000,16000,0,11,45075,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Medicine Man - In Combat - Cast ''Lightning Bolt'' (No Repeat)'),
(23582,0,0,0,0,0,70,8,0,0,13000,13000,0,11,42495,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Tribesman - In Combat - Cast ''Cyclone Strike'' (No Repeat)'),
(23582,0,1,0,0,0,100,8,4000,4000,9000,12000,0,11,36033,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Tribesman - In Combat - Cast ''Kick'' (No Repeat)'),
(23584,0,0,0,0,0,100,8,1000,1000,28000,28000,0,11,42745,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani Bear - In Combat - Cast ''Enrage'' (No Repeat)'),
(23584,0,1,0,0,0,100,8,5000,5000,20000,20000,0,11,42747,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani Bear - In Combat - Cast ''Crunch Armor'' (No Repeat)'),
(23596,0,0,0,0,0,100,8,2000,2000,30000,30000,0,11,43242,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Flame Caster - In Combat - Cast ''Haste'' (No Repeat) (Normal Dungeon)'),
(23596,0,1,0,0,0,100,8,0,0,18000,18000,0,11,43240,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Flame Caster - In Combat - Cast ''Fireball Volley'' (No Repeat) (Normal Dungeon)'),
(23596,0,2,0,0,0,100,8,0,0,9700,9700,0,11,43245,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Flame Caster - In Combat - Cast ''Fire Blast'' (No Repeat) (Normal Dungeon)'),
(23597,0,0,0,0,0,100,9,0,0,1500,1500,0,11,43249,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Guardian - In Combat - Cast ''Startling Roar'' (No Repeat) (Normal Dungeon)'),
(23597,0,1,0,0,0,100,8,5000,5000,12000,12000,0,11,43246,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Guardian - In Combat - Cast ''Rend'' (No Repeat) (Normal Dungeon)'),
(23774,0,0,0,0,0,100,8,5000,7000,15000,20000,0,11,20989,0,0,0,0,0,4,0,0,0,0,0,0,0,'Amani''shi Trainer - In Combat - Cast Sleep'),
(23774,0,1,0,2,0,100,9,0,30,0,0,0,11,43292,1,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Trainer - At 30% HP - Cast Incite Rage'),
(23813,0,0,0,10,0,100,8,1,20,2000,2000,0,33,23813,0,0,0,0,0,7,0,0,0,0,0,0,0,'Zul''Aman - Dragonhawk God Invisman - Within 1-20 Range Out of Combat LoS - Quest Credit ''X Marks... Your Doom!'''),
(23814,0,0,0,10,0,100,8,1,20,2000,2000,0,33,23814,0,0,0,0,0,7,0,0,0,0,0,0,0,'Zul''Aman - Eagle God Invisman - Within 1-20 Range Out of Combat LoS - Quest Credit ''X Marks... Your Doom!'''),
(23834,0,0,0,0,0,100,8,9000,9000,27500,27500,0,11,43294,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani Dragonhawk - In Combat - Cast ''Flame Breath'''),
(23889,0,0,0,0,0,100,8,2000,2000,10000,10000,0,11,9080,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Savage - In Combat - Cast ''Hamstring'''),
(23889,0,1,0,0,0,100,8,6000,6000,25000,30000,0,11,12054,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Savage - In Combat - Cast ''Rend'''),
(23889,0,2,0,0,0,100,8,8000,8000,6000,9000,0,11,11971,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Savage - In Combat - Cast ''Sunder Armor'''),
(24047,0,0,0,0,0,100,8,5000,5000,13000,13000,0,11,43352,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani Crocolisk - In Combat - Cast ''Tail Swipe'''),
(24047,0,1,0,0,0,100,8,1000,1000,24000,24000,0,11,43353,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani Crocolisk - In Combat - Cast ''Infected Bite'''),
(24059,0,0,0,0,0,100,8,2000,4500,16000,16000,0,11,43359,0,0,0,0,0,4,0,0,0,0,0,0,0,'Amani''shi Beast Tamer - In Combat - Cast Call of the Beast'),
(24059,0,2,0,0,0,100,8,9000,10000,27000,32500,0,11,43361,1,0,0,0,0,5,0,0,0,0,0,0,0,'Amani''shi Beast Tamer - In Combat - Cast Domesticate'),
(24064,0,0,0,1,0,100,9,0,0,1000,1000,0,11,42943,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani Lynx Cub - Out of Combat - Cast ''Stealth'''),
(24064,0,1,2,4,0,100,0,0,0,0,0,0,28,42943,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani Lynx Cub - On Aggro - Remove Aura ''Stealth'''),
(24064,0,2,0,61,0,100,0,0,0,0,0,0,11,43317,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani Lynx Cub - On Aggro - Cast ''Dash'''),
(24064,0,3,0,0,0,100,8,5000,5000,35000,35000,0,11,43358,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani Lynx Cub - In Combat - Cast ''Gut Rip'''),
(24065,0,0,0,0,0,100,8,3000,3000,23200,23200,0,11,43364,0,0,0,0,0,5,0,0,0,0,0,0,0,'Amani''shi Handler - In Combat - Cast ''Tranquilizing Poison'''),
(24065,0,1,0,0,0,100,8,0,0,9000,9000,0,11,43362,0,0,0,0,0,5,0,0,0,0,0,0,0,'Amani''shi Handler - In Combat - Cast ''Electrified Net'''),
(24138,0,0,0,0,0,100,8,4000,5000,13000,15000,0,11,43352,0,0,0,0,0,2,0,0,0,0,0,0,0,'Tamed Amani Crocolisk - In Combat - Cast Tail Swipe'),
(24138,0,1,0,0,0,100,8,2000,3000,12000,18000,0,11,43353,0,0,0,0,0,2,0,0,0,0,0,0,0,'Tamed Amani Crocolisk - In Combat - Cast Infected Bite'),
(24179,0,0,0,2,0,100,8,0,30,30000,30000,0,11,43527,1,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Wind Walker - Between 0-30% Health - Cast ''Chain Heal'''),
(24179,0,1,0,0,0,100,8,0,0,9000,9000,0,11,43524,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Wind Walker - In Combat - Cast ''Frost Shock'''),
(24179,0,2,0,0,0,100,8,5000,5000,17500,17500,0,11,43526,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Wind Walker - In Combat - Cast ''Lightning Bolt'''),
(24180,0,0,0,9,0,100,8,0,5,8000,11000,0,11,15496,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Protector - On Close - Cast Cleave on Close'),
(24180,0,1,0,0,0,100,8,5000,8000,15000,15000,0,11,43529,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Protector - In Combat - Cast Mortal Strike'),
(24180,0,2,0,2,0,100,8,0,55,20000,25000,0,11,43530,1,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Protector - At 55% HP- Cast Piercing Howl'),
(24374,0,0,1,2,0,100,9,0,30,0,0,0,11,28747,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Berserker - At 30% HP - Cast Frenzy'),
(24374,0,1,0,61,0,100,9,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Amani''shi Berserker - On Link - Say Text'),
(24374,0,2,0,4,0,100,9,0,0,0,0,0,11,97557,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Berserker - On Aggro - Cast Charge'),
(24374,0,3,0,0,0,100,8,5000,7000,12000,14000,0,11,43673,0,0,0,0,0,2,0,0,0,0,0,0,0,'Amani''shi Berserker - In Combat - Cast Mighty Blow'),
(52958,0,0,1,4,0,100,9,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Hierophant - On Aggro - Say Text'),
(52958,0,1,2,61,0,100,9,0,0,0,0,0,11,97977,0,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Hierophant - On Link - Cast Blessing of Zandalar'),
(52958,0,2,0,61,0,100,9,0,0,0,0,0,11,97972,0,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Hierophant - On Link - Cast Glory of the Zandalari'),
(52958,0,3,0,14,0,100,8,200000,55,25000,28000,0,11,97978,0,0,0,0,0,7,0,0,0,0,0,0,0,'Zandalari Hierophant - On Friendlies - Cast Ancient Guardian'),
(52958,0,4,0,2,0,100,8,0,40,22000,25000,0,11,97974,1,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Hierophant - At 40% HP - Cast Sanctify'),
(52958,0,5,0,0,0,100,8,8000,9000,15000,15000,0,11,23979,0,0,0,0,0,2,0,0,0,0,0,0,0,'Zandalari Hierophant - In Combat - Cast Ancient Power'),
(52962,0,0,1,4,0,100,9,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Archon - On Aggro - Say Text'),
(52962,0,1,2,61,0,100,9,0,0,0,0,0,11,97977,0,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Archon - On Link - Cast Blessing of Zandalar'),
(52962,0,2,0,61,0,100,9,0,0,0,0,0,11,97972,0,0,0,0,0,1,0,0,0,0,0,0,0,'Zandalari Archon - On Link - Cast Glory of the Zandalari'),
(52962,0,3,0,0,0,50,8,9000,9000,25000,25000,0,11,98018,0,0,0,0,0,5,0,0,0,0,0,0,0,'Zandalari Archon - In Combat - Cast Sigil of Death'),
(52962,0,4,0,0,0,50,8,9000,9000,25000,25000,0,11,98006,0,0,0,0,0,5,0,0,0,0,0,0,0,'Zandalari Archon - In Combat - Cast Sigil of Flame'),
(52962,0,5,0,0,0,50,8,9000,9000,25000,25000,0,11,98015,0,0,0,0,0,5,0,0,0,0,0,0,0,'Zandalari Archon - In Combat - Cast Sigil of Frost');

-- Bind the two creature scripts where no existing script is assigned.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_amani_lynx' WHERE `entry`=24043 AND `ScriptName`='';
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_amanishi_tempest' WHERE `entry`=24549 AND `ScriptName`='';
