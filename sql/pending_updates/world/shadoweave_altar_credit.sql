-- Crystal of Deep Shadows (39094), used for the quest "Becoming a Shadoweave Tailor" (10833), sends event 14394. No
-- script answered it, so the Altar of Shadows credit (22395) was never given.
DELETE FROM `event_scripts` WHERE `id` = 14394;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(14394, 2, 8, 22395, 0, 0, 0, 0, 0, 0);
