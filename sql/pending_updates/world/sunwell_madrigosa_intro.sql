-- Sunwell Plateau: Madrigosa's intro at Brutallus. Taken from AzerothCore.
-- Bind Madrigosa to the intro and allow the scripted spell exchange.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_madrigosa', `unit_flags`=0 WHERE `entry`=24895;

-- Place Madrigosa at the landing position used by the encounter.
UPDATE `creature` SET `position_x`=1477.94, `position_y`=643.22, `position_z`=21.21 WHERE `guid`=54812 AND `id`=24895 AND `map`=580;
