-- Implement Sassy's personal outdoor quest stage for 447 at her MoP retail position.
-- The original indoor spawn remains available to players in earlier quest stages.
UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_kezan_447_actor' WHERE `entry`=34668;
