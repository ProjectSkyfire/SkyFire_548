-- Creatures that are killed for loot or quest credit and that nothing boards get the default melee AI instead of
-- VehicleAI, which never fights back.
UPDATE `creature_template` SET `AIName` = 'AggressorAI' WHERE `entry` IN (
    33420, -- Strange Tentacle
    38750, -- Tidecrusher
    41064, -- Cragjaw
    42592, -- The Direglob
    42815, -- Ongo'longo
    28288 -- Farunn
) AND `AIName` = '' AND `ScriptName` = '';
