-- Desolace, Magram Wrangler (4640), Magram Scout (4638), Magram Mauler (4645), and Feralas, Gordok Hyena (12418): 24
-- wandering spawns carry the stand state "dead" (creature_addon bytes1 7), so they lie on the ground like sleeping
-- bodies while they walk about and attack. The templates are selectable and attackable, and the 4.3.4 spawns of the
-- same creatures (Cataclysm Preservation Project) all stand. The spawns that belong to unselectable templates (Magram
-- Windchaser, Marauder, Outrunner) are scenery and keep their stand state. Rows to change, by exact guid:
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `bytes1` = 7 AND `guid` IN (8287504,8287505,8287506,8287507,8287508,8287509,8287510,8287511,8287512,8287514,8287515,8287516,8287517,8287518,8287519,8287525,8287533,8287534,8287539,8287576,8287577,8309024,8309025,8309026);
-- The three hyenas also carry the sleep visual 16093, which the other hyena spawns do not have.
UPDATE `creature_addon` SET `auras` = '' WHERE `auras` = '16093' AND `guid` IN (8309024,8309025,8309026);
