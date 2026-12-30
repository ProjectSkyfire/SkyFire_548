-- The Lesson of the Iron Bough: every training-ground position already has a
-- weapon rack in each class phase (592-598). These unphased staff copies overlap
-- those racks and expose empty quest loot to players of the other six classes.
-- Keep the phased racks and their existing guaranteed, quest-only weapon drops.
DELETE FROM `gameobject`
WHERE `map`=860 AND `id`=210005 AND `phaseId`=0 AND `phaseGroup`=0
  AND `guid` IN (88162,88167,88171,88176,88177,88180,88182,88186,88190,88191);
