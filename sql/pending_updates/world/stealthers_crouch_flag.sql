-- Stealthy humanoids and cats (Theramore Infiltrator and 15 others) hovered above the ground: their addon rows had the
-- byte 3 hover flag (2) where the 4.3.4 sniffs have the crouch flag in byte 2 (131072), so the core adds the hover movement flag.
-- Defias Blackguard has neither flag in 4.3.4.
UPDATE `creature_template_addon` SET `bytes1` = 131072 WHERE `bytes1` = 33554432 AND `entry` IN (215, 579, 768, 938, 1040, 1713, 4798, 4834, 4850, 6035, 11792, 16170, 18116, 21337, 25484);
UPDATE `creature_template_addon` SET `bytes1` = 0 WHERE `bytes1` = 33554432 AND `entry` = 636;
UPDATE `creature_addon` SET `bytes1` = 131072 WHERE `bytes1` = 33554432 AND `guid` IN (26140, 26151, 26153, 26291, 54586, 54675, 54721, 54767);
