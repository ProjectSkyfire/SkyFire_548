-- Cry for the Moon: preserve the final scene and grant its objective credit.
-- https://www.wowhead.com/mop-classic/quest=26760/cry-for-the-moon
-- Spell 82286 targets the caster summon owner; persistent RP actors have none.
-- Keep the existing spell action and link direct credit at the same final beat.
UPDATE `smart_scripts` SET `link`=35 WHERE `entryorguid`=43858 AND `source_type`=0 AND `id`=30 AND `action_type`=11 AND `action_param1`=82286;
DELETE FROM `smart_scripts` WHERE `entryorguid`=43858 AND `source_type`=0 AND `id`=35;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES (43858,0,35,0,61,0,100,0,0,0,0,0,0,33,43969,0,0,0,0,0,18,100,0,0,0.0,0.0,0.0,0.0,'Cry For The Moon - final scene step - grant Worgen cured credit to nearby quest holders');
