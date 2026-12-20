-- Implement Necessary Roughness vehicle boarding and personal footbomb targets.
-- https://www.wowhead.com/mop-classic/quest=24502/necessary-roughness
SET NAMES utf8mb4;
START TRANSACTION;
UPDATE `creature_template` SET `VehicleId`=582,`ScriptName`='npc_kezan_buccaneer' WHERE `entry`=37179;
UPDATE `creature_template` SET `ScriptName`='npc_kezan_steamwheedle_shark' WHERE `entry`=37114;
UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216,`ScriptName`='npc_kezan_parked_buccaneer' WHERE `entry`=48526;
-- Visibility belongs to the active quest; retain other spawn-addon settings.
UPDATE `creature_template_addon` SET `auras`=TRIM(REPLACE(CONCAT(' ',COALESCE(`auras`,''),' '),' 90366 ',' ')) WHERE `entry`=48526;
DELETE FROM `spell_script_names` WHERE (spell_id=70015 AND ScriptName='spell_kezan_buccaneer_summon') OR (spell_id=70016 AND ScriptName='spell_kezan_buccaneer_board_credit') OR (spell_id=69993 AND ScriptName='spell_kezan_footbomb_impact');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(70015,CONVERT(X'7370656c6c5f6b657a616e5f62756363616e6565725f73756d6d6f6e' USING utf8mb4)),
(70016,CONVERT(X'7370656c6c5f6b657a616e5f62756363616e6565725f626f6172645f637265646974' USING utf8mb4)),
(69993,CONVERT(X'7370656c6c5f6b657a616e5f666f6f74626f6d625f696d70616374' USING utf8mb4));
DELETE FROM `spell_target_position` WHERE id=70015 AND effIndex=0;
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(70015,0,648,-8250.9697265625,1484.260009765625,41.43230056762695,3.1415927410125732);
COMMIT;
