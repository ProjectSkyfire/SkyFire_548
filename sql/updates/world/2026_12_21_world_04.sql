-- Remove the incorrect vault questgiver relation; Sassy offers The Great Bank Heist.
START TRANSACTION;
DELETE FROM `creature_queststarter` WHERE `id`=35486 AND `quest`=14122;
COMMIT;
