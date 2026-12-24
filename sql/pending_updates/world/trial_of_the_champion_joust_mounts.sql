-- Give the Argent Warhorse to Alliance riders and let them control seat 0. Taken from AzerothCore.
-- Vehicle 486 uses controlling seat 5406 in the 5.4.8 DBC.
UPDATE `creature_template`
SET `faction_A` = 1, `faction_H` = 1, `unit_flags` = 2, `VehicleId` = 486
WHERE `entry` = 35644;

-- Give the Argent Battleworg (its 12 spawns already match AzerothCore) to Horde riders and populate its joust bar. Taken from AzerothCore.
UPDATE `creature_template`
SET `faction_A` = 2, `faction_H` = 2, `unit_flags` = 2, `VehicleId` = 486,
    `spell1` = 68505, `spell2` = 62575, `spell3` = 68282, `spell4` = 66482
WHERE `entry` = 36558;

-- Use Ride Vehicle with the rider as the caster when the Battleworg is clicked. Taken from AzerothCore.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 36558 AND `spell_id` = 67830;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(36558, 67830, 1, 0);

-- Require the Lance Equipped aura on the rider. Taken from AzerothCore.
-- Use SkyFire's spellclick source (18) to check before boarding. Team and aura must both match.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 67830 AND `SourceId` = 0
    AND `ElseGroup` = 0 AND `ConditionTarget` = 0 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0
    AND (`SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`) IN (
        (35644, 1, 62853), (35644, 6, 469), (36558, 1, 62853), (36558, 6, 67)
    );
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 35644, 67830, 0, 0, 1, 0, 62853, 0, 0, 0, 0, 0, '', 'Argent Warhorse requires Lance Equipped'),
(18, 35644, 67830, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Argent Warhorse requires an Alliance rider'),
(18, 36558, 67830, 0, 0, 1, 0, 62853, 0, 0, 0, 0, 0, '', 'Argent Battleworg requires Lance Equipped'),
(18, 36558, 67830, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Argent Battleworg requires a Horde rider');
