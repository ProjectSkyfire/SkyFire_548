-- Implement Life Savings evacuation using MoP retail vehicle and yacht data.
START TRANSACTION;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_savings_hot_rod',`VehicleId`=592 WHERE `entry`=37676;
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_savings_driver' WHERE `entry`=37680;
-- The original yacht quest giver is misplaced in the base database. Upstairs
-- Gallywix remains a separate personal summon for the earlier quest stage.
UPDATE `creature` SET `position_x`=-7854.503418,`position_y`=1847.409790,`position_z`=7.218571,`orientation`=5.427974,`phaseId`=384,`phaseGroup`=0 WHERE `guid`=223025 AND `id`=35222 AND `map`=648;
REPLACE INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES(223025,0,29681,0,0,0,'');
-- Both effects select TARGET_DEST_DB independently: bind (0), teleport (1).
-- Use the captured Shipwreck Shore arrival for both, preserving native effects.
DELETE FROM `spell_target_position` WHERE `id`=74100 AND `effIndex` IN(0,1);
INSERT INTO `spell_target_position` (`id`,`effIndex`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(74100,0,648,534.835022,3272.919922,0.171872,4.79),
(74100,1,648,534.835022,3272.919922,0.171872,4.79);
COMMIT;
