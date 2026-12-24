-- Reinforced Fel Iron Chest (Hellfire Ramparts, Vazruden and Nazan): the not-selectable flag (0x10) blocked
-- every use of the chest, so it could never be opened after the encounter.
UPDATE `gameobject_template` SET `flags` = `flags` & ~16 WHERE `entry` IN (185168, 185169);
