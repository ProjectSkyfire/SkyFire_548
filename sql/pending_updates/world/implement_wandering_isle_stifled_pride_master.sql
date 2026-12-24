-- Keep the indoor Master Shang Xi hidden per player until Stifled Pride is complete.
-- The derived SmartAI retains existing quest reward actions for all other copies.
UPDATE `creature_template` SET `ScriptName` = 'npc_master_shang_xi_training'
WHERE `entry` = 53566;
