-- Ground Sassy's Crate using the extracted terrain and scaled model bounds.
-- Ground 102.069437; display 10377 lower bound -0.102593 at scale 1.11.
-- Preserve the already applied crate migration and all quest progress.
UPDATE `gameobject` SET `position_z`=102.1833155 WHERE `guid`=9004303 AND `id`=207759 AND `map`=648;
